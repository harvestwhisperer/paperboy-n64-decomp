#!/usr/bin/env python3
"""Library objects built from source: place their sections and symbols from the ROM, check the
configs against them, and name the atlas from them.

    tools/lib_syms.py check [-v VER|all]   each object's .text vs the ROM, its section addresses vs
                                            the config pieces
    tools/lib_syms.py apply [--dry-run]    atlas rows from every object's symbols (all versions)

Objects: every `c` TU under lib/ whose source has no INCLUDE_ASM (built from source), compiled to
build/<ver>/<tu>.o (made on demand). The ROM is the check: the object's .text lies at its config
address, and every relocation resolves to an address in the ROM (the objects match the ROM outside
the relocated fields). A relocation against a section symbol gives that section's address; one
against a defined symbol gives its section's address minus the symbol's offset; one against an
undefined symbol gives the external's address. Relocations in .rodata/.data count once their
section's address is known. A section nothing addresses (unused statics) lies in link order,
at the previous object's section end rounded to 0x10, if it fits before the next one; the
check compares the .rodata/.data bytes with the ROM (relocated words masked).

`check` prints, per object, each section's address from the ROM and its config piece; a piece
that starts elsewhere, or a section with bytes and no piece, is a problem.

`apply` names the placeholder row at each of an object's functions, and writes, for every
symbol an object defines in .rodata/.data/.bss: the atlas row at its
address renamed to the symbol's name (journaled, status lib), or a new row; rows strictly inside
the symbol deleted (the asm then refers to `sym + offset`); size, tu and scope (static/global)
set. Compiler literals (`RDATA_SYM_<n>`, modern-asn64's names for cc1's `$LC` labels) keep their
row, with scope `literal`. A static whose name another object also uses, or a function-local
static (`name.<n>`), gets the object's name as prefix. Rows inside an object's section that no
symbol covers get the object's TU, and a section start without a row gets `D_<us vram>`, so
tools/sect_split.py starts the piece there. A section that ends before a 0x10 boundary is
followed by the linker's padding (junk in .rodata/.data, which differs by version): a row at its
end owned by a data-only TU `pad/<seg>_<us vram>` (tus.csv category `pad`), cut as a binary
piece. An external a relocation names (a symbol of another object or of game code) renames the
placeholder row at its address (status lib for library TUs, named otherwise). Run
tools/sect_split.py, `make all-versions` afterwards.
"""
from __future__ import annotations

import argparse
import collections
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402
import sect_split  # noqa: E402
from ultralib import (R_MIPS_26, R_MIPS_32, R_MIPS_HI16, R_MIPS_LO16, ROMS, parse_elf,  # noqa: E402
                      sext16)

CODE_LINE = re.compile(r"^\s*- \[0x([0-9A-Fa-f]+), (?:c|cpp|asm|hasm|textbin|ultralib), ([^\]]+)\]")
C_LINE = re.compile(r"^\s*- \[0x([0-9A-Fa-f]+), (?:c|ultralib), (lib/[\w/]+)\]")
PIECE = re.compile(r"^\s*- \[0x([0-9A-Fa-f]+), \.?(rodata|data), (lib/[\w/]+)\]")
BSS = re.compile(r"^\s*- \{ start: 0x[0-9A-Fa-f]+, type: \.?bss, vram: 0x([0-9A-Fa-f]+), name: (lib/[\w/]+) \}")
DATA_SECTS = (".rodata", ".data", ".bss")
KIND = {".rodata": "rodata", ".data": "data", ".bss": "bss"}
LITERAL = re.compile(r"^RDATA_SYM_\d+$")


def source_tus() -> list[str]:
    """Library TUs built from source (`c` in a config, a source file without INCLUDE_ASM) or
    linked from an archive (`ultralib`)."""
    out = []
    for ver in atlas.VERSIONS:
        for ln in (ROOT / "config" / ver / f"splat.{ver}.yaml").read_text().splitlines():
            if (m := C_LINE.match(ln)) and m[2] not in out:
                src = ROOT / f"{m[2]}.c"
                if ", ultralib, " in ln or src.exists() and "INCLUDE_ASM(" not in src.read_text():
                    out.append(m[2])
    return out


def config(ver: str, tus: list[str]) -> dict[tuple[str, str], int]:
    """(tu, section) -> vram of its config piece (.text from the `c` line)."""
    layout = sect_split.seg_layout(ver)

    def vram(rom: int) -> int:
        seg = max((s for s in layout if s[1] <= rom), key=lambda s: s[1])
        return rom - seg[1] + seg[2]

    out = {}
    for ln in (ROOT / "config" / ver / f"splat.{ver}.yaml").read_text().splitlines():
        if (m := C_LINE.match(ln)) and m[2] in tus:
            out[(m[2], ".text")] = vram(int(m[1], 16))
        elif (m := PIECE.match(ln)) and m[3] in tus:
            out[(m[3], "." + m[2])] = vram(int(m[1], 16))
        elif (m := BSS.match(ln)) and m[2] in tus:
            out[(m[2], ".bss")] = int(m[1], 16)
    return out


def objects(ver: str, tus: list[str]) -> dict:
    targets = [f"build/{ver}/{tu}.o" for tu in tus]
    r = subprocess.run(["make", "-s", f"VERSION={ver}", *targets], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    return {tu: parse_elf((ROOT / t).read_bytes(), tu) for tu, t in zip(tus, targets)}


def word(blob: bytes, off: int) -> int:
    return int.from_bytes(blob[off:off + 4], "big")


def place(o, text: int, rom: bytes, rom_of) -> tuple[dict[str, set[int]], dict[str, set[int]]]:
    """Section addresses and external addresses of one object, from its relocations in the ROM."""
    bases: dict[str, set[int]] = collections.defaultdict(set)
    bases[".text"].add(text)
    ext: dict[str, set[int]] = collections.defaultdict(set)
    done: set[str] = set()
    while True:
        todo = [s for s in o.rels if s not in done and len(bases.get(s, ())) == 1 and s in o.data]
        if not todo:
            return bases, ext
        for sect in todo:
            done.add(sect)
            base = next(iter(bases[sect]))
            obj, at = o.data[sect], rom_of(base)
            hi = collections.defaultdict(list)
            last = {}

            def note(s, addr):
                addr &= 0xFFFFFFFF
                if s.sect in ("UND", "COM"):  # an external, or a common (placed by the linker)
                    ext[s.name].add(addr)
                elif s.sect in (".text", *DATA_SECTS):
                    bases[s.sect].add((addr - (0 if s.kind == "SECTION" else s.value)) & 0xFFFFFFFF)

            for off, typ, s in o.rels[sect]:
                key = s.name
                if typ == R_MIPS_HI16:
                    hi[key].append(off)
                elif typ == R_MIPS_LO16:
                    lo_o, lo_r = sext16(word(obj, off) & 0xFFFF), sext16(word(rom, at + off) & 0xFFFF)
                    for h in hi[key] or ([None] if key in last else []):
                        if h is not None:
                            last[key] = (word(rom, at + h) & 0xFFFF, word(obj, h) & 0xFFFF)
                        note(s, (last[key][0] << 16) + lo_r - ((last[key][1] << 16) + lo_o))
                    hi[key] = []
                elif typ == R_MIPS_26:
                    pc = base + off
                    tgt = ((pc + 4) & 0xF0000000) | ((word(rom, at + off) & 0x3FFFFFF) << 2)
                    note(s, tgt - ((word(obj, off) & 0x3FFFFFF) << 2))
                elif typ == R_MIPS_32:  # objects from tools/lib_member.py carry SN's common addend
                    note(s, word(rom, at + off) - word(obj, off))


def layout(ver: str, tus: list[str]):
    """{tu: (object, {section: address}, {external: address})}, and problems."""
    rom = (ROOT / ROMS[ver]).read_bytes()
    segs = sect_split.seg_layout(ver)

    def rom_of(vram: int) -> int:
        seg = max((s for s in segs if s[2] <= vram), key=lambda s: s[2])
        return vram - seg[2] + seg[1]

    cfg = config(ver, tus)
    objs = objects(ver, tus)
    out, problems = {}, []
    placed = {tu: place(objs[tu], cfg[(tu, ".text")], rom, rom_of) for tu in tus if (tu, ".text") in cfg}
    # a section its own code never addresses: placed by the other objects' references to its globals
    seen = collections.defaultdict(set)
    for _, ext in placed.values():
        for n, v in ext.items():
            seen[n] |= v
    for tu, (bases, _) in placed.items():
        for s in objs[tu].syms:
            if s.glob and s.sect in DATA_SECTS and s.kind != "SECTION" and s.name in seen:
                bases[s.sect] |= {(a - s.value) & 0xFFFFFFFF for a in seen[s.name]}
    for tu, (bases, ext) in placed.items():
        o = objs[tu]
        sect = {}
        for s, v in bases.items():
            if len(v) > 1:
                problems.append(f"{ver} {tu} {s}: the ROM gives {len(v)} addresses: "
                                + " ".join(f"{a:08X}" for a in sorted(v)))
            sect[s] = min(v)
        exts = {}
        for n, v in ext.items():
            if len(v) > 1:
                problems.append(f"{ver} {tu}: external {n} at " + " ".join(f"{a:08X}" for a in sorted(v)))
            exts[n] = min(v)
        out[tu] = (o, sect, exts)
    # a section nothing addresses (unused statics): in link order, at the previous object's end
    # rounded to 0x10, if it fits before the next placed section of that class
    order = sorted(out, key=lambda t: out[t][1][".text"])
    for s in DATA_SECTS:
        for i, tu in enumerate(order):
            o, sect, _ = out[tu]
            if s in sect or not o.size(s):
                continue
            prev = next((t for t in reversed(order[:i]) if s in out[t][1]), None)
            nxt = next((t for t in order[i + 1:] if s in out[t][1]), None)
            if prev is None:
                continue
            start = (out[prev][1][s] + out[prev][0].size(s) + 15) & ~15
            if nxt is None or start + o.size(s) <= out[nxt][1][s]:
                sect[s] = start
    return out, cfg, problems


def text_diffs(o, rom: bytes, at: int) -> list[int]:
    """Offsets of the .text words that differ from the ROM at `at`, relocated fields masked."""
    mask = {}
    for off, typ, _ in o.rels.get(".text", ()):
        mask[off] = {R_MIPS_26: 0xFC000000, R_MIPS_HI16: 0xFFFF0000, R_MIPS_LO16: 0xFFFF0000,
                     R_MIPS_32: 0}.get(typ, 0xFFFFFFFF)
    t = o.data.get(".text", b"")
    return [off for off in range(0, len(t), 4)
            if (word(t, off) ^ word(rom, at + off)) & mask.get(off, 0xFFFFFFFF)]


def cmd_check(vers: list[str]) -> int:
    tus = source_tus()
    bad = 0
    for ver in vers:
        lay, cfg, problems = layout(ver, tus)
        for p in problems:
            print(p)
        bad += len(problems)
        rom = (ROOT / ROMS[ver]).read_bytes()
        segs = sect_split.seg_layout(ver)
        code = [(int(m[1], 16), m[2]) for ln in (ROOT / "config" / ver / f"splat.{ver}.yaml").read_text().splitlines()
                if (m := CODE_LINE.match(ln))]
        for tu, (o, sect, _) in lay.items():
            seg = max((s for s in segs if s[2] <= sect[".text"]), key=lambda s: s[2])
            at = sect[".text"] - seg[2] + seg[1]
            nxt = next((r for i, (r, t) in enumerate(code) if i and code[i - 1][1] == tu), None)
            if nxt is not None and nxt != at + o.size(".text"):
                bad += 1
                print(f"{ver} {tu:34} .text   size 0x{o.size('.text'):<5X} ends at 0x{at + o.size('.text'):X}, the "
                      f"next piece starts at 0x{nxt:X} (junk after the object: a textbin pad) PROBLEM")
            diffs = text_diffs(o, rom, at)
            for s in (".rodata", ".data"):
                if s in sect and s in o.data:
                    at = sect[s] - max((x for x in segs if x[2] <= sect[s]), key=lambda x: x[2])[2] \
                        + max((x for x in segs if x[2] <= sect[s]), key=lambda x: x[2])[1]
                    rel = {off for off, typ, _ in o.rels.get(s, ()) if typ == R_MIPS_32}
                    d = [off for off in range(0, len(o.data[s]) & ~3, 4)
                         if off not in rel and word(o.data[s], off) != word(rom, at + off)]
                    if d:
                        bad += 1
                        print(f"{ver} {tu:34} {s:7} {len(d)} word(s) differ from the ROM (first +0x{d[0]:X}) PROBLEM")
            if diffs:
                bad += 1
                funcs = sorted((s.value, s.name) for s in o.syms if s.sect == ".text" and s.kind == "FUNC")
                where = sorted({next((n for v, n in reversed(funcs) if v <= d), "?") for d in diffs})
                print(f"{ver} {tu:34} .text   size 0x{o.size('.text'):<5X} {len(diffs)} word(s) differ: "
                      + " ".join(where) + " PROBLEM")
            for s in DATA_SECTS:
                size = o.size(s)
                got, want = sect.get(s), cfg.get((tu, s))
                if size == 0 and want is None:
                    continue
                ok = got is not None and want == got
                if not ok:
                    bad += 1
                print(f"{ver} {tu:34} {s:7} size 0x{size:<5X} rom {got and f'{got:08X}' or '-':8} "
                      f"config {want and f'{want:08X}' or '-':8} {'ok' if ok else 'PROBLEM'}")
    print(f"lib_syms check: {bad} problem(s)")
    return 1 if bad else 0


def commons_of(lays, ref: str, row_at) -> dict[str, tuple[str, dict[str, int], int]]:
    """common -> (owner TU, {version: address}, size). The SN linker allocated each common after
    the .bss statics of the first object (link order) that declares it; one that no linked object
    declares (an unlinked archive member's, such as kdebugserver's __osThreadSave) goes with the
    first object that refers to it, if it lies in a library's .bss outside every object."""
    order = sorted(lays[ref], key=lambda t: lays[ref][t][1][".text"])
    defined = {s.name for t in order for s in lays[ref][t][0].syms if s.sect not in ("UND", "COM")}
    statics = [(sect[".bss"], sect[".bss"] + o.size(".bss")) for o, sect, _ in lays[ref].values()
               if ".bss" in sect and o.size(".bss")]
    owner: dict[str, str] = {}
    size: dict[str, int] = {}
    for t in order:
        for s in lays[ref][t][0].syms:
            if s.sect == "COM":
                owner.setdefault(s.name, t)
                size[s.name] = max(size.get(s.name, 0), s.size)
    for t in order:
        o, _, exts = lays[ref][t]
        for s in o.syms:
            if s.sect == "UND" and s.name not in owner and s.name not in defined and s.name in exts:
                a = exts[s.name]
                r = row_at("bss", ref, a)
                if r is not None and r["tu"].startswith("lib/") and not any(lo <= a < hi for lo, hi in statics):
                    owner[s.name] = t
    out = {}
    for n, t in owner.items():
        addr = {v: next(e[n] for _, _, e in lays[v].values() if n in e)
                for v in atlas.VERSIONS if any(n in e for _, _, e in lays[v].values())}
        out[n] = (t, addr, size.get(n, 0))
    return out


def cmd_apply(dry: bool) -> int:
    tus = source_tus()
    lays = {}
    for ver in atlas.VERSIONS:
        lays[ver], _, problems = layout(ver, tus)
        if problems:
            print("\n".join(problems))
            return 1
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    ref = atlas.VERSIONS[0]

    # names: statics shared by several objects, and function-local statics, get the object prefix
    defined = collections.Counter()
    for tu, (o, _, _) in lays[ref].items():
        for s in o.syms:
            if s.sect in DATA_SECTS and s.kind != "SECTION" and not LITERAL.match(s.name):
                defined[s.name.split(".")[0]] += 1

    def name_of(tu: str, s) -> str:
        base = s.name.split(".")[0]
        if not s.glob and ("." in s.name or defined[base] > 1):
            return f"{Path(tu).name}_{base}"
        return s.name

    renames, adds, drops, notes = [], [], set(), []
    pads: set[str] = set()
    fixed = set(re.findall(r"^\s*(\w+)\s*=", (ROOT / "config/n64_fixed_syms.ld").read_text(), re.M))
    by_name = {r["name"]: r for r in rows}
    claimed: set[int] = set()  # id() of rows given a symbol

    def row_at(kind: str, ver: str, addr: int):
        return next((r for r in rows if r["kind"] == kind and r[ver] and int(r[ver], 16) == addr
                     and id(r) not in drops_ids), None)

    drops_ids: set[int] = set()
    commons = commons_of(lays, ref, row_at)
    common_addrs = {a[ref] for _, a, _ in commons.values() if ref in a}
    for tu, (o, sect, exts) in lays[ref].items():
        covered = []  # (kind, start, end) in ref
        for s in o.syms:
            if s.sect not in DATA_SECTS or s.kind == "SECTION" or s.sect not in sect:
                continue
            if s.name.endswith(".NON_MATCHING"):  # the marker an INCLUDE_RODATA stub's label carries
                continue
            kind = KIND[s.sect]
            addr = {v: lays[v][tu][1][s.sect] + s.value for v in atlas.VERSIONS if tu in lays[v]}
            lit = bool(LITERAL.match(s.name))
            name = f"D_{addr[ref]:08X}" if lit else name_of(tu, s)
            size = s.size
            r = row_at(kind, ref, addr[ref])
            if r is None:
                r = {k: "" for k in atlas.SYM_FIELDS}
                r.update(name=name, kind=kind, status="auto" if lit else "lib")
                adds.append(r)
                rows.append(r)
            elif r["name"] != name and not lit and (r["name"], name) not in renames:
                if r["status"] in ("named", "tentative") or name in by_name:
                    notes.append(f"{tu}: {r['name']} at {addr[ref]:08X} is {name} in the object; not renamed")
                else:
                    renames.append((r["name"], name))
            for v, a in addr.items():
                if r[v] and int(r[v], 16) != a:
                    notes.append(f"{tu}: {r['name']} {v} {r[v]} but the object puts it at {a:08X}")
                r[v] = f"{a:08X}"
            r["tu"] = tu
            r["scope"] = "literal" if lit else ("global" if s.glob else "static")
            if size and not lit:
                r["size"] = f"0x{size:X}"
            claimed.add(id(r))
            if size:
                covered.append((kind, addr[ref], addr[ref] + size))
                for x in rows:
                    if x is not r and x["kind"] == kind and x[ref] and addr[ref] < int(x[ref], 16) < addr[ref] + size:
                        if x["status"] in ("named", "tentative"):
                            notes.append(f"{tu}: {x['name']} lies inside {name}; kept")
                        else:
                            drops_ids.add(id(x))
        # functions: the placeholder row at each function symbol takes its name
        for s in o.syms:
            if s.sect == ".text" and s.kind == "FUNC" and s.name not in by_name:
                r = row_at("func", ref, sect[".text"] + s.value)
                if r is not None and r["status"] == "auto" and (r["name"], s.name) not in renames:
                    renames.append((r["name"], s.name))
        # the object's sections: rows inside get its TU; a start without a row gets one
        for s in DATA_SECTS:
            if s not in sect or not o.size(s):
                continue
            kind, lo, hi = KIND[s], sect[s], sect[s] + o.size(s)
            for x in rows:
                if x["kind"] == kind and x[ref] and lo <= int(x[ref], 16) < hi and id(x) not in drops_ids:
                    x["tu"] = tu
            if row_at(kind, ref, lo) is None:
                r = {k: "" for k in atlas.SYM_FIELDS}
                r.update(name=f"D_{lo:08X}", kind=kind, tu=tu, status="auto",
                         notes="object start (tools/lib_syms.py)",
                         **{v: f"{lays[v][tu][1][s]:08X}" for v in atlas.VERSIONS if tu in lays[v]})
                adds.append(r)
                rows.append(r)
        # the linker pads each section to 0x10 after the object: a pad piece of its own
        for s in DATA_SECTS:
            if s not in sect or not o.size(s):
                continue
            ends = {v: lays[v][tu][1][s] + o.size(s) for v in atlas.VERSIONS if tu in lays[v]}
            if not ends[ref] % 16 or s == ".bss" and ends[ref] in common_addrs:
                continue
            kind = KIND[s]
            seg = sect_split.seg_of(sect_split.seg_layout(ref), ends[ref])
            pad = f"pad/{seg}_{ends[ref]:08X}"
            pads.add(pad)
            if row_at(kind, ref, ends[ref]) is None:
                r = {k: "" for k in atlas.SYM_FIELDS}
                r.update(name=f"D_{ends[ref]:08X}", kind=kind, tu=pad, status="auto",
                         notes=f"linker padding after {Path(tu).name}'s {s}",
                         **{v: f"{a:08X}" for v, a in ends.items()})
                adds.append(r)
                rows.append(r)
            else:
                row_at(kind, ref, ends[ref])["tu"] = pad
        # externals: name the placeholder at their address
        for n, a in exts.items():
            if n in fixed or n in {x for _, x in renames}:
                continue
            if n in by_name:
                if by_name[n][ref] and int(by_name[n][ref], 16) != a:
                    notes.append(f"{tu}: external {n} at {a:08X}, atlas {by_name[n][ref]}")
                continue
            hit = [x for x in rows if x[ref] and int(x[ref], 16) == a and x["kind"] not in ("const", "segsym", "end")]
            if len(hit) == 1 and hit[0]["status"] == "auto" and (hit[0]["name"], n) not in renames:
                renames.append((hit[0]["name"], n))
            elif not hit:
                notes.append(f"{tu}: external {n} at {a:08X} has no atlas row")

    # commons: a .bss piece per owner, in asm, whose labels define them at their ROM addresses
    blocks: dict[str, str] = {}
    for n, (owner, addr, size) in commons.items():
        if ref not in addr:
            notes.append(f"common {n} ({Path(owner).name}): nothing linked refers to it; no space")
            continue
        block = f"{owner.split('/src/')[0]}/commons/{Path(owner).name}"
        blocks[block] = owner
        r = row_at("bss", ref, addr[ref])
        if r is None:
            r = {k: "" for k in atlas.SYM_FIELDS}
            r.update(name=n, kind="bss", status="lib")
            adds.append(r)
            rows.append(r)
        elif r["name"] != n and r["status"] == "auto" and (r["name"], n) not in renames:
            renames.append((r["name"], n))
        for v, a in addr.items():
            if r[v] and int(r[v], 16) != a:
                notes.append(f"common {n}: {r['name']} {v} {r[v]} but the relocations put it at {a:08X}")
            r[v] = f"{a:08X}"
        r.update(tu=block, scope="global")
        if size:
            r["size"] = f"0x{size:X}"
            for x in rows:
                if x is not r and x["kind"] == "bss" and x[ref] and addr[ref] < int(x[ref], 16) < addr[ref] + size \
                        and x["status"] not in ("named", "tentative"):
                    drops_ids.add(id(x))
    drops = [x for x in rows if id(x) in drops_ids]
    for n in notes:
        print(n)
    print(f"lib_syms apply: {len(renames)} rename(s), {len(adds)} new row(s), {len(drops)} row(s) inside a symbol")
    if dry:
        for o, n in renames:
            print(f"  rename {o} -> {n}")
        for r in adds:
            print(f"  add {r['name']} {r['kind']} {r[ref]}")
        for r in drops:
            print(f"  drop {r['name']}")
        return 0
    rows = [x for x in rows if id(x) not in drops_ids]
    atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, sorted(rows, key=atlas.sort_key))
    tus_rows = atlas.read_csv(atlas.TUS, atlas.TU_FIELDS)
    have = {r["tu"] for r in tus_rows}
    for block in sorted(set(blocks) - have):  # data-only TUs: no .text range
        r = {k: "" for k in atlas.TU_FIELDS}
        r.update(tu=block, category=block.split("/commons/")[0], status="lib",
                 notes=f"commons the linker allocated after {Path(blocks[block]).name}'s .bss")
        tus_rows.append(r)
    for pad in sorted(pads - have):  # data-only TUs: no .text range
        r = {k: "" for k in atlas.TU_FIELDS}
        r.update(tu=pad, category="pad", status="split", notes="linker padding after a library object's data")
        tus_rows.append(r)
    if (pads | set(blocks)) - have:
        atlas.write_csv(atlas.TUS, atlas.TU_FIELDS, tus_rows)
        print(f"tus.csv: {len((pads | set(blocks)) - have)} pad/commons TU(s) added")
    if renames:
        lib_tus = {r["name"]: r["tu"] for r in rows}
        items = [(o, n, "lib" if lib_tus.get(o, "").startswith("lib/") else "named",
                  "library object symbol (tools/lib_syms.py)") for o, n in renames]
        return atlas.cmd_rename(items)
    atlas.cmd_gen()
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("check")
    c.add_argument("-v", default="all")
    a = sub.add_parser("apply")
    a.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()
    if args.cmd == "check":
        return cmd_check(atlas.VERSIONS if args.v == "all" else [args.v])
    return cmd_apply(args.dry_run)


if __name__ == "__main__":
    sys.exit(main())
