#!/usr/bin/env python3
"""Find linker junk in .rodata and .data: object boundaries inside a TU's section piece.

    tools/sect_junk.py           writes research/tu/sect_junk.tsv, prints the boundaries inside pieces
    tools/sect_junk.py --apply   also adds an atlas row at every boundary inside a splat label
                                 (`D_<us vram>`, so splat starts a label there; then re-split)

The linker pads every object's section to 0x10 with junk bytes (stale code pointers, source text),
not zeros, and the junk differs between builds. A word of a label that differs between us and pal,
is not a relocation (a pointer whose two values point into the same symbol, or differ by a
segment delta), and lies in the last 0x10 block of a label that ends on a 0x10 boundary (the next
label starts there in both versions), is junk: an object ends at that boundary. Alignment inside
one object never reaches 12 bytes before a string or word, so junk that ends there is padding
between objects.

Columns: boundary (us vram), section, the label holding the junk, its TU, the us/pal words,
`inside` when the boundary falls inside the TU's piece (a hidden boundary), `end`, or `label`
when the junk ends inside a splat label (the label runs on into the next object; split it there).
Junk that equals in both versions, or that splat's labels hide, is not found: the list is a lower
bound. Real data that differs by version (VERSION_DATA) is excluded by hand.
"""
from __future__ import annotations

import bisect
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402

LINE = re.compile(r"/\* ([0-9A-F]+) ([0-9A-F]{8})")
DLABEL = re.compile(r"^dlabel ([\w.$]+)")
ROMS = {"us": "baserom.z64", "pal": "baserom.pal.z64"}
# labels whose differing words are real version differences (docs/version_diffs.md), not junk
VERSION_DATA = {
    "D_80127B30", "D_80127B48", "D_80127B60", "D_80127BCC",  # a constant, 110 in us, 112 in pal
    "D_800026E0",  # a table of small integers whose first entries differ (0x1B/0x1A vs 0x37/0x36)
}
OUT = ROOT / "research/tu/sect_junk.tsv"


def labels(ver: str) -> dict[int, tuple[str, int, str, int | None]]:
    """vram -> (name, rom, section, next label's vram) for every .rodata/.data label."""
    seq: dict[str, list[list]] = {"rodata": [], "data": []}
    for f in sorted((ROOT / "asm" / ver / "data").rglob("*.s")):
        kind = f.name.split(".")[-2]
        if kind not in seq:
            continue
        for ln in f.read_text(errors="replace").splitlines():
            if m := DLABEL.match(ln):
                seq[kind].append([m[1], None, None])
            elif seq[kind] and seq[kind][-1][1] is None and (m := LINE.search(ln)):
                seq[kind][-1][1], seq[kind][-1][2] = int(m[2], 16), int(m[1], 16)
    out = {}
    for kind, labs in seq.items():  # pieces are separate files: the next label may be in the next one
        labs = sorted((s for s in labs if s[1] is not None), key=lambda s: s[1])
        for i, (name, vram, rom) in enumerate(labs):
            nxt = labs[i + 1][1] if i + 1 < len(labs) and labs[i + 1][2] - rom == labs[i + 1][1] - vram else None
            out[vram] = (name, rom, kind, nxt)
    return out


def deltas() -> set[int]:
    """pal - us offsets of paired functions (the segment shifts)."""
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    return {int(r["pal"], 16) - int(r["us"], 16) for r in rows if r["kind"] == "func" and r["us"] and r["pal"]}


def scan() -> list[dict]:
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    roms = {v: (ROOT / p).read_bytes() for v, p in ROMS.items()}
    lab = {v: labels(v) for v in ROMS}
    syms = sorted((int(r["us"], 16), int(r["pal"], 16)) for r in rows if r["us"] and r["pal"])
    starts = [a for a, _ in syms]
    common = {d for d in deltas()}
    tu_of = {int(r["us"], 16): r["tu"] for r in rows if r["us"] and r["kind"] in ("rodata", "data")}
    piece_end: dict[tuple[str, str], int] = {}
    for a, (_, _, kind, nxt) in lab["us"].items():
        if (t := tu_of.get(a)) and nxt:
            piece_end[(t, kind)] = max(piece_end.get((t, kind), 0), nxt)

    def reloc(wu: int, wp: int) -> bool:
        if not (0x80000000 <= wu < 0x80400000 and 0x80000000 <= wp < 0x80400000):
            return False
        if wp - wu in common:
            return True
        i = bisect.bisect_right(starts, wu) - 1
        return i >= 0 and wp - syms[i][1] == wu - syms[i][0]

    out = []
    for r in rows:
        if r["kind"] not in ("rodata", "data") or not r["us"] or not r["pal"] or r["name"].startswith("jtbl_") \
                or r["name"] in VERSION_DATA:
            continue
        au, ap = int(r["us"], 16), int(r["pal"], 16)
        su, sp = lab["us"].get(au), lab["pal"].get(ap)
        if not su or not sp or not su[3] or not sp[3] or su[3] - au != sp[3] - ap:
            continue
        end = su[3]

        def junk(o: int) -> str | None:
            """us/pal words at offset o into the label, if they are junk."""
            wu = int.from_bytes(roms["us"][su[1] + o:su[1] + o + 4], "big")
            wp = int.from_bytes(roms["pal"][sp[1] + o:sp[1] + o + 4], "big")
            return f"{wu:08X}/{wp:08X}" if wu != wp and not reloc(wu, wp) else None

        t = r["tu"]
        for b in range((au | 15) + 1, end + 1, 16):
            before = [w for o in range(max(0, b - 16 - au), b - au, 4) if (w := junk(o))]
            if not before:
                continue
            if b == end:
                where = "inside" if end < piece_end.get((t, su[2]), 0) else "end"
            elif any(junk(o) for o in range(b - au, min(end, b + 16) - au, 4)):
                continue  # a version difference that goes on: data, not padding
            else:
                where = "label"  # the label runs on past the junk: split it at b
            out.append({"boundary": f"{b:08X}", "section": su[2], "label": r["name"], "tu": t,
                        "words": before[0], "where": where})
    return sorted(out, key=lambda d: d["boundary"])


def read() -> list[dict]:
    if not OUT.exists():
        sys.exit(f"{OUT.relative_to(ROOT)} missing; run tools/sect_junk.py")
    return list(csv.DictReader(OUT.open(), delimiter="\t"))


def add_rows(found: list[dict]) -> int:
    """Atlas rows at the boundaries inside labels: the next object's first label."""
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    by_name = {r["name"]: r for r in rows}
    have = {(r["kind"], r["us"]) for r in rows}
    n = 0
    for d in found:
        if d["where"] != "label":
            continue
        lab = by_name[d["label"]]
        b = int(d["boundary"], 16)
        off = b - int(lab["us"], 16)
        if (lab["kind"], f"{b:08X}") in have:
            continue
        row = {k: "" for k in atlas.SYM_FIELDS}
        row.update(name=f"D_{b:08X}", kind=lab["kind"], us=f"{b:08X}", pal=f"{int(lab['pal'], 16) + off:08X}",
                   status="auto", notes="object start after linker junk (tools/sect_junk.py)")
        rows.append(row)
        n += 1
    if n:
        atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, sorted(rows, key=atlas.sort_key))
        atlas.cmd_gen()
    return n


def main() -> int:
    found = scan()
    if "--apply" in sys.argv[1:]:
        print(f"atlas: {add_rows(found)} object-start label(s) added; re-split (`make all-versions`)")
    with OUT.open("w", newline="") as fh:
        w = csv.DictWriter(fh, ["boundary", "section", "label", "tu", "words", "where"], delimiter="\t",
                           lineterminator="\n")
        w.writeheader()
        w.writerows(found)
    inside = [d for d in found if d["where"] in ("inside", "label")]
    for d in inside:
        print(f"{d['boundary']} {d['section']:6} {d['tu']:22} {d['label']} {d['words']} {d['where']}")
    print(f"{len(found)} junk boundar(ies), {len(inside)} inside a TU's piece or a label -> {OUT.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
