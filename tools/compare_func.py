#!/usr/bin/env python3
"""Compile a C or C++ file with a candidate toolchain and diff functions against the original ROM.

    tools/compare_func.py [-v us] [-t sn272|sn281|kmc|egcs] [--as asn64|modern] [-O FLAGS] [--show]
                          [-D NAME ...] file.c|file.cpp func[:romname] [...]

The function names must match the ROM symbols (as in asm/<ver>/ and the built ELF). A C++ symbol
whose ROM label is still a placeholder is given as `ours:rom`, e.g. `alloc__8HeapPoollUl:func_8004ABD0`.
A `.cpp` file is preprocessed with `make print-cxxcpp` and compiled with the kit's cc1pln64
(KMC: cc1plus); a `.c` file with `make print-cpp` and cc1n64.
Relocated fields (hi16/lo16/jal targets) are masked on both sides, so references to
symbols that don't exist yet in C still compare equal. Requires a matching build
(`make VERSION=<ver>` ending OK): symbol addresses/sizes and section ROM addresses come from
build/<ver>/paperboy.<ver>.elf, so a build whose layout has shifted compares the wrong bytes.

Toolchains (SN kits installed by tools/setup/setup_sn.sh; default sn281, the game's):
  sn272  SN cc1n64 "2.7.2.SN32.3.7 Build 0001" + Psy-Q ASN64 2.56
  sn281  SN cc1n64 "2.8.1 SN32 BUILD 4.0.0010" + SN ASN64 2.78
  kmc    KMC GCC 2.7.2 cc1 -> KMC as 2.6                    ($KMC_DIR, default external/kmc-gcc-2.7.2)
  egcs   egcs 1.1.1 cc1 -> GNU as                           ($EGCS_CC1, default external/egcs-1.1.1/cc1)
SN assembler paths (--as):
  modern  tools/modern-asn64/modern-asn64.py emulation -> GNU as (default; what the build uses)
  asn64   the kit's real asn64.exe -> psyq-obj-parser (Psy-Q 2.56 is not the game's exact
          assembler: it splits `s.d` into two swc1 where the ROM has sdc1)

Pass flags with `--opt=...` (argparse rejects `-O -O1`), e.g. `--opt="-O2 -g"`.
`-D NON_MATCHING` compiles the C under `#ifdef NON_MATCHING` instead of its INCLUDE_ASM.
Exit status: 0 if every function matches, 1 otherwise.
"""
from __future__ import annotations

import argparse
import functools
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

import rabbitizer

ROOT = Path(__file__).resolve().parents[1]
BASEROMS = {"us": "baserom.z64", "pal": "baserom.pal.z64"}

SN_KITS = {"sn272": ROOT / "tools/sn/gcc-2.7.2-sn0001", "sn281": ROOT / "tools/sn/gcc-2.8.1-sn"}
SN_PARSER = ROOT / "tools/sn/psyq-obj-parser"
MODERN_ASN64 = ROOT / "tools/modern-asn64/modern-asn64.py"
KMC_DIR = Path(os.environ.get("KMC_DIR", ROOT / "external/kmc-gcc-2.7.2"))
EGCS_CC1 = Path(os.environ.get("EGCS_CC1", ROOT / "external/egcs-1.1.1/cc1"))
CROSS = os.environ.get("CROSS", "mips-linux-gnu-")

DEFAULT_OPT = "-O2"


def run(cmd: list[str], **kw) -> subprocess.CompletedProcess:
    kw.setdefault("cwd", ROOT)  # the Makefile pipeline uses repo-relative -I paths
    r = subprocess.run(cmd, capture_output=True, text=True, **kw)
    return r


def must(cmd: list[str], what: str) -> subprocess.CompletedProcess:
    r = run(cmd)
    if r.returncode != 0:
        sys.exit(f"{what} failed ({' '.join(cmd)}):\n{r.stdout}{r.stderr}")
    return r


@functools.lru_cache(maxsize=None)
def make_var(target: str, ver: str) -> list[str]:
    """A piece of the Makefile's C pipeline (`make print-cpp` etc.), so this tool and the build
    can never drift apart."""
    return must(["make", "-s", "-C", str(ROOT), target, f"VERSION={ver}"], f"make {target}").stdout.split()


def preprocess(src: Path, ver: str, out: Path, defines: list[str] = ()) -> None:
    cpp = make_var("print-cxxcpp" if src.suffix == ".cpp" else "print-cpp", ver)
    must([*cpp, *(f"-D{d}" for d in defines), str(src.resolve()), "-o", str(out)], "cpp")


def compile_obj(tc: str, asm: str, opt: list[str], i_file: Path, tmp: Path, cxx: bool = False) -> Path:
    s_file, o_file = tmp / "out.s", tmp / "out.o"
    if tc in SN_KITS:
        kit = SN_KITS[tc]
        cc1 = "cc1pln64.exe" if cxx else "cc1n64.exe"
        must(["wibo", str(kit / cc1), "-quiet", *opt, "-G0", str(i_file), "-o", str(s_file)], cc1)
        if asm == "asn64":
            obj = tmp / "out.obj"
            must(["wibo", str(kit / "asn64.exe"), "-q", "-G0", str(s_file), "-o", str(obj)], "asn64")
            must([str(SN_PARSER), str(obj), "-o", str(o_file), "-b", "-n", "-s"], "psyq-obj-parser")
        else:
            assemble = [sys.executable, str(MODERN_ASN64), f"{CROSS}as", str(s_file),
                        *make_var("print-c-asflags", "us"), "-o", str(o_file)]
            r = run(assemble)
            # A NON_MATCHING draft can emit a label that one of the TU's stubs also includes
            # (a vtable, a literal): drop those stubs' .include lines and assemble again.
            dup = set(re.findall(r"symbol `([\w.$]+)' is already defined", r.stderr))
            if r.returncode and dup:
                lines = s_file.read_text().splitlines(True)
                inc = re.compile(r'\s*\.include\s+"[^"]*/([\w.$]+)\.s"')
                keep = [ln for ln in lines if not ((m := inc.match(ln)) and m[1] in dup)]
                s_file.write_text("".join(keep))
                print(f"(dropped the stubs of {', '.join(sorted(dup))}: the C defines them)")
                r = run(assemble)
            if r.returncode:
                sys.exit(f"modern-asn64 failed:\n{r.stderr}{r.stdout}")
    elif tc == "kmc":
        must([str(KMC_DIR / ("cc1plus" if cxx else "cc1")), "-quiet", *opt, "-G0", "-mips3", "-mgp32", "-mfp32", str(i_file),
              "-o", str(s_file)], "kmc cc1")
        must([str(KMC_DIR / "as"), "-EB", "-G", "0", "-mips3", str(s_file), "-o", str(o_file)], "kmc as")
    elif tc == "egcs":
        if cxx:
            sys.exit("egcs: no C++ front end configured")
        r = run([str(EGCS_CC1), "-meb", "-quiet", *opt, "-G0", "-mno-abicalls", "-mhard-float",
                 "-mcpu=vr4300", "-mips3", str(i_file), "-o", str(s_file)])
        if not s_file.exists() or s_file.stat().st_size == 0:  # exits nonzero on a harmless -mcpu note
            sys.exit(f"egcs cc1 failed:\n{r.stderr}")
        must([f"{CROSS}as", "-EB", "-G0", "-march=vr4300", "-mabi=32", str(s_file), "-o", str(o_file)], "gas")
    else:
        sys.exit(f"unknown toolchain {tc}")
    return o_file


def nm_sizes(elf: Path) -> dict[str, tuple[int, int, str]]:
    """name -> (value, size, section-type letter)"""
    out = {}
    for ln in must([f"{CROSS}nm", "-S", str(elf)], "nm").stdout.splitlines():
        p = ln.split()
        if len(p) == 4:
            out[p[3]] = (int(p[0], 16), int(p[1], 16), p[2])
        elif len(p) == 3 and p[1] not in "Uw":  # no st_size (e.g. psyq-obj-parser output)
            out[p[2]] = (int(p[0], 16), 0, p[1])
    return out


def text_bytes_and_relocs(obj: Path, tmp: Path) -> tuple[bytes, dict[int, str]]:
    raw = tmp / "text.bin"
    must([f"{CROSS}objcopy", "-O", "binary", "-j", ".text", str(obj), str(raw)], "objcopy")
    relocs = {}
    rel = must([f"{CROSS}readelf", "-rW", str(obj)], "readelf").stdout
    section = None
    for ln in rel.splitlines():
        m = re.match(r"Relocation section '\.rela?\.(\S+)'", ln)
        if m:
            section = m.group(1)
            continue
        m = re.match(r"\s*([0-9a-f]{8})\s+[0-9a-f]+\s+(R_MIPS_\w+)", ln)
        if m and section == "text":
            relocs[int(m.group(1), 16)] = m.group(2)
    return raw.read_bytes(), relocs


def rom_offset(elf: Path, name: str) -> int:
    """ROM offset of a symbol: its section's load address (splat links every section AT(rom))
    plus the symbol's offset in that section."""
    syms = must([f"{CROSS}readelf", "-sW", str(elf)], "readelf").stdout
    ndx = val = None
    for ln in syms.splitlines():
        p = ln.split()
        if len(p) >= 8 and p[7] == name and p[6].isdigit():
            val, ndx = int(p[1], 16), int(p[6])
            break
    if ndx is None:
        sys.exit(f"{name}: no section in {elf.name}")
    for ln in must([f"{CROSS}objdump", "-hw", str(elf)], "objdump").stdout.splitlines():
        p = ln.split()
        if len(p) >= 6 and p[0] == str(ndx - 1):
            vma, lma = int(p[3], 16), int(p[4], 16)
            return lma + (val - vma)
    sys.exit(f"{name}: section {ndx} not found")


MASKS = {"R_MIPS_HI16": 0xFFFF0000, "R_MIPS_LO16": 0xFFFF0000, "R_MIPS_26": 0xFC000000,
         "R_MIPS_GPREL16": 0xFFFF0000, "R_MIPS_32": 0x00000000}


def dis(word: int, vram: int) -> str:
    return rabbitizer.Instruction(word, vram=vram).disassemble()


def compare(name: str, ours: bytes, our_relocs: dict[int, str], rom: bytes, vram: int, show: bool) -> bool:
    n = max(len(ours), len(rom)) // 4
    diffs, masked = 0, 0
    rows = []
    for k in range(n):
        a = int.from_bytes(ours[k * 4:k * 4 + 4], "big") if k * 4 < len(ours) else None
        b = int.from_bytes(rom[k * 4:k * 4 + 4], "big") if k * 4 < len(rom) else None
        mask = MASKS.get(our_relocs.get(k * 4, ""), 0xFFFFFFFF)
        same = a is not None and b is not None and (a & mask) == (b & mask)
        if same and a != b:
            masked += 1
        if not same:
            diffs += 1
        mark = "  " if same else "!!"
        rows.append(f"  {mark} {vram + k*4:08X}  {dis(a, vram + k*4) if a is not None else '':<40} | "
                    f"{dis(b, vram + k*4) if b is not None else ''}")
    size_note = "" if len(ours) == len(rom) else f" size 0x{len(ours):X} vs ROM 0x{len(rom):X};"
    status = "MATCH" if diffs == 0 and len(ours) == len(rom) else f"DIFF ({diffs} insn){size_note}"
    print(f"{name}: {status}  [{len(rom)//4} insns, {masked} reloc-masked]")
    if show or status != "MATCH":
        print(f"  {'':2} {'':8}  {'ours':<40} | rom")
        print("\n".join(rows))
    return status == "MATCH"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-v", "--version", default="us", choices=list(BASEROMS))
    ap.add_argument("-t", "--toolchain", default="sn281", choices=[*SN_KITS, "kmc", "egcs"])
    ap.add_argument("--as", dest="asm", default="modern", choices=["asn64", "modern"],
                    help="SN assembler path (ignored for kmc/egcs)")
    ap.add_argument("-O", "--opt", default=None, help="optimization/codegen flags (default: the Makefile's, -O3 for the game, -O2 for the libraries)")
    ap.add_argument("-D", dest="defines", action="append", default=[], metavar="NAME",
                    help="extra preprocessor define, e.g. -D NON_MATCHING")
    ap.add_argument("--show", action="store_true", help="print side-by-side even on match")
    ap.add_argument("--keep", action="store_true", help="keep temp dir and print its path")
    ap.add_argument("c_file", type=Path)
    ap.add_argument("funcs", nargs="+")
    a = ap.parse_args()

    elf = ROOT / f"build/{a.version}/paperboy.{a.version}.elf"
    if not elf.exists():
        sys.exit(f"{elf} missing; run `make VERSION={a.version}` first")
    rom_syms = nm_sizes(elf)
    rom = (ROOT / BASEROMS[a.version]).read_bytes()
    # the Makefile's per-file -O3 list (O3_SRCS)
    o3 = make_var("print-o3-srcs", a.version)
    opt = (a.opt or ("-O3" if str(a.c_file.resolve().relative_to(ROOT)) in o3 else DEFAULT_OPT)).split()

    (ROOT / "build/compare").mkdir(parents=True, exist_ok=True)
    tmp = Path(tempfile.mkdtemp(prefix="cmpfn_", dir=ROOT / "build/compare"))
    i_file = tmp / "in.i"
    preprocess(a.c_file, a.version, i_file, a.defines)
    obj = compile_obj(a.toolchain, a.asm, opt, i_file, tmp, cxx=a.c_file.suffix == ".cpp")
    text, relocs = text_bytes_and_relocs(obj, tmp)
    our_syms = nm_sizes(obj)

    ok = True
    for spec in a.funcs:
        f, _, romname = spec.partition(":")
        romname = romname or f
        if romname not in rom_syms:
            print(f"{romname}: not in {elf.name}")
            ok = False
            continue
        if f not in our_syms:
            print(f"{f}: not defined by {a.c_file}")
            ok = False
            continue
        vram, size, _ = rom_syms[romname]
        off, osize, _ = our_syms[f]
        if osize == 0:  # some object converters drop st_size; fall back to next symbol / end of text
            later = sorted(v for v, s, t in our_syms.values() if t in "Tt" and v > off)
            osize = (later[0] if later else len(text)) - off
        frel = {k - off: v for k, v in relocs.items() if off <= k < off + osize}
        r0 = rom_offset(elf, romname)
        ok &= compare(spec, text[off:off + osize], frel, rom[r0:r0 + size], vram, a.show)
    if a.keep:
        print(f"(kept {tmp.relative_to(ROOT)})")
    else:
        shutil.rmtree(tmp)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
