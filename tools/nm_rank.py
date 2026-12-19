#!/usr/bin/env python3
"""Rank the NON_MATCHING drafts by their distance from the ROM.

    tools/nm_rank.py [-v us] [-o out.tsv] [PATTERN ...]     all drafts, or a TU's / the functions containing PATTERN
    tools/nm_rank.py -d FUNC ...                            aligned diff of single drafts

Compiles each source with -DNON_MATCHING and aligns every draft (the functions of
research/nonmatching/tiers.csv) with the ROM's code. Two distances per function:
  diff   instructions that differ after alignment (0: the function matches)
  shape  the same with register numbers ignored: 0 means only registers differ
A branch or jump inside the function that goes to another place than the ROM's counts as one.
`calls` lists the relocated symbols that only one side has (`-` draft, `+` ROM), unnamed literals by
value: a wrong callee, global or constant, which tools/compare_func.py masks. Needs a matching build (make VERSION=<ver>).
"""
from __future__ import annotations

import argparse
import csv
import difflib
import re
import sys
import tempfile
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import compare_func as cf  # noqa: E402
import rabbitizer  # noqa: E402

ROOT = cf.ROOT
REG = re.compile(r"\$(?:f?\w+)")


def relocs_of(obj: Path, want: str = "text") -> dict[int, tuple[str, str]]:
    out, section = {}, None
    for ln in cf.must([f"{cf.CROSS}readelf", "-rW", str(obj)], "readelf").stdout.splitlines():
        if m := re.match(r"Relocation section '\.rela?\.(\S+)'", ln):
            section = m[1]
        elif section == want and (p := ln.split()) and len(p) >= 5 and p[2].startswith("R_MIPS_"):
            out[int(p[0], 16)] = (p[2], p[4])
    return out


def text(words: list[int], vram: int, rel: dict[int, tuple[str, str]]) -> list[str]:
    """Disassembly with branch targets made relative and relocated fields replaced by `sym`."""
    out = []
    for k, w in enumerate(words):
        s = cf.dis(w, vram + 4 * k)
        s = re.sub(r"\s+", " ", s)
        ins = rabbitizer.Instruction(w, vram=vram + 4 * k)
        if k * 4 in rel:
            s = re.sub(r"(-?0x[0-9A-Fa-f]+|-?\b\d+\b|\bfunc_\w+)(?=(\(\$\w+\))?$)", "sym", s)
        elif ins.isBranch():
            s = re.sub(r"\. \+ 4 \+.*$|\S+$", f".{ins.getBranchOffset() // 4:+d}", s)
        out.append(s)
    return out


def aligned(a: list[str], b: list[str]) -> list[tuple[str, str, str]]:
    key = lambda s: re.sub(r"\.[+-]\d+$", ".b", s)  # alignment ignores branch distances
    rows = []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, [*map(key, a)], [*map(key, b)], False).get_opcodes():
        if tag == "equal":
            rows += [("  ", x, y) for x, y in zip(a[i1:i2], b[j1:j2])]
        else:
            n = max(i2 - i1, j2 - j1)
            l = a[i1:i2] + [""] * (n - i2 + i1)
            r = b[j1:j2] + [""] * (n - j2 + j1)
            rows += [("!!", x, y) for x, y in zip(l, r)]
    return rows


class Rom:
    def __init__(self, ver: str):
        self.elf = ROOT / f"build/{ver}/paperboy.{ver}.elf"
        self.rom = (ROOT / cf.BASEROMS[ver]).read_bytes()
        self.syms = cf.nm_sizes(self.elf)
        with (ROOT / "atlas/symbols.csv").open() as f:
            self.rodata = {r["name"] for r in csv.DictReader(f) if r["kind"] == "rodata"}
        self.secs = []
        for ln in cf.must([f"{cf.CROSS}objdump", "-hw", str(self.elf)], "objdump").stdout.splitlines():
            p = ln.split()
            if len(p) >= 6 and p[0].isdigit() and "LOAD" in ln:
                self.secs.append((int(p[3], 16), int(p[2], 16), int(p[4], 16)))

    def name(self, s: str) -> str:
        """A symbol, or the value of one in .rodata (not a vtable)."""
        ro = s in self.rodata and s in self.syms and not s.startswith("_vt.")
        return literal(self.bytes(self.syms[s][0], 64)) if ro else s

    def bytes(self, vram: int, size: int) -> bytes:
        off = next(lma + vram - vma for vma, sz, lma in self.secs if vma <= vram < vma + sz)
        return self.rom[off:off + size]

    def words(self, name: str) -> tuple[int, list[int]]:
        vram, size, _ = self.syms[name]
        b = self.bytes(vram, size)
        return vram, [int.from_bytes(b[k:k + 4], "big") for k in range(0, len(b), 4)]


def literal(b: bytes) -> str:
    """A constant by value: its string, or its first word."""
    t = b.split(b"\0")[0]
    return repr(t.decode()) if len(t) > 1 and all(9 <= c < 127 for c in t) else "0x" + b[:4].hex()


def draft_calls(obj: Path, rel: dict[int, tuple[str, str]], code: bytes, rom: "Rom") -> Counter:
    """The symbols a compiled function refers to; its own .rodata by value (`code`: the function)."""
    data = obj.with_suffix(".ro")
    cf.must([f"{cf.CROSS}objcopy", "-O", "binary", "-j", ".rodata", str(obj), str(data)], "objcopy")
    ro, c, hi = data.read_bytes(), Counter(), {}
    tables, where = relocs_of(obj, "rodata"), {}  # a relocated word: a jump table
    for ln in cf.must([f"{cf.CROSS}nm", "-a", str(obj)], "nm").stdout.splitlines():
        p = ln.split()
        if len(p) == 3 and p[1] in "rR":
            where[p[2]] = int(p[0], 16)
    for off, (t, s) in sorted(rel.items()):
        imm = int.from_bytes(code[off + 2:off + 4], "big")
        if t == "R_MIPS_HI16":
            hi[s] = imm
        elif t == "R_MIPS_LO16":
            at = where.get(s, 0) + (hi.get(s, 0) << 16) + (imm ^ 0x8000) - 0x8000
            local = s == ".rodata" or s in where and not s.startswith("_vt.")
            if not (local and at in tables):
                c[literal(ro[at:at + 64]) if local else rom.name(s)] += 1
        elif t == "R_MIPS_26":
            c[s] += 1
    return c


def rom_calls(ver: str, tu: str, name: str, rom: "Rom") -> Counter:
    """The symbols the ROM's function refers to (from its splat asm); unnamed .rodata by value."""
    f = ROOT / f"asm/{ver}/nonmatchings/{tu}/{name}.s"
    if not f.exists():
        return None
    body = re.split(r"^\s*\.section \.text", f.read_text(), flags=re.M)[-1]
    c = Counter(re.findall(r"\bjal\s+([\w.$]+)", body))
    for s in re.findall(r"%lo\(([\w.$]+)", body):
        c[rom.name(s)] += 1
    return c


def build(src: str, ver: str, tmp: Path) -> Path:
    o3 = cf.make_var("print-o3-srcs", ver)
    d = tmp / src.replace("/", "_")
    d.mkdir()
    cf.preprocess(ROOT / src, ver, d / "in.i", ["NON_MATCHING"])
    return cf.compile_obj("sn281", "modern", ["-O3" if src in o3 else "-O2"], d / "in.i", d, cxx=src.endswith(".cpp"))


def targets(words: list[int], at: int, local: set[int]) -> dict[int, int]:
    """Instruction index -> index of the target of each branch, and of each `j` of `local`; `at` is the
    function's address in the `j`s' own address space."""
    out = {}
    for k, w in enumerate(words):
        ins = rabbitizer.Instruction(w)
        if w >> 26 == 2:
            if k in local:
                out[k] = (((w & 0x3FFFFFF) << 2) - (at & 0xFFFFFFF)) // 4
        elif ins.isBranch():
            out[k] = k + ins.getBranchOffset() // 4
    return {k: t for k, t in out.items() if 0 <= t < len(words)}


def check_targets(rows: list[tuple[str, str, str]], a: dict[int, int], b: dict[int, int]) -> list[tuple[str, str, str]]:
    """Mark aligned branches and jumps that do not go to the same place of the alignment. Places with only
    differing lines between them count as the same one."""
    pa, pb = [], []
    for n, (_, x, y) in enumerate(rows):
        pa += [n] * bool(x)
        pb += [n] * bool(y)
    ia, ib = {n: k for k, n in enumerate(pa)}, {n: k for k, n in enumerate(pb)}
    out = []
    for n, (m, x, y) in enumerate(rows):
        ta, tb = a.get(ia.get(n)), b.get(ib.get(n))
        if m != "!!" and ta is not None and tb is not None:
            lo, hi = sorted((pa[ta], pb[tb]))
            if any(r[0] != "!!" for r in rows[lo:hi]):
                m, x, y = "!!", f"{x} (to {pa[ta]})", f"{y} (to {pb[tb]})"
        out.append((m, x, y))
    return out


def compare_obj(obj: Path, name: str, rom: Rom) -> dict:
    """One function of a compiled object against the ROM."""
    rel = relocs_of(obj)
    raw, _ = cf.text_bytes_and_relocs(obj, obj.parent)
    off, size, _ = cf.nm_sizes(obj)[name]
    mine = [int.from_bytes(raw[k:k + 4], "big") for k in range(off, off + size, 4)]
    frel = {k - off: v for k, v in rel.items() if off <= k < off + size}
    vram, theirs = rom.words(name)
    # the ROM has no relocations: mask its fields where the aligned instruction of the draft has one
    jump = lambda s: re.sub(r"^(j(?:al)?) .*", r"\1 sym", s)
    lui = re.compile(r"^lui (\$\w+), .*0x80\w\w\b.*$")
    a = [jump(s) for s in text(mine, vram, frel)]
    raw_b = [jump(s) for s in text(theirs, vram, {})]
    b = [lui.sub(r"lui \1, sym", s) for s in raw_b]
    field = r"(-?0x[0-9A-Fa-f]+|-?\b\d+\b|\(\S+ [^)]*\))(?=(\(\$\w+\))?$)"
    rows = [("  ", x, y) if m == "!!" and "sym" in x and x.replace("sym", "") == re.sub(field, "", y) else (m, x, y)
            for m, x, y in aligned(a, b)]
    k = 0  # a constant such as 0x80000000 is no address: equal as it stands
    for n, (m, x, y) in enumerate(rows):
        if y:
            rows[n] = ("  ", x, raw_b[k]) if m == "!!" and x == raw_b[k] else (m, x, y)
            k += 1
    inside = {k // 4 for k, (_, sym) in frel.items() if sym in (".text", name)}
    at = {k // 4: 0 if sym == name else off for k, (_, sym) in frel.items()}
    mine_to = targets(mine, off, {k for k in inside if at[k] == off}) | targets(mine, 0, {k for k in inside if not at[k]})
    rom_to = targets(theirs, vram, set(range(len(theirs))))
    rows = check_targets(rows, mine_to, rom_to)
    strip = lambda s: REG.sub("$", s)
    shape = sum(m == "!!" for m, _, _ in aligned([strip(x) for _, x, _ in rows if x],
                                                 [strip(y if m == "!!" else x) for m, x, y in rows if y]))
    return dict(size=len(theirs), mine=len(mine), diff=sum(m == "!!" for m, _, _ in rows), shape=shape, rows=rows,
                refs=draft_calls(obj, frel, raw[off:off + size], rom))


def measure(tu: str, names: list[str], ver: str, rom: Rom, tmp: Path) -> list[dict]:
    src = next(f"{tu}{e}" for e in (".cpp", ".c") if (ROOT / f"{tu}{e}").exists())
    try:
        obj = build(src, ver, tmp)
    except SystemExit as e:
        return [dict(function=n, tu=tu, error=str(e).splitlines()[0]) for n in names]
    syms, out = cf.nm_sizes(obj), []
    for n in names:
        if n not in syms or n not in rom.syms:
            out.append(dict(function=n, tu=tu, error="not defined by the source" if n not in syms else "not in the ELF"))
            continue
        r, calls = compare_obj(obj, n, rom), ""
        if (theirs := rom_calls(ver, tu, n, rom)) is not None:
            keep = lambda s: not re.match(r"(\.|\$|0x80)", s)  # no jump tables
            calls = " ".join([f"-{s}" for s in r["refs"] if keep(s) and s not in theirs]
                             + [f"+{s}" for s in theirs if keep(s) and s not in r["refs"]])
        out.append(dict(r, function=n, tu=tu, calls=calls))
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-v", "--version", default="us", choices=list(cf.BASEROMS))
    ap.add_argument("-d", "--show", action="store_true", help="print the aligned diff of each function")
    ap.add_argument("-f", "--full", action="store_true", help="with -d: every line, not only those near a difference")
    ap.add_argument("-o", "--out", type=Path, help="write the table here (TSV)")
    ap.add_argument("-j", "--jobs", type=int, default=6)
    ap.add_argument("patterns", nargs="*")
    a = ap.parse_args()
    rom, todo, tier = Rom(a.version), {}, {}
    for r in csv.DictReader((ROOT / "research/nonmatching/tiers.csv").open()):
        if a.patterns and not any(p == r["tu"] or p in r["function"] for p in a.patterns):
            continue
        todo.setdefault(r["tu"], []).append(r["function"])
        tier[r["function"]] = r["tier"]
    with tempfile.TemporaryDirectory(prefix="nmrank_", dir=ROOT / "build") as t:
        with ThreadPoolExecutor(a.jobs) as ex:
            res = [x for l in ex.map(lambda kv: measure(*kv, a.version, rom, Path(t)), todo.items()) for x in l]
    res.sort(key=lambda r: (r.get("diff", 1e9), r["function"]))
    lines = ["diff\tshape\tsize\tmine\ttier\tfunction\ttu\tcalls"]
    for r in res:
        if "error" in r:
            lines.append(f"-\t-\t-\t-\t{tier[r['function']]}\t{r['function']}\t{r['tu']}\tERROR {r['error']}")
        else:
            lines.append("\t".join(str(x) for x in (r["diff"], r["shape"], r["size"], r["mine"], tier[r["function"]],
                                                    r["function"], r["tu"], r["calls"])))
    if a.out:
        a.out.write_text("\n".join(lines) + "\n")
    else:
        print("\n".join(lines))
    if a.show:
        for r in res:
            if "rows" in r:
                print(f"\n== {r['function']}  (draft | ROM)")
                near = {j for k, row in enumerate(r["rows"]) if row[0] == "!!" for j in range(k - 3, k + 4)}
                for k, (m, x, y) in enumerate(r["rows"]):
                    if k not in near and not a.full:
                        continue
                    print(f"{m} {k:4d} {x:<44} | {y}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
