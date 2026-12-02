#!/usr/bin/env python3
"""libultra objects from ultralib's libgultra_rom 2.0J archive: where they are, and their names.

    tools/ultralib.py scan [-v VER]        find every archive member's .text in the ROM (relocations
                                            masked): object boundaries and the config lines
    tools/ultralib.py names [--dry-run]     atlas rows (status lib) for every function of the libultra
                                            objects the configs place in .text

The archive is ultralib/build/J/libgultra_rom/libgultra_rom.a (tools/setup/setup_ultralib.sh). The
configs list the objects as `ultralib` segments in link order (data-only members as zero-length
ones). The build links the members (tools/lib_member.py); tools/lib_syms.py places their
sections, data symbols and commons from the ROM and names the atlas. The ELF parser and the
relocation types here are shared with those tools.
"""
from __future__ import annotations

import argparse
import collections
import re
import struct
import sys
from dataclasses import dataclass
from functools import cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402

ARCHIVE = ROOT / "ultralib/build/J/libgultra_rom/libgultra_rom.a"
VRAM_OFF = 0x7FFFF400  # main segment: vram = rom + VRAM_OFF (all versions)
ROMS = {"us": "baserom.z64", "pal": "baserom.pal.z64"}
CLASSES = (".rodata", ".data", ".bss")
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16 = 2, 4, 5, 6
SHN_COMMON, SHN_MIPS_SCOMMON, SHN_ABS = 0xFFF2, 0xFF03, 0xFFF1


# ------------------------------------------------------------------------------ objects
@dataclass
class Sym:
    name: str
    sect: str  # section name, "COM" or "ABS"
    value: int  # offset in sect (COM: alignment)
    size: int
    glob: bool  # global or weak
    kind: str  # FUNC, OBJECT, NOTYPE, SECTION
    weak: bool = False


@dataclass
class Obj:
    member: str
    sects: dict[str, tuple[int, int]]  # name -> (size, alignment): .text, .rodata, .data, .bss
    data: dict[str, bytes]
    syms: list[Sym]
    rels: dict[str, list[tuple[int, int, Sym]]]  # section -> (offset, type, symbol)

    def size(self, sect: str) -> int:
        return self.sects.get(sect, (0, 1))[0]

    def align(self, sect: str) -> int:
        return max(self.sects.get(sect, (0, 1))[1], 1)

    def commons(self) -> list[Sym]:
        return [s for s in self.syms if s.sect == "COM"]


def parse_elf(blob: bytes, member: str) -> Obj:
    shoff, = struct.unpack_from(">I", blob, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", blob, 0x2E)
    sh = [struct.unpack_from(">IIIIIIIIII", blob, shoff + i * shentsize) for i in range(shnum)]
    names = sh[shstrndx]

    def cstr(off):
        return blob[off:blob.index(b"\0", off)].decode()

    sname = [cstr(names[4] + s[0]) for s in sh]
    sects, data = {}, {}
    for i, s in enumerate(sh):
        if sname[i] in (".text", *CLASSES):  # by name: old GCC emits .rodata without SHF_ALLOC
            sects[sname[i]] = (s[5], s[8])
            if s[1] != 8:  # not NOBITS
                data[sname[i]] = blob[s[4]:s[4] + s[5]]
    symtab = next(i for i, s in enumerate(sh) if s[1] == 2)
    strtab = sh[sh[symtab][6]][4]
    syms = []
    for k in range(sh[symtab][5] // 16):
        nm, val, size, info, _, shndx = struct.unpack_from(">IIIBBH", blob, sh[symtab][4] + 16 * k)
        typ = ("NOTYPE", "OBJECT", "FUNC", "SECTION", "FILE").__getitem__(info & 0xF) if info & 0xF < 5 else "OTHER"
        if shndx in (SHN_COMMON, SHN_MIPS_SCOMMON):
            sect = "COM"
        elif shndx == SHN_ABS:
            sect = "ABS"
        elif shndx == 0:
            sect = "UND"
        else:
            sect = sname[shndx] if shndx < len(sname) else "?"
        name = cstr(strtab + nm) if typ != "SECTION" else sect
        syms.append(Sym(name, sect, val, size, info >> 4 != 0, typ, info >> 4 == 2))
    rels = {}
    for i, s in enumerate(sh):
        if s[1] == 9:  # SHT_REL
            target = sname[s[7]]
            rels[target] = [(o, r & 0xFF, syms[r >> 8]) for o, r in
                            (struct.unpack_from(">II", blob, s[4] + 8 * k) for k in range(s[5] // 8))]
    return Obj(member, sects, data, syms, rels)


@cache
def members() -> dict[str, bytes]:
    """Archive member name -> its bytes."""
    blob = ARCHIVE.read_bytes()
    pos, longnames, out = 8, b"", {}
    while pos < len(blob):
        name, size = blob[pos:pos + 16].decode().strip(), int(blob[pos + 48:pos + 58])
        body = blob[pos + 60:pos + 60 + size]
        if name == "//":
            longnames = body
        elif name not in ("/", "/SYM64/"):
            if name.startswith("/"):
                off = int(name[1:])
                name = longnames[off:longnames.index(b"/\n", off)].decode()
            out.setdefault(name.rstrip("/"), body)
        pos += 60 + size + (size & 1)
    return out


@cache
def archive() -> dict[str, Obj]:
    if not ARCHIVE.exists():
        sys.exit(f"{ARCHIVE.relative_to(ROOT)} missing: run tools/setup/setup_ultralib.sh")
    if ARCHIVE.read_bytes()[:8] != b"!<arch>\n":
        sys.exit(f"{ARCHIVE.relative_to(ROOT)}: not an archive")
    return {name: parse_elf(body, name) for name, body in members().items()}


def member(tu: str) -> str:
    return tu.rsplit("/", 1)[1] + ".o"


# ------------------------------------------------------------------------------ layout
# ------------------------------------------------------------------------------ ROM truth
def sext16(x: int) -> int:
    return x - 0x10000 if x & 0x8000 else x


# ------------------------------------------------------------------------------ atlas
# ------------------------------------------------------------------------------ build
# ------------------------------------------------------------------------------ scan
TEXT_END = {"us": 0x64F60, "pal": 0x65010}  # main .text end (docs/rom_layout.md)
MAIN_TEXT = 0x6BD0


def member_tu(name: str) -> str:
    """Archive member -> TU id (its source path in ultralib's src/, without extension)."""
    hits = [p for p in (ROOT / "ultralib/src").rglob(name[:-2] + ".[cs]")]
    if len(hits) > 1:  # 2.0I builds gu/*.c, not the later mgu/*.s versions
        hits = [p for p in hits if p.parent.name != "mgu"]
    if len(hits) != 1:
        return f"lib/libultra/src/?/{name[:-2]}"
    return "lib/libultra/" + str(hits[0].relative_to(ROOT / "ultralib").with_suffix(""))


def text_matches(o: Obj, rom: bytes, lo: int, hi: int) -> list[int]:
    """ROM offsets in [lo, hi) where the member's .text equals the ROM outside relocated fields."""
    text = o.data.get(".text", b"")
    if len(text) < 8:
        return []
    mask = {R_MIPS_HI16: 0xFFFF0000, R_MIPS_LO16: 0xFFFF0000, R_MIPS_26: 0xFC000000, R_MIPS_32: 0}
    relo = {off: mask.get(typ, 0xFFFFFFFF) for off, typ, _ in o.rels.get(".text", [])}
    words = [(k, struct.unpack_from(">I", text, k)[0], relo.get(k, 0xFFFFFFFF)) for k in range(0, len(text), 4)]
    anchor = next(((k, w) for k, w, m in words if m == 0xFFFFFFFF and w != 0), None)
    if anchor is None:
        return []
    ak, aw = anchor
    key = struct.pack(">I", aw)
    out, pos = [], rom.find(key, lo + ak, hi)
    while pos != -1:
        start = pos - ak
        if start % 4 == 0 and start + len(text) <= hi and all(
                (w ^ struct.unpack_from(">I", rom, start + k)[0]) & m == 0 for k, w, m in words):
            out.append(start)
        pos = rom.find(key, pos + 4, hi)
    return out


def scan(ver: str) -> int:
    """Place every archive member whose .text occurs in main .text; print placements and gaps."""
    rom = (ROOT / ROMS[ver]).read_bytes()
    objs = archive()
    found = collections.defaultdict(list)  # rom -> [(member, size)]
    for name, o in objs.items():
        for at in text_matches(o, rom, MAIN_TEXT, TEXT_END[ver]):
            found[at].append((name, o.size(".text")))
    # a match inside an object placed without ambiguity is a false positive (tiny stubs such as
    # `jr $ra; nop` match the tail of many functions)
    sure = [(at, at + c[0][1]) for at, c in found.items() if len(c) == 1]
    for at in list(found):
        if any(s < at < e for s, e in sure):
            del found[at]
    # resolve identical-code candidates by what the sure objects call: a jal/%hi-%lo in a sure
    # object that names a global gives that global's address (ROM target minus its in-object offset)
    named = collections.defaultdict(set)  # address -> names the ROM gives it
    for at, c in found.items():
        if len(c) != 1:
            continue
        o = objs[c[0][0]]
        text = o.data[".text"]
        for off, typ, sym in o.rels.get(".text", []):
            if typ == R_MIPS_26 and sym.glob and sym.sect == "UND":
                w_rom = struct.unpack_from(">I", rom, at + off)[0]
                w_obj = struct.unpack_from(">I", text, off)[0]
                tgt = (((at + off + VRAM_OFF + 4) & 0xF0000000) | ((w_rom & 0x3FFFFFF) << 2)) \
                    - ((w_obj & 0x3FFFFFF) << 2)
                named[tgt].add(sym.name)
    for at, c in found.items():
        if len(c) < 2:
            continue
        here = named.get(at + VRAM_OFF, set())
        keep = [(n, sz) for n, sz in c
                if any(s.name in here for s in objs[n].syms if s.glob and s.sect == ".text" and s.value == 0)]
        if keep:
            found[at] = keep
    starts = sorted(found)
    first = starts[0] if starts else None
    print(f"# {ver}: {sum(len(v) for v in found.values())} placements at {len(starts)} offsets; "
          f"first {first and f'{first:X}'}")
    prev_end = None
    for at in starts:
        cands = found[at]
        if prev_end is not None and at > prev_end:
            gap = rom[prev_end:at]
            kind = "zero" if not gap.strip(b"\0") else "bytes"
            print(f"  gap {prev_end:X}-{at:X} ({at - prev_end:#x}, {kind})")
        names = ", ".join(f"{n}" for n, _ in cands)
        size = max(sz for _, sz in cands)
        amb = "  AMBIGUOUS" if len(cands) > 1 else ""
        print(f"- [0x{at:X}, ultralib, {member_tu(cands[0][0])}]  # {at + VRAM_OFF:08X} size {size:#x}{amb} {names if amb else ''}")
        prev_end = max(prev_end or 0, at + size)
    return 0


# ------------------------------------------------------------------------------ names
ASM_SEG = re.compile(r"^\s*- \[0x([0-9A-Fa-f]+), asm, (lib/libultra/[\w/]+)\]")


def text_objects(ver: str) -> list[tuple[str, int]]:
    """libultra TUs with their .text ROM start, from the config's `asm` subsegments."""
    return [(m[2], int(m[1], 16)) for ln in (ROOT / f"config/{ver}/splat.{ver}.yaml").read_text().splitlines()
            if (m := ASM_SEG.match(ln))]


def names(dry_run: bool) -> int:
    """Atlas rows for every function of every libultra object placed in .text (status lib): the
    object's symbol table gives each function's offset. A static whose name another object also
    uses gets the object prefix."""
    objs = archive()
    per_ver = {v: dict(text_objects(v)) for v in atlas.VERSIONS}
    order = [tu for tu, _ in text_objects("us")]
    # hand-written members (LEAF in ultralib's .s) export their entry points as global OBJECTs
    funcs = [(tu, s) for tu in order for s in objs[member(tu)].syms
             if s.sect == ".text" and (s.kind == "FUNC" or (s.kind in ("OBJECT", "NOTYPE") and s.glob))]
    # aliases (#pragma weak sinf = __sinf): keep the name the public headers declare, else the
    # strong global; the others go in the notes
    declared = set(re.findall(r"\b\w+\b", " ".join(p.read_text(errors="replace")
                                                    for p in (ROOT / "ultralib/include").rglob("*.h"))))
    groups = collections.defaultdict(list)
    for tu, s in funcs:
        groups[(tu, s.value)].append(s)
    alias_of = {}
    for (tu, _), syms in groups.items():
        if len(syms) > 1:
            best = min(syms, key=lambda s: (s.name not in declared, s.weak, s.name))
            alias_of[(tu, best.name)] = [s.name for s in syms if s is not best]
            funcs = [(t, s) for t, s in funcs if not (t == tu and s in syms and s is not best)]
    count = collections.Counter(s.name for _, s in funcs)
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    by_name = {r["name"]: r for r in rows}
    by_us = {int(r["us"], 16): r for r in rows if r["us"] and not r["seg"]}
    added = updated = 0
    for tu, s in funcs:
        name = s.name if s.glob or count[s.name] == 1 else f"{tu.rsplit('/', 1)[1]}_{s.name}"
        addr = {v: per_ver[v][tu] + VRAM_OFF + s.value if tu in per_ver[v] else None for v in atlas.VERSIONS}
        r = by_name.get(name) or by_us.get(addr["us"])
        if r is None:
            r = {k: "" for k in atlas.SYM_FIELDS}
            rows.append(r)
            added += 1
        elif r["name"] != name and r["status"] != "auto":
            print(f"{name}: atlas row at {addr['us']:08X} is {r['name']} ({r['status']}); left as is")
            continue
        else:
            updated += 1
        r.update(name=name, kind="func", tu=tu, status="lib", scope="global" if s.glob else "static",
                 size=f"0x{s.size:X}" if s.size else "",
                 notes=r["notes"] or f"libultra 2.0I {member(tu)}" +
                 (f"; aliases {', '.join(alias_of[(tu, s.name)])}" if (tu, s.name) in alias_of else ""))
        for v, a in addr.items():
            r[v] = f"{a:08X}" if a is not None else ""
        by_name[name] = r
    if dry_run:
        print(f"{added} new, {updated} updated (dry run)")
        return 0
    atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, sorted(rows, key=atlas.sort_key))
    print(f"atlas: {added} libultra function rows added, {updated} updated")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sc = sub.add_parser("scan")
    sc.add_argument("-v", "--version", default="us")
    nm = sub.add_parser("names")
    nm.add_argument("--dry-run", action="store_true")
    a = ap.parse_args()
    if a.cmd == "names":
        return names(a.dry_run)
    return scan(a.version)


if __name__ == "__main__":
    sys.exit(main())
