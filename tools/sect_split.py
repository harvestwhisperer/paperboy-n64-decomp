#!/usr/bin/env python3
"""Cut each code segment's merged .rodata, .data and .bss into per-TU subsegments, in every config.

    tools/sect_split.py [--check]

A label's TU is its atlas `tu` (set by tools/tu_owner.py); labels without one (unreferenced, or
present only in some versions) take the TU of the label before them. In each version and segment,
labels in address order must form one contiguous run per TU. A run starts at its first label, moved
down to the 16-byte boundary when that label is not aligned (objects start 16-aligned; the bytes
before the first referenced label are the object's unreferenced data or padding).

Subsegment types: `.rodata`/`.data`/`.bss` for a TU that is C or hand-written (`c`, `cpp`, `hasm`:
its object carries every section; a `.data`/`.bss` line already in the config is kept for a C TU,
and a C/C++ TU with no `INCLUDE_ASM`/`INCLUDE_RODATA` left (a library built from source, a game TU
whose C defines its data) or an `ultralib` TU (an archive member) gets `.rodata`/`.data`/`.bss` lines,
`rodata` is always `.rodata` there because splat migrates it into the functions' asm);
`databin` for a `textbin` TU (RSP microcode); otherwise `rodata`, `data` and `bss` (generated
asm). Every existing rodata/data/bss line of a code segment is replaced, so the tool can be re-run
after owners change.

A `pad/<seg>_<vram>` TU (tools/lib_syms.py: the linker's padding after a library object built
from source, whose section ends before the next 0x10 boundary) starts exactly at its label and is
a `rodatabin`/`databin` piece (junk bytes, which differ by version) or a `bss` piece.

.bss before the first owned label of a segment, if any, forms a leading piece named
`src/<seg>_bss`.

A run start moved down to a boundary has no label of its own; splat would name it per version. The
tool adds an atlas row for it (`D_<us vram>`, addresses of every version, the run's TU) and
regenerates symbol_addrs.txt.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/atlas"))
sys.path.insert(0, str(ROOT / "tools"))
import atlas  # noqa: E402

SEGLINE = re.compile(r"^\s*- name: (\w+)")
SEGHEAD = re.compile(r"- name: (\w+)\n\s+type: code\n\s+start: (0x[0-9A-Fa-f]+)\n\s+vram: (0x[0-9A-Fa-f]+)")
LINE = re.compile(r"^(\s*)- \[0x([0-9A-Fa-f]+), (\.?rodata|\.?data|rodatabin|databin), ([^\]]+)\]\s*$")
BSS_LINE = re.compile(r"^(\s*)- \{ start: 0x([0-9A-Fa-f]+), type: (\.?bss), vram: 0x([0-9A-Fa-f]+), name: ([^ }]+) \}\s*$")
CODE = re.compile(r"^\s*- \[0x[0-9A-Fa-f]+, (c|cpp|hasm|asm|textbin|ultralib), ([^\]]+)\]")


def seg_layout(ver: str) -> list[tuple[str, int, int]]:
    """(segment, rom start, vram start) of the code segments, in vram order."""
    text = (ROOT / "config" / ver / f"splat.{ver}.yaml").read_text()
    return sorted(((m[1], int(m[2], 16), int(m[3], 16)) for m in SEGHEAD.finditer(text)), key=lambda s: s[2])


def seg_of(layout, vram: int) -> str:
    return max((s for s in layout if s[2] <= vram), key=lambda s: s[2])[0]


def runs(rows: list[dict], kind: str, ver: str, seg: str, layout) -> list[tuple[int, str, bool]]:
    labs = sorted((int(r[ver], 16), r["tu"]) for r in rows
                  if r["kind"] == kind and r[ver] and seg_of(layout, int(r[ver], 16)) == seg)
    out: list[tuple[int, str, bool]] = []
    seen: set[str] = set()
    cur = None
    if not labs:
        return out
    if not labs[0][1]:
        if kind != "bss":
            sys.exit(f"{ver} {seg} {kind}: first label 0x{labs[0][0]:08X} has no TU")
        cur = f"src/{seg}_bss"
        out.append((labs[0][0], cur, False))
        seen.add(cur)
    prev = None  # the last label the atlas gives to the current TU
    for a, owner in labs:
        tu = owner or cur
        if tu != cur:
            if tu in seen:
                sys.exit(f"{ver} {seg} {kind}: {tu} not contiguous (again at 0x{a:08X})")
            seen.add(tu)
            # a pad starts where the object before it ends; commons follow the statics they come after
            start = a if tu.startswith("pad/") or "/commons/" in tu else a & ~15
            # an object only 8-aligned (a vtable first) starts at its label when a label the
            # atlas gives to the previous object lies in the bytes below it
            if prev is not None and start <= prev < a:
                start = a
            if out and start <= out[-1][0]:
                sys.exit(f"{ver} {seg} {kind}: {tu} at 0x{a:08X} cannot start 16-aligned after {out[-1][1]}")
            out.append((start, tu, start != a))
            cur = tu
        if owner:
            prev = a
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true", help="report differences, write nothing")
    a = ap.parse_args()

    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    layouts = {v: seg_layout(v) for v in atlas.VERSIONS}
    segs = [s for s, _, _ in layouts["us"]]
    status = 0
    # labels for run starts that fall before the run's first label
    added = 0
    for kind in ("rodata", "data", "bss"):
        for seg in segs:
            starts = {v: {tu: (s, moved) for s, tu, moved in runs(rows, kind, v, seg, layouts[v])}
                      for v in atlas.VERSIONS}
            for tu, (s, moved) in starts["us"].items():
                if not moved:
                    continue
                addr = {v: starts[v][tu][0] for v in atlas.VERSIONS if tu in starts[v]}
                if any(r[v] and int(r[v], 16) == x for r in rows for v, x in addr.items()):
                    continue
                row = {k: "" for k in atlas.SYM_FIELDS}
                row.update(name=f"D_{s:08X}", kind=kind, tu=tu, status="auto",
                           notes="object start before the first referenced label",
                           **{v: f"{x:08X}" for v, x in addr.items()})
                if a.check:
                    print(f"missing atlas row {row['name']} ({kind} start of {tu})")
                    status = 1
                else:
                    rows.append(row)
                    added += 1
    if added:
        atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, sorted(rows, key=atlas.sort_key))
        atlas.cmd_gen()
        print(f"atlas: {added} object-start label(s) added")

    for ver in atlas.VERSIONS:
        cfg = ROOT / "config" / ver / f"splat.{ver}.yaml"
        lines = cfg.read_text().splitlines()
        types = {m[2]: m[1] for l in lines if (m := CODE.match(l))}
        # a C/C++ TU with no INCLUDE_ASM or INCLUDE_RODATA left carries all its sections (its C
        # defines its data); before that its .data/.bss stay asm unless a `.data`/`.bss` line is kept
        complete = {tu for tu, t in types.items() if t == "ultralib" or t in ("c", "cpp")
                    and (src := ROOT / f"{tu}.{t}").exists()
                    and not re.search(r"INCLUDE_(ASM|RODATA)\(", src.read_text())}
        layout = layouts[ver]
        pending = []  # (first index, last index, new lines)
        counts = {}
        seg = None
        by_seg: dict[str, dict[str, list[int]]] = {}
        for i, l in enumerate(lines):
            if m := SEGLINE.match(l):
                seg = m[1]
            elif (m := LINE.match(l)):
                kind = m[3].lstrip(".").removesuffix("bin")
                by_seg.setdefault(seg, {}).setdefault(kind, []).append(i)
            elif BSS_LINE.match(l):
                by_seg.setdefault(seg, {}).setdefault("bss", []).append(i)
        for seg, kinds in by_seg.items():
            rom0, vram0 = next((r, v) for s, r, v in layout if s == seg)
            for kind, idx in kinds.items():
                if idx != list(range(idx[0], idx[-1] + 1)):
                    sys.exit(f"{cfg}: {seg} {kind} lines are not consecutive")
                rs = runs(rows, kind, ver, seg, layout)
                out = []
                if kind == "bss":
                    m0 = BSS_LINE.match(lines[idx[0]])
                    indent, rom = m0[1], m0[2]
                    dotted = {m[5] for i in idx if (m := BSS_LINE.match(lines[i])) and m[3] == ".bss"}
                    if int(m0[4], 16) != rs[0][0]:
                        sys.exit(f"{ver} {seg} bss: first run at 0x{rs[0][0]:08X}, config at 0x{m0[4]}")
                    for start, tu, _ in rs:
                        t = types.get(tu)
                        typ = ".bss" if t == "hasm" or tu in complete or (t in ("c", "cpp") and tu in dotted) else "bss"
                        # a pad (alignment after a library object built from source) stays a `bss` piece
                        out.append(f"{indent}- {{ start: 0x{rom}, type: {typ}, vram: 0x{start:08X}, name: {tu} }}")
                else:
                    m0 = LINE.match(lines[idx[0]])
                    indent, first = m0[1], int(m0[2], 16)
                    dotted = {m[4] for i in idx if (m := LINE.match(lines[i])) and m[3] == "." + kind}
                    if rs[0][0] - vram0 + rom0 != first:
                        sys.exit(f"{ver} {seg} {kind}: first run at 0x{rs[0][0] - vram0 + rom0:X}, config at 0x{first:X}")
                    for start, tu, _ in rs:
                        t = types.get(tu)
                        if t == "textbin" or tu.startswith("pad/"):
                            typ = kind + "bin"  # RSP microcode data, or a pad's junk bytes: binaries
                        elif t == "hasm" or tu in complete or (t in ("c", "cpp") and (kind == "rodata" or tu in dotted)):
                            typ = "." + kind
                        else:
                            typ = kind
                        out.append(f"{indent}- [0x{start - vram0 + rom0:X}, {typ}, {tu}]")
                pending.append((idx[0], idx[-1], out))
                counts[(seg, kind)] = len(out)
        for i0, i1, out in sorted(pending, reverse=True):  # bottom up, so indices stay valid
            lines[i0:i1 + 1] = out
        new_text = "\n".join(lines) + "\n"
        if new_text != cfg.read_text():
            if a.check:
                print(f"{cfg.relative_to(ROOT)}: out of date")
                status = 1
            else:
                cfg.write_text(new_text)
                print(f"{cfg.relative_to(ROOT)}: " + ", ".join(f"{s} {k} {n}" for (s, k), n in sorted(counts.items())))
    return status


if __name__ == "__main__":
    sys.exit(main())
