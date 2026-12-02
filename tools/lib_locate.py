#!/usr/bin/env python3
"""Compile a library source file with the game pipeline and find each of its functions in the ROM.

    tools/lib_locate.py [-v VER] [--cc sn281|sn272] [--opt=-O2] file.c|file.cpp [extra cpp flags...]

For library identification (phase 3): the file is preprocessed with the Makefile's flags plus the
extra ones (e.g. `-Iultralib/include/PR -D_OLD_AUDIO_LIBRARY`), compiled with the chosen SN kit and
assembled with modern-asn64. Each function's .text is searched in every code segment of the ROM
with relocated fields masked (`tools/ultralib.py text_matches`). Prints one line per function:
its ROM offsets, or `-` and, with --near, the best partial match (share of equal words) at
0x10-aligned offsets in a window around the previous hit, which shows changed functions.
"""
from __future__ import annotations

import argparse
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import ultralib  # noqa: E402

ROMS = {"us": "baserom.z64", "pal": "baserom.pal.z64"}
CODE = {"us": (0x1000, 0x1106A0), "pal": (0x1000, 0x1108B0)}
KITS = {"sn281": "tools/sn/gcc-2.8.1-sn", "sn272": "tools/sn/gcc-2.7.2-sn0001"}
MASK = {ultralib.R_MIPS_HI16: 0xFFFF0000, ultralib.R_MIPS_LO16: 0xFFFF0000,
        ultralib.R_MIPS_26: 0xFC000000, ultralib.R_MIPS_32: 0}


def sh(cmd: list[str]) -> str:
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    if r.returncode:
        sys.exit(f"failed: {' '.join(cmd)}\n{r.stdout}{r.stderr}")
    return r.stdout


def build(src: Path, ver: str, cc: str, opt: list[str], extra: list[str], tmp: Path) -> bytes:
    cxx = src.suffix == ".cpp"
    cpp = sh(["make", "-s", "print-cxxcpp" if cxx else "print-cpp", f"VERSION={ver}"]).split()
    asf = sh(["make", "-s", "print-c-asflags", f"VERSION={ver}"]).split()
    i, s, o = tmp / "in.i", tmp / "out.s", tmp / "out.o"
    sh([*cpp, *extra, str(src.resolve()), "-o", str(i)])
    sh(["wibo", f"{KITS[cc]}/{'cc1pln64' if cxx else 'cc1n64'}.exe", "-quiet", *opt, "-G0", str(i), "-o", str(s)])
    sh([sys.executable, "tools/modern-asn64/modern-asn64.py", "mips-linux-gnu-as", str(s), *asf, "-o", str(o)])
    return o.read_bytes()


def func_words(obj: ultralib.Obj) -> list[tuple[str, list[tuple[int, int]]]]:
    text = obj.data.get(".text", b"")
    relo = {off: MASK.get(typ, 0xFFFFFFFF) for off, typ, _ in obj.rels.get(".text", [])}
    funcs = sorted((s.value, s.name) for s in obj.syms if s.sect == ".text" and s.kind == "FUNC")
    out = []
    for k, (start, name) in enumerate(funcs):
        end = funcs[k + 1][0] if k + 1 < len(funcs) else len(text)
        out.append((name, [(struct.unpack_from(">I", text, a)[0], relo.get(a, 0xFFFFFFFF))
                           for a in range(start, end, 4)]))
    return out


def find(words: list[tuple[int, int]], rom: bytes, lo: int, hi: int) -> list[int]:
    anchor = next(((k, w) for k, (w, m) in enumerate(words) if m == 0xFFFFFFFF and w), None)
    if anchor is None:
        return []
    ak, aw = anchor
    key, out = struct.pack(">I", aw), []
    pos = rom.find(key, lo + 4 * ak, hi)
    while pos != -1:
        at = pos - 4 * ak
        if at % 4 == 0 and all((w ^ struct.unpack_from(">I", rom, at + 4 * k)[0]) & m == 0
                               for k, (w, m) in enumerate(words)):
            out.append(at)
        pos = rom.find(key, pos + 4, hi)
    return out


def near(words: list[tuple[int, int]], rom: bytes, around: int, span: int) -> tuple[float, int]:
    best = (0.0, -1)
    for at in range(max(around - span, 0) & ~3, around + span, 4):
        eq = sum((w ^ struct.unpack_from(">I", rom, at + 4 * k)[0]) & m == 0 for k, (w, m) in enumerate(words))
        best = max(best, (eq / len(words), at))
    return best


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-v", "--version", default="us", choices=list(ROMS))
    ap.add_argument("--cc", default="sn281", choices=list(KITS))
    ap.add_argument("--opt", default="-O2")
    ap.add_argument("--near", type=lambda x: int(x, 0), default=0, metavar="SPAN",
                    help="for a function not found, best partial match within SPAN bytes of the last hit")
    ap.add_argument("src", type=Path)
    a, extra = ap.parse_known_args()
    rom = (ROOT / ROMS[a.version]).read_bytes()
    lo, hi = CODE[a.version]
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as t:
        obj = ultralib.parse_elf(build(a.src, a.version, a.cc, a.opt.split(), extra, Path(t)), a.src.name)
    last, found, total = None, 0, 0
    for name, words in func_words(obj):
        total += 1
        hits = find(words, rom, lo, hi) if len(words) >= 2 else []
        if hits:
            found += 1
            print(f"  {name:32} {len(words) * 4:#7x}  " + " ".join(f"{h:X}" for h in hits[:4]))
            last = hits[0] + 4 * len(words)
        elif a.near and last is not None:
            share, at = near(words, rom, last, a.near)
            print(f"  {name:32} {len(words) * 4:#7x}  -   best {share:.0%} at {at:X}")
        else:
            print(f"  {name:32} {len(words) * 4:#7x}  -")
    print(f"# {a.src}: {found}/{total} functions found exactly")
    return 0


if __name__ == "__main__":
    sys.exit(main())
