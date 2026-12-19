#!/usr/bin/env python3
"""Check that each game TU's compiled sections fill their config pieces; add the linker's padding
after a section that now ends early.

    tools/obj_fit.py [-v VER|all]     report every dotted piece (.rodata/.data/.bss) of a game TU
                                      whose object section is not the piece's size
    tools/obj_fit.py --apply          add a `pad/<seg>_<us vram>` row and TU where an object ends
                                      before its piece (up to the next 0x10 boundary); then run
                                      tools/sect_split.py and `make all-versions`

While a TU's last .rodata label is an INCLUDE_RODATA stub, the label's asm carries the junk the
linker put after the object, so the object fills its piece. Once that label is compiled (a vtable,
a literal), the object ends before the piece and the junk needs a piece of its own: a data-only
TU `pad/<seg>_<us vram>` (tus.csv category `pad`), cut as a binary piece, the way
tools/lib_syms.py does it for library objects. The objects come from `make` (build/<ver>/<tu>.o).
A section that ends mid-word (a 1-byte `""` literal last) gets no pad row: the bytes up to the
word boundary belong in the TU, as `RODATA_JUNK(...)` after the literal.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402
import sect_split  # noqa: E402
from ultralib import parse_elf  # noqa: E402

KIND = {".rodata": "rodata", ".data": "data", ".bss": "bss"}


def pieces(ver: str) -> list[tuple[str, str, int, int]]:
    """(section, tu, start, end) of every dotted game piece; addresses are vram."""
    layout = sect_split.seg_layout(ver)
    lines = (ROOT / "config" / ver / f"splat.{ver}.yaml").read_text().splitlines()
    seq: dict[tuple[str, str], list[tuple[int, str, str]]] = {}  # (seg, kind) -> (vram, type, tu)
    code_start: dict[str, int] = {}
    seg = None
    for ln in lines:
        if m := sect_split.SEGLINE.match(ln):
            seg = m[1]
        elif m := sect_split.LINE.match(ln):
            rom0, vram0 = next((r, v) for s, r, v in layout if s == seg)
            kind = m[3].lstrip(".").removesuffix("bin")
            seq.setdefault((seg, kind), []).append((int(m[2], 16) - rom0 + vram0, m[3], m[4]))
        elif m := sect_split.BSS_LINE.match(ln):
            seq.setdefault((seg, "bss"), []).append((int(m[4], 16), m[3], m[5]))
            rom0, vram0 = next((r, v) for s, r, v in layout if s == seg)
            code_start.setdefault(seg + ".data_end", int(m[2], 16) - rom0 + vram0)
        elif (m := sect_split.CODE.match(ln)) and seg and seg not in code_start:
            rom0, vram0 = next((r, v) for s, r, v in layout if s == seg)
            code_start[seg] = int(re.search(r"0x([0-9A-Fa-f]+)", ln)[1], 16) - rom0 + vram0
    out = []
    for (seg, kind), ps in seq.items():
        for i, (start, typ, tu) in enumerate(ps):
            if i + 1 < len(ps):
                end = ps[i + 1][0]
            elif kind == "rodata":
                end = code_start.get(seg)
            elif kind == "data":
                end = code_start.get(seg + ".data_end")
            else:
                end = None
            if typ.startswith(".") and tu.startswith("src/") and end is not None:
                out.append(("." + kind, tu, start, end))
    return out


def scan(vers: list[str]) -> list[dict]:
    tus = {r["tu"]: r for r in atlas.read_csv(atlas.TUS, atlas.TU_FIELDS)}
    found = []
    for ver in vers:
        for sect, tu, start, end in pieces(ver):
            if tus.get(tu, {}).get("category") != "game":
                continue
            obj = ROOT / "build" / ver / f"{tu}.o"
            if not obj.exists():
                found.append(dict(ver=ver, tu=tu, sect=sect, start=start, end=end, size=None))
                continue
            o = parse_elf(obj.read_bytes(), tu)
            size = o.sects.get(sect, (0, 0))[0]
            if size != end - start:
                found.append(dict(ver=ver, tu=tu, sect=sect, start=start, end=end, size=size))
    return found


def apply(found: list[dict]) -> int:
    """A pad row (every version: piece start + the object's size) and TU after each section that
    ends before its piece; an existing row there gets the missing versions' addresses. A section that
    ends early in some versions only, or with another size, is reported and left alone."""
    ref = atlas.VERSIONS[0]
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    tus = atlas.read_csv(atlas.TUS, atlas.TU_FIELDS)
    have = {t["tu"] for t in tus}
    starts = {v: {(tu, sect): (st, en) for sect, tu, st, en in pieces(v)} for v in atlas.VERSIONS}
    sizes: dict[tuple[str, str], int] = {}
    for d in found:
        span = d["end"] - d["start"]
        if d["size"] is not None and d["size"] < span and span - d["size"] < 16 and d["end"] % 16 == 0:
            sizes.setdefault((d["tu"], d["sect"]), d["size"])
    per: dict[tuple[str, str], dict[str, int]] = {}
    for d in found:
        per.setdefault((d["tu"], d["sect"]), {})[d["ver"]] = d["size"]
    n = 0
    for (tu, sect), size in sorted(sizes.items()):
        if per[tu, sect] != {v: size for v in atlas.VERSIONS if (tu, sect) in starts[v]}:
            print(f"{tu} {sect}: ends early in {', '.join(per[tu, sect])} only, or not at the same size; "
                  "add the pad rows by hand (pad/<seg>_<ver>_<vram>)")
            continue
        e = {v: starts[v][(tu, sect)][0] + size for v in atlas.VERSIONS if (tu, sect) in starts[v]}
        if ref not in e:
            continue
        if e[ref] % 4:
            print(f"{tu} {sect}: ends mid-word at {e[ref]:08X}; end it with RODATA_JUNK(...) holding the "
                  "linker's bytes up to the word boundary (they may differ per version), then run again")
            continue
        kind = KIND[sect]
        seg = sect_split.seg_of(sect_split.seg_layout(ref), e[ref])
        pad = f"pad/{seg}_{e[ref]:08X}"
        at = next((r for r in rows if r["kind"] == kind and r[ref] and int(r[ref], 16) == e[ref]), None)
        if at is None:
            at = {k: "" for k in atlas.SYM_FIELDS}
            at.update(name=f"D_{e[ref]:08X}", kind=kind, status="auto")
            rows.append(at)
        for v, a in e.items():
            at[v] = f"{a:08X}"
        at["tu"] = pad
        at["notes"] = f"linker padding after {Path(tu).name}'s {sect}"
        if pad not in have:
            t = {k: "" for k in atlas.TU_FIELDS}
            t.update(tu=pad, category="pad", status="split", notes=f"linker padding after {Path(tu).name}'s {sect}")
            tus.append(t)
            have.add(pad)
        n += 1
        print(f"{pad}: after {tu} {sect} ({', '.join(f'{v} {a:08X}' for v, a in sorted(e.items()))})")
    if n:
        atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, sorted(rows, key=atlas.sort_key))
        atlas.write_csv(atlas.TUS, atlas.TU_FIELDS, tus)
        atlas.cmd_gen()
    return n


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-v", "--version", default="all")
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    vers = atlas.VERSIONS if a.version == "all" else [a.version]
    found = scan(atlas.VERSIONS if a.apply else vers)
    for d in found:
        got = "no object (run make)" if d["size"] is None else f"object 0x{d['size']:X}"
        print(f"{d['ver']:4} {d['tu']:24} {d['sect']:7} piece {d['start']:08X}-{d['end']:08X} "
              f"(0x{d['end'] - d['start']:X}), {got}")
    if a.apply:
        print(f"obj_fit: {apply(found)} pad(s) added; run tools/sect_split.py")
        return 0
    print(f"obj_fit: {len(found)} piece(s) differ")
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
