#!/usr/bin/env python3
"""Write the linker script of a shiftable build from splat's: the layout follows the content.

    tools/shift_ld.py VERSION OUTDIR [--pad N] [--scatter SEED] [--build DIR]

Reads build/<ver>/paperboy.<ver>.ld and the built objects; writes OUTDIR/paperboy.<ver>.ld and
OUTDIR/link_lists.s. Against splat's script:

- the linker's junk padding (`pad/` objects) and the cartridge filler (`romfill`) are left out;
  every object section starts on 0x10, as all of them do in the ROM, so with unchanged objects each
  symbol keeps its retail address;
- only the entry stub has a fixed address: main follows it, seg2 follows main's .bss, seg3 seg2's;
- the static-constructor and -destructor lists are built from the objects' `_GLOBAL_.I.*` and
  `_GLOBAL_.D.*` functions in link order, one 0x10-byte slot each, like the SN linker's, and define
  the symbols config/shift_syms.tsv names;
- ASSERTs keep the limits the original layout met.

Test layouts: --pad inserts N bytes at the start of every section class of every segment;
--scatter also puts 0 or 0x10 bytes, by the seed, in front of every object section, so that
neighbours do not keep their distance. Larger gaps would test the heap instead: the game has little
RAM to spare (docs/shiftable.md).

--build DIR: link the objects a current GCC built in DIR (MODERN_GCC=1). Each inline function and
vtable is a section of its own there, taken with its object's, and a file's constructor and
destructor functions are local: their lists are the objects' `.init_array` and `.fini_array`.
"""
from __future__ import annotations

import argparse
import random
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CODE_SEGMENTS = ("main", "seg2", "seg3")
# static constructors that the C names: their object has no _GLOBAL_.I. function
NAMED_CTORS = {"LevelTable_InitFarClips"}
ASSERTS = """
/* IPL3 loads 1 MiB from ROM 0x1000; main is not loaded by anything else. */
ASSERT(main_ROM_END <= 0x101000, "main ends past the 1 MiB that IPL3 loads")
/* The heap is the rest of the 4 MiB after seg3 (mainproc). */
ASSERT(seg3_VRAM_END < 0x80400000, "the code segments fill the 4 MiB of RAM")
ASSERT(romfill_ROM_START <= 0x4000000, "the ROM is larger than 64 MiB")
"""


def places() -> list[tuple[str, str, str]]:
    """(symbol, place, of) rows of config/shift_syms.tsv."""
    lines = (ROOT / "config/shift_syms.tsv").read_text().splitlines()[1:]
    return [tuple(ln.split("\t")) for ln in lines if ln]


def link_lists(objects: list[str]) -> dict[str, list[str]]:
    """The constructor and destructor functions of a segment's objects, in link order."""
    out = {"ctors": [], "dtors": []}
    text = subprocess.run(["mips-linux-gnu-nm", "-A", "-p", *objects], cwd=ROOT, capture_output=True,
                          text=True, check=True).stdout
    for ln in text.splitlines():
        name, kind = ln.split()[-1], ln.split()[-2]
        if kind != "T":
            continue
        if name.startswith("_GLOBAL_.I.") or name in NAMED_CTORS:
            out["ctors"].append(name)
        elif name.startswith("_GLOBAL_.D."):
            out["dtors"].append(name)
    return out


def array_lists(seg: str, kind: str, syms: list[tuple[str, str, str]], objects: list[str],
                outdir: Path) -> list[str]:
    """The script lines of a segment's list(s) for a current GCC's objects: each object's pointer
    in a 0x10-byte slot (SUBALIGN). seg2's place stands for both of its lists."""
    names = {p: n for n, p, o in syms if o == seg}
    out = []
    for k in ("ctors", "dtors") if seg != "main" else (kind,):
        out += ["        . = ALIGN(16);", f"        {names[k]} = .;"]
        for obj in (o for o in objects if f"/{seg}/" in o):
            out.append(f"        {obj}({'.init_array .init_array.*' if k == 'ctors' else '.fini_array .fini_array.*'});")
        if k == "ctors":
            out += [f"        {outdir}/link_lists.o(.rodata.{f});" for f in sorted(NAMED_CTORS) if seg == "seg2"]
        if k == "dtors":
            out += ["        . = ALIGN(16);", f"        {names['dtors_end']} = .;"]
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("version")
    ap.add_argument("outdir", type=Path)
    ap.add_argument("--pad", type=lambda x: int(x, 0), default=0)
    ap.add_argument("--scatter", type=int)
    ap.add_argument("--build")
    a = ap.parse_args()
    if a.pad % 0x10:
        sys.exit("--pad: a multiple of 0x10 (the segments are loaded by 0x10-aligned DMAs)")
    rng = random.Random(a.scatter)
    src = (ROOT / f"build/{a.version}/paperboy.{a.version}.ld").read_text()
    if a.build:
        src = src.replace(f"build/{a.version}/", f"{a.build}/")
    src = src.splitlines()

    syms = places()
    all_objects = [m[1] for ln in src if (m := re.match(r"^\s+(build/\S+\.o)\(\.text\);$", ln))]
    objects: dict[str, list[str]] = {}
    out: list[str] = []
    seg = None      # code segment whose output section (or .bss) this line is in
    skipping = False
    for ln in src:
        if re.match(r"\s*romfill_VRAM = ", ln):  # keeps romfill_ROM_START, the end of the archive
            skipping = True
            continue
        if skipping:
            if "romfill_VRAM_END" in ln:
                skipping = False
            continue
        m = re.match(r"^    \.(\w+?)(_bss)? (0x[0-9A-F]+ |\(NOLOAD\) )?: ", ln)
        if m:
            seg = m[1] if m[1] in CODE_SEGMENTS else None
            if seg:
                ln = ln.replace("SUBALIGN(4)", "SUBALIGN(16)")
                if not m[2]:
                    ln = re.sub(r"0x[0-9A-F]+ ", "", ln, count=1)
        m = re.match(r"^\s+(build/\S+\.o)\((\.\w+)\);$", ln)
        if m and seg:
            obj, sect = m[1], m[2]
            rel = re.sub(r"^build/[\w-]+/(asm/\w+/data/)?", "", obj).removesuffix(".o")
            if rel.startswith("pad/"):
                continue
            if rel.startswith("link/"):
                kind = rel.split("_")[-1].split(".")[0]
                if sect == ".rodata" and a.build:
                    out += array_lists(seg, kind, syms, all_objects, a.outdir)
                elif sect == ".rodata":
                    out.append(f"        {a.outdir}/link_lists.o(.rodata.{seg}_{kind});")
                    if seg != "main":  # seg2's object stands for both lists (its destructor list is empty)
                        out.append(f"        {a.outdir}/link_lists.o(.rodata.{seg}_dtors);")
                continue
            if sect == ".text":
                objects.setdefault(seg, []).append(obj)
            if a.scatter is not None:
                out.append(f"        . = ALIGN(16) + 0x{rng.randrange(2) * 0x10:X};")
            if a.build:
                ln = ln.replace(f"({sect})", f"({sect} {sect}.*)")
            out.append(ln)
            continue
        m = re.match(r"^\s+(\w+)_(RODATA|TEXT|DATA|BSS)_(START|END) = \.;$", ln)
        if m and seg and m[3] == "END":  # whole 0x10 blocks: DMA sizes, the .bss clear loop
            out.append("        . = ALIGN(16);")
        out.append(ln)
        if m and seg and m[3] == "START" and a.pad:
            out.append(f"        . += 0x{a.pad:X};")

    lists = [".section .rodata, \"a\""]
    for f in sorted(NAMED_CTORS) if a.build else ():
        lists += [f".section .rodata.{f}, \"a\"", ".balign 16", f"    .word {f}, 0, 0, 0"]
    for s in () if a.build else CODE_SEGMENTS:
        fns = link_lists(objects[s])
        names = {p: n for n, p, o in syms if o == s}
        if not names:
            if fns["ctors"] or fns["dtors"]:
                sys.exit(f"{s}: nothing runs this segment's static constructors: {fns}")
            continue
        for kind in ("ctors", "dtors"):
            lists += ["", f".section .rodata.{s}_{kind}, \"a\"", ".balign 16",
                      f".globl {names[kind]}", f"{names[kind]}:"]
            lists += [f"    .word {f}, 0, 0, 0" for f in fns[kind]]
        lists += [f".globl {names['dtors_end']}", f"{names['dtors_end']}:"]

    a.outdir.mkdir(parents=True, exist_ok=True)
    for path, text in ((a.outdir / f"paperboy.{a.version}.ld", "\n".join(out) + "\n" + ASSERTS),
                       (a.outdir / "link_lists.s", "\n".join(lists) + "\n")):
        if not path.exists() or path.read_text() != text:
            path.write_text(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
