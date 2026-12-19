#!/usr/bin/env python3
"""Compile game TUs and compare every section with the ROM, in seconds (the full build is the final check).

    tools/tu_check.py [-v us|pal|all] [-O2|-O3] [--src VARIANT.cpp] [-n LINES] TU ...

TU is a source file or its id (`src/seg2/menu_input[.cpp]`). The object is placed at the TU's addresses
(tus.csv for .text, the config pieces for .rodata/.data, `data` pieces too), its relocations are applied with
the symbols of the last matching build, and each section is compared with the ROM's bytes. Printed per section:
the size against the piece's (compiled data may end early: padding for tools/obj_fit.py; code may not) and the first
words that differ, with the symbol they lie in; for .text also the functions that are not at their place.
-O2/-O3 try a flag the Makefile does not give; --src compiles another file in the TU's place.
Exit status: 0 if every section's bytes match.
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from functools import cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402
import compare_func as cf  # noqa: E402
import sect_split  # noqa: E402
from ultralib import parse_elf  # noqa: E402

R32, R26, RHI, RLO = 2, 4, 5, 6


@cache
def layout(ver: str):
    return sect_split.seg_layout(ver)


@cache
def rom(ver: str) -> bytes:
    return (ROOT / cf.BASEROMS[ver]).read_bytes()


@cache
def o3(ver: str) -> frozenset[str]:
    return frozenset(cf.make_var("print-o3-srcs", ver))


@cache
def symbols(ver: str) -> dict[str, int]:
    out = cf.must([f"{cf.CROSS}nm", str(ROOT / f"build/{ver}/paperboy.{ver}.elf")], "nm").stdout
    return {p[2]: int(p[0], 16) for p in (ln.split() for ln in out.splitlines()) if len(p) == 3}


def to_vram(ver: str, off: int) -> int:
    _, r, v = max((s for s in layout(ver) if s[1] <= off), key=lambda s: s[1])
    return off - r + v


def to_rom(ver: str, vram: int) -> int:
    _, r, v = max((s for s in layout(ver) if s[2] <= vram), key=lambda s: s[2])
    return vram - v + r


@cache
def pieces(ver: str) -> dict[str, dict[str, tuple[int, int]]]:
    """tu -> section -> (vram, size)."""
    out: dict[str, dict[str, tuple[int, int]]] = {}
    marks = []  # every line that starts a piece: (rom, section or None, tu)
    for ln in (ROOT / f"config/{ver}/splat.{ver}.yaml").read_text().splitlines():
        if m := re.match(r"\s*- \[0x([0-9A-Fa-f]+), ([.\w]+), ([^\]]+)\]", ln):
            kind = m[2].lstrip(".")
            marks.append((int(m[1], 16), "." + kind if kind in ("rodata", "data") else None, m[3]))
        elif m := re.match(r"\s*start: 0x([0-9A-Fa-f]+)", ln):  # the next segment ends the last piece
            marks.append((int(m[1], 16), None, ""))
        elif m := re.match(r"\s*- \{ start: 0x([0-9A-Fa-f]+), type: \.?bss, vram: 0x([0-9A-Fa-f]+), name: ([^ }]+)", ln):
            marks.append((int(m[1], 16), None, m[3]))
            out.setdefault(m[3], {})[".bss"] = (int(m[2], 16), 0)
    for (a, k, tu), (b, _, _) in zip(marks, marks[1:]):
        if k:
            out.setdefault(tu, {})[k] = (to_vram(ver, a), b - a)
    for r in atlas.read_csv(atlas.TUS, atlas.TU_FIELDS):
        if r["category"] == "game" and r[ver]:
            a, b = (int(x, 16) for x in r[ver].split("-"))
            out.setdefault(r["tu"], {})[".text"] = (to_vram(ver, a), b - a)
    return out


def check(tu: str, ver: str, opt: str | None, src: Path | None, limit: int) -> tuple[bool, list[str]]:
    path = f"{tu}.cpp"
    flag = opt or ("-O3" if path in o3(ver) else "-O2")
    out, good = [], True
    with tempfile.TemporaryDirectory() as t:
        tmp = Path(t)
        cf.preprocess(src or ROOT / path, ver, tmp / "in.i")
        flags = [flag if f == "-O2" else f for f in cf.make_var("print-cflags", ver)]
        obj = parse_elf(cf.compile_obj("sn281", "modern", flags, tmp / "in.i", tmp, cxx=True).read_bytes(), tu)
    place = pieces(ver).get(tu, {})
    syms = symbols(ver)

    def addr(s) -> int:
        if s.sect in place:
            return place[s.sect][0] + s.value
        return syms.get(s.name, 0) if s.sect != "ABS" else s.value

    for sect in (".text", ".rodata", ".data"):
        size = obj.size(sect)
        base, want = place.get(sect, (0, 0))
        if not size and not want:
            continue
        if not want:
            out.append(f"  {sect}: 0x{size:X} bytes, no piece in the config")
            good = False
            continue
        b = bytearray(obj.data.get(sect, b""))
        hi = []
        missing = set()
        for off, typ, s in obj.rels.get(sect, []):
            w, = struct.unpack_from(">I", b, off)
            if s.sect == "UND" and s.name not in syms:
                missing.add(s.name)
            a = addr(s)
            if typ == R32:
                w = (w + a) & 0xFFFFFFFF
            elif typ == R26:
                w = w & 0xFC000000 | (((w & 0x3FFFFFF) + (a >> 2)) & 0x3FFFFFF)
            elif typ == RHI:
                hi.append((off, a))
                continue
            elif typ == RLO:
                lo = (w & 0xFFFF) - ((w & 0x8000) << 1)
                for ho, ha in hi:
                    if ha == a:
                        hw, = struct.unpack_from(">I", b, ho)
                        full = ((hw & 0xFFFF) << 16) + lo + ha
                        struct.pack_into(">I", b, ho, hw & 0xFFFF0000 | ((full + 0x8000) >> 16 & 0xFFFF))
                hi = [h for h in hi if h[1] != a]
                w = w & 0xFFFF0000 | ((lo + a) & 0xFFFF)
            struct.pack_into(">I", b, off, w)
        ro = to_rom(ver, base)
        real = rom(ver)[ro:ro + want]
        bad = [i for i in range(0, min(len(b), want) & ~3, 4) if b[i:i + 4] != real[i:i + 4]]
        rest = min(len(b), want) & 3
        if rest and b[-rest:] != real[len(b) - rest:len(b)]:
            bad.append(len(b) - rest)
        short = sect == ".text" and size != want  # code has no padding: a function is missing
        state = "ok" if not bad and size <= want and not short else "DIFFERS"
        if size > want or bad or short:
            good = False
        tail = "" if size == want else f", piece 0x{want:X}" + ("" if size > want else f" (ends 0x{want - size:X} early)")
        out.append(f"  {sect}: {state} 0x{size:X}{tail}" + (f", {len(bad)} words differ" if bad else ""))
        if missing:
            out.append(f"    not in the last build: {' '.join(sorted(missing))}")
        own = sorted((s.value, s.name) for s in obj.syms if s.sect == sect and s.kind != "SECTION" and not s.name.startswith(("gcc2_compiled", "__gnu_compiled")))
        if sect == ".text" and bad:
            moved = [(n, v + base, syms[n]) for v, n in own if n in syms and syms[n] != v + base]
            out += [f"    {n}: at {v:08X}, the ROM has it at {r:08X}" for n, v, r in moved[:limit]]
        for i in bad[:limit]:
            at = next(((v, n) for v, n in reversed(own) if v <= i), (0, "start"))
            out.append(f"    {base + i:08X} {at[1]}+0x{i - at[0]:X}: {b[i:i + 4].hex()} rom {real[i:i + 4].hex()}")
    return good, [f"{tu} {ver} {flag}: {'match' if good else 'DIFFERENT'}", *out]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-v", "--version", default="all", choices=[*cf.BASEROMS, "all"])
    ap.add_argument("-O2", dest="opt", action="store_const", const="-O2")
    ap.add_argument("-O3", dest="opt", action="store_const", const="-O3")
    ap.add_argument("--src", type=Path)
    ap.add_argument("-n", "--lines", type=int, default=6)
    ap.add_argument("-j", "--jobs", type=int, default=6)
    ap.add_argument("tus", nargs="+")
    a = ap.parse_args()
    vers = list(cf.BASEROMS) if a.version == "all" else [a.version]
    jobs = [(t.removesuffix(".cpp"), v) for t in a.tus for v in vers]
    for v in vers:
        symbols(v), pieces(v), o3(v), rom(v)

    def one(j):
        try:
            return check(*j, a.opt, a.src, a.lines)
        except SystemExit as e:
            return False, [f"{j[0]} {j[1]}: does not compile", str(e)[:1500]]

    ok = True
    with ThreadPoolExecutor(a.jobs) as ex:
        for good, lines in ex.map(one, jobs):
            ok &= good
            print("\n".join(lines))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
