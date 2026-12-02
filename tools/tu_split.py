#!/usr/bin/env python3
"""Split a code block into TUs in every version's splat config, tus.csv and the atlas.

    tools/tu_split.py <block> <spec>          apply a spec
    tools/tu_split.py --pad-spec <block>      print a spec with one TU per junk-pad-delimited run
                                              (pads still in the asm: research/version_map/pads_<ver>.tsv)
    tools/tu_split.py --fill                  set every function row's `tu` from the tus.csv ranges

<block> is a code subsegment name present in the configs (e.g. `src/seg2_text`). <spec> lists
the TUs in order, one per line (`#` starts a comment):

    <tu id> <first function> <status> [notes...]

The first TU must start at the block's first function. A TU starts, in each version, at that
version's atlas address of its first function; a TU whose first function is absent from a
version is absent there.

Junk padding: before every TU start and at the block's end, the bytes between the end of the
last atlas function's code (junk tails trimmed, `tools/version_map.py`) and the boundary become a
`textbin` piece `pad/<seg>_<us vram>` (named after the pad's start in us, or the boundary if us
has no pad there). Objects are 0x10-aligned in every segment, so a pad of 0x10 bytes or more is
reported.

The block's line in each config is replaced by one line per TU (plus pads), each with the block's
type (`cpp` for game code), the block's tus.csv row by one row per TU (ranges filled from the
configs), and the `tu` column of every function inside a TU is set. Run `atlas.py gen`,
`tools/sect_split.py`, `make split` for every version, `tools/gen_c.py` (stub-only files are
rewritten; a cut through real C moves by hand), split again, `make all-versions` afterwards.
"""
from __future__ import annotations

import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/atlas"))
sys.path.insert(0, str(ROOT / "tools"))
import atlas  # noqa: E402
import version_map  # noqa: E402

STATUSES = {"coarse", "candidate", "split", "lib"}
SUBSEG = re.compile(r"^(\s*)- \[0x([0-9A-Fa-f]+),\s*(\w+),\s*([\w/.]+)\]")
SEGNAME = re.compile(r"^\s*- name: (\w+)")
ALIGN = 0x10


def block_lines(ver: str, block: str) -> tuple[list[str], int, int, int, str]:
    """Config text, index of the block's line, block ROM start, ROM start of the next piece, segment."""
    cfg = ROOT / "config" / ver / f"splat.{ver}.yaml"
    text = cfg.read_text().splitlines()
    seg, idx = "", None
    for i, l in enumerate(text):
        if m := SEGNAME.match(l):
            seg = m[1]
        if (m := SUBSEG.match(l)) and m[4] == block and m[3] in atlas.CODE_TYPES:  # its .text line
            idx = i
            break
    if idx is None:
        return text, -1, 0, 0, ""
    start = int(SUBSEG.match(text[idx])[2], 16)
    nxt = None
    for l in text[idx + 1:]:
        if m := re.match(r"^\s*- \[0x([0-9A-Fa-f]+)", l) or re.match(r"^\s*- \{ start: 0x([0-9A-Fa-f]+)", l):
            nxt = int(m[1], 16)
            break
        if SEGNAME.match(l):
            break
    if nxt is None:
        sys.exit(f"{ver}: cannot find where {block} ends")
    return text, idx, start, nxt, seg


class Block:
    """One version's view of the block: its atlas functions (pads trimmed) and the vram->rom delta."""

    def __init__(self, ver: str, block: str, funcs_by_ver: dict):
        self.ver = ver
        self.text, self.idx, self.start, self.end, self.seg = block_lines(ver, block)
        if self.idx < 0:
            self.funcs = []
            return
        self.indent = SUBSEG.match(self.text[self.idx])[1]
        self.funcs = sorted((f for f in funcs_by_ver[ver] if f.seg == self.seg and self.start <= f.rom < self.end),
                            key=lambda f: f.rom)
        if not self.funcs:
            sys.exit(f"{ver}: no functions in {block}")
        self.delta = self.funcs[0].vram - self.funcs[0].rom

    def rom(self, vram: int) -> int:
        return vram - self.delta

    def code_end_before(self, rom: int) -> int:
        """End of the code of the last function that starts before rom."""
        f = max((f for f in self.funcs if f.rom < rom), key=lambda f: f.rom, default=None)
        return f.rom + 4 * len(f.words) if f else self.start


def load_funcs() -> dict:
    """Per version, the trimmed functions that have an atlas row (function-shaped junk has none)."""
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    out = {}
    for v in atlas.VERSIONS:
        known = {int(r[v], 16) for r in rows if r["kind"] == "func" and r[v]}
        out[v] = [f for f in version_map.parse_asm(v) if f.vram in known]
    return out


def tu_name(seg: str, rom: int) -> str:
    return f"src/{seg}/tu_{rom:X}"


def pad_spec(block: str) -> int:
    """One TU per run of functions between junk pads (any version)."""
    funcs = load_funcs()
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    by_addr = {(v, int(r[v], 16)): r for r in rows if r["kind"] == "func" for v in atlas.VERSIONS if r[v]}
    starts: dict[str, int] = {}  # first function name -> us rom
    us = Block("us", block, funcs)
    first = us.funcs[0]
    starts[by_addr[("us", first.vram)]["name"]] = first.rom
    for v in atlas.VERSIONS:
        b = Block(v, block, funcs)
        if b.idx < 0:
            continue
        for p in csv.DictReader((ROOT / "research/version_map" / f"pads_{v}.tsv").open(), delimiter="\t"):
            if p["seg"] != b.seg or p["size"] == "0x0":
                continue
            end = int(p["end"], 16)
            if not (b.start <= b.rom(end) < b.end):
                continue
            r = by_addr.get((v, end))
            if r is None:
                print(f"# {v}: pad ending at {end:08X} is not followed by an atlas function", file=sys.stderr)
                continue
            if not r["us"]:
                print(f"# {v}: {r['name']} after a pad is absent from us", file=sys.stderr)
                continue
            starts.setdefault(r["name"], us.rom(int(r["us"], 16)))
    for name, rom in sorted(starts.items(), key=lambda x: x[1]):
        print(f"{tu_name(us.seg, rom)} {name} coarse pad")
    return 0


def rom_of(ver: str):
    """vram -> ROM offset in a version's code segments."""
    text = (ROOT / "config" / ver / f"splat.{ver}.yaml").read_text()
    segs = sorted((int(v, 16), int(r, 16)) for r, v in
                  re.findall(r"type: code\n\s+start: (0x[0-9A-Fa-f]+)\n\s+vram: (0x[0-9A-Fa-f]+)", text))
    return lambda vram: vram - max(s for s in segs if s[0] <= vram)[0] + max(s for s in segs if s[0] <= vram)[1]


def fill() -> int:
    """Set the `tu` of every function row from the tus.csv .text ranges; report disagreements."""
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    ranges = [(v, *(int(x, 16) for x in t[v].split("-")), t["tu"])
              for t in atlas.read_csv(atlas.TUS, atlas.TU_FIELDS) for v in atlas.VERSIONS if t[v]]
    rom = {v: rom_of(v) for v in atlas.VERSIONS}
    n = bad = 0
    for r in rows:
        if r["kind"] != "func":
            continue
        hits = {tu for v in atlas.VERSIONS if r[v] for vv, s, e, tu in ranges
                if vv == v and s <= rom[v](int(r[v], 16)) < e}
        if len(hits) != 1 or r["tu"] and r["tu"] not in hits:
            print(f"{r['name']}: atlas tu {r['tu'] or '-'}, ranges say {sorted(hits) or '-'}")
            bad += 1
        elif not r["tu"]:
            r["tu"] = hits.pop()
            n += 1
    atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, rows)
    print(f"atlas: tu set on {n} function row(s), {bad} disagreement(s)")
    return 1 if bad else 0


def main() -> int:
    if len(sys.argv) == 2 and sys.argv[1] == "--fill":
        return fill()
    if len(sys.argv) == 3 and sys.argv[1] == "--pad-spec":
        return pad_spec(sys.argv[2])
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    block, spec_path = sys.argv[1], Path(sys.argv[2])
    spec = []
    for ln in spec_path.read_text().splitlines():
        ln = ln.split("#", 1)[0].strip()
        if ln:
            tu, func, status, *notes = ln.split()
            spec.append((tu, func, status, " ".join(notes)))
    if bad := [s for _, _, s, _ in spec if s not in STATUSES]:
        sys.exit(f"bad status {bad}")

    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    by_name = {r["name"]: r for r in rows}
    for _, f, _, _ in spec:
        if f not in by_name:
            sys.exit(f"{f} not in atlas")
    tus = atlas.read_csv(atlas.TUS, atlas.TU_FIELDS)
    old = next((r for r in tus if r["tu"] == block), None)
    if old is None:
        sys.exit(f"{block} not in tus.csv")

    funcs = load_funcs()
    blocks = {v: Block(v, block, funcs) for v in atlas.VERSIONS}
    us = blocks["us"]

    # TU starts per version (rom)
    starts = {}
    for v, b in blocks.items():
        if b.idx < 0:
            if old[v]:
                sys.exit(f"{v}: no subsegment line for {block}")
            continue
        s = []
        for i, (tu, f, _, _) in enumerate(spec):
            a = by_name[f][v]
            if not a:
                if i == 0:
                    sys.exit(f"{v}: first TU's function {f} absent")
                continue
            rom = b.rom(int(a, 16))
            if i == 0 and rom != b.start:
                sys.exit(f"{v}: {f} at 0x{rom:X} but {block} starts at 0x{b.start:X}")
            if rom % ALIGN:
                print(f"{v}: {tu} starts at 0x{rom:X}, not 0x{ALIGN:X}-aligned")
            s.append((tu, f, rom))
        roms = [r for *_, r in s]
        if roms != sorted(roms) or len(set(roms)) != len(roms):
            sys.exit(f"{v}: TU starts not increasing")
        starts[v] = s

    def pad_name(boundary_func: str | None) -> str:
        """pad/<seg>_<us vram of the pad start> for the boundary before boundary_func (None: block end)."""
        if boundary_func is not None and by_name[boundary_func]["us"]:
            b_rom = us.rom(int(by_name[boundary_func]["us"], 16))
        else:
            b_rom = us.end
        return f"pad/{us.seg}_{us.code_end_before(b_rom) + us.delta:08X}"

    pads_at: dict[int, str] = {}  # boundary index (len(spec) = block end) -> pad name
    index = {tu: i for i, (tu, *_) in enumerate(spec)}
    for v, b in blocks.items():
        if v not in starts:
            continue
        new = []
        bounds = [(f, r) for _, f, r in starts[v][1:]] + [(None, b.end)]
        tu_iter = iter(starts[v])
        tu, f0, r0 = next(tu_iter)
        typ = SUBSEG.match(b.text[b.idx])[3]  # the pieces keep the block's type (asm, or cpp/c stubs)
        new.append(f"{b.indent}- [0x{r0:X}, {typ}, {tu}]")
        for (bf, brom), nxt in zip(bounds, list(tu_iter) + [None]):
            p = b.code_end_before(brom)
            if p < brom:
                if brom - p >= ALIGN:
                    print(f"{v}: {brom - p:#x}-byte pad before {bf or 'block end'} at 0x{p:X}")
                new.append(f"{b.indent}- [0x{p:X}, textbin, {pad_name(bf)}]")
                pads_at[index[nxt[0]] if nxt else len(spec)] = pad_name(bf)
            if nxt:
                new.append(f"{b.indent}- [0x{nxt[2]:X}, {typ}, {nxt[0]}]")
        b.text[b.idx:b.idx + 1] = new
        cfg = ROOT / "config" / v / f"splat.{v}.yaml"
        cfg.write_text("\n".join(b.text) + "\n")
        print(f"{cfg.relative_to(ROOT)}: {block} -> {len(starts[v])} TU(s), "
              f"{sum(1 for l in new if 'textbin' in l)} pad(s)")

    pos = tus.index(old)
    new_rows = []
    have = {r["tu"] for r in tus}

    def pad_row(i: int) -> None:
        if i in pads_at and pads_at[i] not in have:
            r = {k: "" for k in atlas.TU_FIELDS}
            r.update(tu=pads_at[i], category="pad", status="split", notes="linker padding: junk bytes")
            new_rows.append(r)

    for i, (tu, _, status, notes) in enumerate(spec):
        pad_row(i)
        r = {k: "" for k in atlas.TU_FIELDS}
        r.update(tu=tu, category=old["category"], status=status, notes=notes)
        new_rows.append(r)
    pad_row(len(spec))
    tus[pos:pos + 1] = new_rows
    atlas.write_csv(atlas.TUS, atlas.TU_FIELDS, tus)
    atlas.cmd_tus(fix=True)

    # tu column of the functions inside each TU (any version's range decides)
    tus = {r["tu"]: r for r in atlas.read_csv(atlas.TUS, atlas.TU_FIELDS)}
    n = 0
    for r in rows:
        if r["kind"] != "func":
            continue
        for tu, *_ in spec:
            hit = False
            for v, b in blocks.items():
                if r[v] and tus[tu][v]:
                    s, e = (int(x, 16) for x in tus[tu][v].split("-"))
                    if s <= b.rom(int(r[v], 16)) < e:
                        hit = True
                        break
            if hit:
                if r["tu"] != tu:
                    r["tu"] = tu
                    n += 1
                break
    atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, rows)
    print(f"atlas: tu set on {n} function row(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
