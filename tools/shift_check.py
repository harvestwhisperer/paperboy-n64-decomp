#!/usr/bin/env python3
"""Check that moved ROMs moved every address: nothing in the code or data is hard-coded.

    tools/shift_check.py VERSION [--base LAYOUT] [--build DIR] [LAYOUT ...]
        (layouts: shift shift-pad shift-scatter)
    --base: compare with this layout, not the matching build (for a branch whose code has changed)
    --build: the build folder, if not build/<ver>
    -v: list the %lo relocations whose %hi was not found

Compares the matching build (build/<ver>/; or --base) with each shiftable layout (build/<ver>/<layout>/,
`make shift-check`), object section by object section:

1. a word without a relocation is the same in both;
2. a word with one refers to the place its retail target moved to: a pointer, a `jal`/`j`, and the
   address a `lui` builds with each `addiu`/load/store that uses it (which also finds a `%hi` shared
   by two `%lo`s that a move takes apart);
3. no word of .data/.rodata without a relocation is the address of a symbol, and no `lui` or jump
   without one gives an address inside an object: those would not have moved;
4. the archive has the same bytes at its new ROM offset.

A target may be the end of one object and the start of the next: either new place is accepted.
Numbers that only look like addresses go in KNOWN with their reason. Exit status 1 on a problem.
"""
from __future__ import annotations

import bisect
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CROSS = "mips-linux-gnu-"
LAYOUTS = ("shift", "shift-pad", "shift-scatter")
SECTION = re.compile(r"^ (\.(?:text|data|rodata|bss|init_array|fini_array)(?:\.\S+)?)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+\.o)$", re.M)
KNOWN: dict[tuple[str, int], str] = {}


def run(*cmd: str) -> str:
    return subprocess.run(cmd, capture_output=True, text=True, check=True).stdout


class Build:
    def __init__(self, ver: str, layout: str = ""):
        base = ROOT / BUILD / layout
        self.rom = (base / f"paperboy.{ver}.z64").read_bytes()
        text = (base / f"paperboy.{ver}.map").read_text()
        text = re.sub(r"^( \.\S+)\n\s+", r"\1 ", text, flags=re.M)
        self.sections = {(o, s): (int(a, 16), int(n, 16)) for s, a, n, o in SECTION.findall(text)
                         if int(n, 16) and int(a, 16)}  # at 0: a second copy of an inline function, dropped
        elf = str(base / f"paperboy.{ver}.elf")
        self.syms = {}
        for ln in run(f"{CROSS}nm", elf).splitlines():
            p = ln.split()
            if len(p) == 3:
                self.syms[p[2]] = int(p[0], 16)
        self.segs = [(self.syms[f"{s}_VRAM"], self.syms[f"{s}_ROM_START"],
                      self.syms[f"{s}_ROM_END"] - self.syms[f"{s}_ROM_START"]) for s in ("entry", "main", "seg2", "seg3")]
        self.relocs = {}
        if layout:
            for ln in run(f"{CROSS}readelf", "-rW", elf).splitlines():
                p = ln.split()
                if len(p) > 2 and p[2].startswith("R_MIPS_"):
                    self.relocs[int(p[0], 16)] = p[2]

    def read(self, addr: int, size: int) -> list[int]:
        for vram, rom, n in self.segs:
            if vram <= addr < vram + n:
                b = self.rom[rom + addr - vram:rom + addr - vram + size]
                return [int.from_bytes(b[i:i + 4], "big") for i in range(0, len(b) - len(b) % 4, 4)]
        raise ValueError(hex(addr))


def object_relocs(objects: list[str]) -> dict[tuple[str, str], dict[int, tuple[str, str]]]:
    """(object, section) -> {offset: (type, symbol)} of the objects' own relocations."""
    out: dict[tuple[str, str], dict[int, tuple[str, str]]] = {}
    obj, cur = objects[0], {}
    for ln in run(f"{CROSS}readelf", "-rW", *objects).splitlines():
        if ln.startswith("File: "):
            obj = ln[6:].strip()
        elif ln.startswith("Relocation section '"):
            cur = out.setdefault((obj, ln.split("'")[1].removeprefix(".rel")), {})
        else:
            f = ln.split()
            if len(f) >= 5 and f[2].startswith("R_MIPS_"):
                cur[int(f[0], 16)] = (f[2], f[4])
    return out


def pair_hi(words: list[int], rels: dict[int, tuple[str, str]], i: int) -> int | None:
    """The index of the `lui %hi` whose register the %lo instruction i uses: the last one before it
    with the same symbol and register, followed through `addu reg, reg, index` and moves."""
    sym, reg = rels[4 * i][1], words[i] >> 21 & 31
    for j in range(i - 1, -1, -1):
        w = words[j]
        rel = rels.get(4 * j)
        if rel == ("R_MIPS_HI16", sym) and w >> 16 & 31 == reg:
            return j
        if w >> 26 == 0 and w & 0x3F == 0x21 and w >> 11 & 31 == reg:  # addu reg, rs, rt
            rs, rt = w >> 21 & 31, w >> 16 & 31
            for k in range(j - 1, max(-1, j - 60), -1):
                if rels.get(4 * k) == ("R_MIPS_HI16", sym) and words[k] >> 16 & 31 in (rs, rt):
                    return k
    return None


def lui_address(words: list[int], i: int) -> int | None:
    """The address a `lui` builds, if the first instruction that reads its register completes one."""
    before = words[i - 1] if i else 0
    if before >> 16 == 0x1000 or before >> 26 == 2 or before & 0xFC1FFFFF == 8:
        return None  # in the delay slot of a jump: what follows does not run next
    reg, upper = words[i] >> 16 & 31, (words[i] & 0xFFFF) << 16
    for w in words[i + 1:i + 24]:
        op, rs, rt, rd = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31
        if rs == reg and op not in (2, 3, 0x10, 0x11):
            if op == 0x0D:
                return upper | w & 0xFFFF
            return upper + sext(w) & 0xFFFFFFFF if op == 0x09 or op >= 0x20 else None
        if rt == reg or op == 0 and rd == reg:  # read as the second operand, or overwritten
            return None
    return None


def sext(w: int) -> int:
    return ((w & 0xFFFF) ^ 0x8000) - 0x8000


def check(ver: str, old: Build, layout: str) -> int:
    new = Build(ver, layout)
    moves = sorted((a, n, new.sections[k][0]) for k, (a, n) in old.sections.items() if k in new.sections)
    starts = [m[0] for m in moves]
    lo, hi = old.syms["entry_VRAM"], old.syms["seg3_VRAM_END"]
    linker: dict[int, set[int]] = {}
    for name, a in old.syms.items():
        if name in new.syms and (re.search(r"_(VRAM|START|END)$", name) or name in ANCHORS):
            linker.setdefault(a, set()).add(new.syms[name])

    def places(addr: int) -> set[int]:
        """Where the retail address addr may be now."""
        out = set(linker.get(addr, ()))
        i = bisect.bisect_right(starts, addr) - 1
        for a, n, b in moves[max(0, i - 1):i + 1]:
            if a <= addr <= a + n:
                out.add(b + addr - a)
        if not out and 0 < addr < 0x400000:  # a physical address (RSP, RDP)
            out = {p - 0x80000000 for p in places(addr + 0x80000000)}
        return out

    def in_object(addr: int) -> bool:
        i = bisect.bisect_right(starts, addr) - 1
        return i >= 0 and moves[i][0] <= addr < moves[i][0] + moves[i][1]

    symbols = {a for n, a in old.syms.items() if lo <= a < hi}
    problems: list[str] = []
    obj_rels = object_relocs(sorted({o for o, _ in new.sections if not o.endswith("link_lists.o")}))
    count = {"words": 0, "pointers": 0, "jumps": 0, "hi/lo": 0, "hi/lo unpaired": 0, "known": 0}

    def problem(where: str, text: str, key: tuple[str, int]) -> None:
        if key in KNOWN:
            count["known"] += 1
        else:
            problems.append(f"{where}: {text}")

    for (obj, sect), (a, n) in sorted(old.sections.items(), key=lambda kv: kv[1][0]):
        if sect.startswith(".bss") or not lo <= a < hi or (obj, sect) not in new.sections:
            continue
        b, n2 = new.sections[(obj, sect)]
        rel = obj.split(f"{BUILD}/", 1)[1]
        text = sect.startswith(".text")
        if n != n2:
            problems.append(f"{rel}({sect}): size 0x{n:X} -> 0x{n2:X}")
            continue
        ws, vs = old.read(a, n), new.read(b, n)
        rsp = "/rsp/" in rel
        rels = obj_rels.get((obj, sect), {})
        for i, (w, v) in enumerate(zip(ws, vs)):
            r = new.relocs.get(b + 4 * i)
            where, key = f"{rel}({sect})+0x{4 * i:X}", (f"{rel}({sect})", 4 * i)
            count["words"] += 1
            if r is None:
                if w != v:
                    problem(where, f"{w:08X} -> {v:08X} without a relocation", key)
                elif rsp:
                    continue
                elif not text and w in symbols:
                    problem(where, f"{w:08X} is the address of a symbol, without a relocation", key)
                elif text and w >> 26 in (2, 3) and in_object((w & 0x3FFFFFF) << 2 | 0x80000000):
                    problem(where, f"{w:08X} jumps to a fixed address, without a relocation", key)
                elif text and w >> 26 == 0x0F and lo >> 16 <= w & 0xFFFF <= hi >> 16:
                    t = lui_address(ws, i)
                    if t is not None and in_object(t):
                        problem(where, f"a lui builds {t:08X}, inside an object, without a relocation", key)
                continue
            if r == "R_MIPS_32":
                count["pointers"] += 1
                if lo <= w < hi and v not in places(w) or not lo <= w < hi and w != v:
                    problem(where, f"pointer {w:08X} -> {v:08X}, its target is now at "
                            f"{'/'.join(f'{p:08X}' for p in places(w)) or '?'}", key)
            elif r == "R_MIPS_26":
                count["jumps"] += 1
                t, u = ((x & 0x3FFFFFF) << 2 | 0x80000000 for x in (w, v))
                if u not in places(t):
                    problem(where, f"jump {t:08X} -> {u:08X}", key)
            elif r == "R_MIPS_LO16":
                j = pair_hi(ws, rels, i)
                if j is None:
                    count["hi/lo unpaired"] += 1
                    if VERBOSE:
                        print(f"  unpaired: {where} {rels[4 * i][1]}")
                    continue
                count["hi/lo"] += 1
                t, u = (((x[j] & 0xFFFF) << 16) + sext(x[i]) & 0xFFFFFFFF for x in (ws, vs))
                if u not in places(t) and not (t == u and not lo <= t < hi and t >= 0x80000000):
                    problem(where, f"address {t:08X} -> {u:08X}, its target is now at "
                            f"{'/'.join(f'{p:08X}' for p in places(t)) or '?'}", key)
    a, b = old.syms["jam_ROM_START"], old.syms["jam_ROM_END"]
    c = new.syms["jam_ROM_START"]
    if old.rom[a:b] != new.rom[c:c + b - a]:
        problems.append("the archive's bytes differ at its new ROM offset")
    for p in problems[:60]:
        print(f"  {p}")
    if len(problems) > 60:
        print(f"  ... {len(problems) - 60} more")
    by = len({m[2] - m[0] for m in moves})
    print(f"{ver} {layout}: {len(moves)} sections moved by {by} distances; "
          + ", ".join(f"{v} {k}" for k, v in count.items())
          + f"; heap 0x{0x80400000 - new.syms['seg3_VRAM_END']:X} (base 0x{0x80400000 - hi:X}); {len(problems)} problem(s)")
    return len(problems)


VERBOSE = "-v" in sys.argv
BUILD = ""  # the build folder, from the root
ANCHORS = {ln.split("\t")[0] for ln in (ROOT / "config/shift_syms.tsv").read_text().splitlines()[1:]}


def main() -> int:
    if len(sys.argv) < 2 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    args = [x for x in sys.argv[2:] if x != "-v"]
    base = ""
    if "--base" in args:
        i = args.index("--base")
        base = args[i + 1]
        del args[i:i + 2]
    global BUILD
    BUILD = f"build/{sys.argv[1]}"
    if "--build" in args:
        i = args.index("--build")
        BUILD = args[i + 1]
        del args[i:i + 2]
    old = Build(sys.argv[1], base)
    return 1 if sum([check(sys.argv[1], old, la) for la in args or LAYOUTS if la != base]) else 0


if __name__ == "__main__":
    sys.exit(main())
