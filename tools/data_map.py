#!/usr/bin/env python3
"""Map data/rodata/bss symbols between versions and optionally write them to the atlas.

    tools/data_map.py [--ref us] [other ...]            report (research/version_map/data_<ref>_<other>.tsv)
    tools/data_map.py [--ref us] [other ...] --apply    also fill atlas/symbols.csv

Needs fresh `make split` asm and a linked ELF (`make`) for every version involved: data labels
come from the per-TU dumps asm/<ver>/data/**/*.{rodata,data,bss}.s, symbol addresses from build/<ver>/*.elf.
Code inside the junk pads tools/version_map.py lists (research/version_map/pads_<ver>.tsv) is
ignored: stale copies of code refer to labels of an older build.

The code segments (main, seg2, seg3) have disjoint vram ranges, so an address names one label and
the atlas `seg` column stays blank.

Evidence, strongest first:
  code      a function pair from the atlas (both addresses known) references the two labels at
            the same aligned instruction (%hi/%lo operand). Same/imm pairs align 1:1; changed
            functions align on their common mnemonic runs.
  data      two paired labels of the same length hold pointer words at the same positions; the
            targets are paired (cell by cell, where both sides hold a pointer).
  position  an unreferenced label sits between two paired neighbours (same section) that have
            the same address delta; it is paired at that delta. If the neighbours' deltas
            differ, each delta is tried: a label of the same kind and size there is taken if it is
            the only one and stays between the neighbours. The first label of a section pairs with
            the other version's first label.
A pair is accepted when it is the majority choice in both directions.

--apply adds one row per <ref> label that is paired or referenced (`D_<vram>`, `jtbl_<vram>` for jump tables; kind from the
section) and fills <other>'s address for accepted pairs. Referenced labels of <other> left
unpaired get a version-tagged row (`D_pal_<vram>`), so splat never auto-names them into a <ref> placeholder.
Existing rows are kept; a different existing address is reported, not overwritten.
"""
from __future__ import annotations

import argparse
import bisect
import csv
import difflib
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402

SECTIONS = ("rodata", "data", "bss")
INSN = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$")
REF = re.compile(r"%(?:hi|lo)\(([A-Za-z_][\w]*)(?: ([+-]) (0x[0-9A-Fa-f]+|\d+))?\)")
DLABEL = re.compile(r"^dlabel ([\w.$]+)")
DATABIN = re.compile(r"^nonmatching ([\w.$]+), 0x([0-9A-Fa-f]+)\n+dlabel \1\n\.incbin ", re.M)
DLINE = re.compile(r"/\* (?:[0-9A-F]+ )?([0-9A-F]{8})(?: [0-9A-F]+)? \*/\s+\.(\w+)\s*(.*)$")
HASM_FUNC = re.compile(r"^[0-9a-f]+ <([\w.]+)>:$")
HASM_INSN = re.compile(r"^\s+[0-9a-f]+:\t(\S+)")
HASM_RELOC = re.compile(r"R_MIPS_(?:HI16|LO16)\t([\w.]+)(?:(\+)(0x[0-9a-f]+))?$")
WORDREF = re.compile(r"^([A-Za-z_.][\w.]*)(?: ([+-]) (0x[0-9A-Fa-f]+|\d+))?$")


def seg_of(path: Path) -> str:
    return ""  # segments have disjoint vram ranges: no segment qualifier needed


class Label:
    __slots__ = ("name", "seg", "vram", "kind", "end", "cells", "piece")

    def __init__(self, name, seg, vram, kind, piece=""):
        self.name, self.seg, self.vram, self.kind = name, seg, vram, kind
        self.piece = piece  # the TU whose section dump holds it
        self.end = None
        self.cells: list = []  # per directive: None (literal) or target (seg, address) of a .word ref

    @property
    def key(self) -> tuple[str, int]:
        return (self.seg, self.vram)


class Version:
    def __init__(self, ver: str):
        self.ver = ver
        elf = ROOT / "build" / ver / f"paperboy.{ver}.elf"
        if not elf.exists():
            sys.exit(f"{elf.relative_to(ROOT)} missing; run `make VERSION={ver}`")
        # symbol addresses come from the ELF: only a build that matches the ROM gives true ones
        rom = elf.with_suffix(".z64")
        base = ROOT / {"us": "baserom.z64", "pal": "baserom.pal.z64"}[ver]
        if not rom.exists() or rom.stat().st_mtime < elf.stat().st_mtime or rom.read_bytes() != base.read_bytes():
            sys.exit(f"{rom.relative_to(ROOT)} does not match {base.name}: its symbol addresses would be "
                     f"wrong; fix the build (`make VERSION={ver}`) first")
        self.sym: dict[str, int] = {}
        self.sym_type: dict[str, str] = {}
        for ln in subprocess.run(["mips-linux-gnu-nm", str(elf)], capture_output=True, text=True,
                                 check=True).stdout.splitlines():
            p = ln.split()
            if len(p) == 3:
                self.sym[p[2]] = int(p[0], 16)
                self.sym_type[p[2]] = p[1]
        # names the ELF lacks (labels inside C objects, e.g. complete-C libraries) from symbol_addrs
        for ln in (ROOT / "config" / ver / "symbol_addrs.txt").read_text().splitlines():
            m = re.match(r"(\w+) = 0x([0-9A-Fa-f]+);", ln)
            if m and m[1] not in self.sym:
                self.sym[m[1]] = int(m[2], 16)
        self.labels: list[Label] = []
        self.sect: dict[tuple[str, str], tuple[int, int]] = {}  # (seg, kind) -> (start, end)
        data_dir = ROOT / "asm" / ver / "data"
        for kind in SECTIONS:
            files = sorted(data_dir.rglob(f"*.{kind}.s"))
            if not files:
                sys.exit(f"asm/{ver}/data has no {kind} dumps; run `make split VERSION={ver}`")
            for f in files:
                self._parse_data(kind, f)
        self._parse_databin(data_dir)
        self.labels.sort(key=lambda l: l.key)
        self.starts: dict[str, list[int]] = defaultdict(list)
        self.seg_labels: dict[str, list[Label]] = defaultdict(list)
        for lab in self.labels:
            self.starts[lab.seg].append(lab.vram)
            self.seg_labels[lab.seg].append(lab)
        self.by_key = {l.key: l for l in self.labels}
        self.pads = self._read_pads()
        self.funcs = self._parse_funcs()
        # labels that code or data refer to (the others are splat's own cuts, e.g. a jump table's
        # tail it printed as floats)
        self.referenced = {lab.key for f in self.funcs.values() for _, r in f if (lab := self.label_of(r))}
        self.referenced |= {lab.key for l in self.labels for c in l.cells if (lab := self.label_of(c))}

    def _resolve(self, name, sign, off, seg: str) -> tuple[str, int] | None:
        """(segment, address) of name+off."""
        if name not in self.sym:
            return None
        o = int(off, 0) if off else 0
        return ("", self.sym[name] + (-o if sign == "-" else o))

    def _parse_data(self, kind: str, path: Path) -> None:
        seg = seg_of(path)
        piece = str(path.relative_to(ROOT / "asm" / self.ver / "data")).removesuffix(f".{kind}.s")
        cur = None
        last = None
        for ln in path.read_text(errors="replace").splitlines():
            m = DLABEL.match(ln)
            if m:
                cur = Label(m[1], seg, None, kind, piece)
                self.labels.append(cur)
                continue
            m = DLINE.search(ln)
            if not m or cur is None:
                continue
            vram, directive, ops = int(m[1], 16), m[2], m[3].strip()
            if cur.vram is None:
                cur.vram = vram
            size = {"word": 4, "float": 4, "short": 2, "byte": 1, "double": 8}.get(directive)
            if directive == "space":
                size = int(ops, 0)
            elif directive == "asciz":
                size = None  # strings: next line or label gives the end
            target = None
            if directive == "word":
                w = WORDREF.match(ops)
                if w and not w[1].startswith("."):
                    target = self._resolve(w[1], w[2], w[3], seg)
            cur.cells.append(target)
            last = vram + size if size else None
            cur.end = last or vram + 1
        firsts = [l for l in self.labels if l.kind == kind and l.seg == seg and l.vram is not None]
        if firsts:
            self.sect[(seg, kind)] = (min(l.vram for l in firsts), max(l.end for l in firsts))

    def _parse_databin(self, data_dir: Path) -> None:
        """.data kept as binary (RSP microcode `databin`): one opaque label per piece."""
        for f in sorted(data_dir.rglob("*.s")):
            m = DATABIN.search(f.read_text(errors="replace"))
            if m and m[1] in self.sym:
                lab = Label(m[1], seg_of(f), self.sym[m[1]], "data")
                lab.end = lab.vram + int(m[2], 16)
                self.labels.append(lab)

    def _read_pads(self) -> list[tuple[int, int]]:
        """Junk pads in .text found by tools/version_map.py: their stale code refers to nothing."""
        path = ROOT / "research/version_map" / f"pads_{self.ver}.tsv"
        if not path.exists():
            sys.exit(f"{path.relative_to(ROOT)} missing; run tools/version_map.py first")
        out = []
        for r in csv.DictReader(path.open(), delimiter="\t"):
            if int(r["size"], 16):
                out.append((int(r["vram"], 16), int(r["end"], 16)))
        return sorted(out)

    def in_pad(self, vram: int) -> bool:
        i = bisect.bisect_right(self.pads, (vram, 1 << 32)) - 1
        return i >= 0 and self.pads[i][0] <= vram < self.pads[i][1]

    def _parse_funcs(self) -> dict[tuple[str, int], list[tuple[str, tuple[str, int] | None]]]:
        """(seg, function start) -> [(mnemonic, referenced (seg, address) or None)]"""
        out: dict[tuple[str, int], list] = {}
        for s in sorted((ROOT / "asm" / self.ver).rglob("*.s")):
            if "data" in s.relative_to(ROOT / "asm" / self.ver).parts[:1]:
                continue
            seg = seg_of(s.relative_to(ROOT / "asm" / self.ver))
            cur = None
            for ln in s.read_text(errors="replace").splitlines():
                if ln.startswith("glabel "):
                    cur = []
                    start = None
                    continue
                if cur is None:
                    continue
                if ln.startswith(("endlabel ", "enddlabel ")):
                    if start is not None:
                        out[(seg, start)] = cur
                    cur = None
                    continue
                m = INSN.search(ln)
                if not m:
                    continue
                if start is None:
                    start = int(m[1], 16)
                if self.in_pad(int(m[1], 16)):
                    continue
                r = REF.search(m[3])
                cur.append((m[2], self._resolve(r[1], r[2], r[3], seg) if r else None))
        out.update(self._parse_hasm())
        return out

    def _parse_hasm(self) -> dict[tuple[str, int], list]:
        """Functions of hand-written TUs (committed .s, no address comments): read the built
        objects; %hi/%lo references come from their relocations."""
        out: dict[int, list] = {}
        cfg = (ROOT / "config" / self.ver / f"splat.{self.ver}.yaml").read_text()
        for tu in re.findall(r"- \[0x[0-9A-Fa-f]+, hasm, ([^\]]+)\]", cfg):
            obj = ROOT / "build" / self.ver / f"{tu}.o"
            if not obj.exists():
                sys.exit(f"{obj.relative_to(ROOT)} missing; run `make VERSION={self.ver}`")
            dump = subprocess.run(["mips-linux-gnu-objdump", "-dr", "--no-show-raw-insn", str(obj)],
                                  capture_output=True, text=True, check=True).stdout
            cur = None
            for ln in dump.splitlines():
                if m := HASM_FUNC.match(ln):
                    if self.sym_type.get(m[1]) in ("T", "t"):  # other labels continue the function
                        cur = out.setdefault(("", self.sym[m[1]]), [])
                elif cur is None:
                    continue
                elif m := HASM_INSN.match(ln):
                    cur.append((m[1], None))
                elif (m := HASM_RELOC.search(ln)) and cur and cur[-1][1] is None:
                    cur[-1] = (cur[-1][0], self._resolve(m[1], m[2] and "+", m[3], ""))
        return out

    def label_of(self, ref: tuple[str, int] | None) -> Label | None:
        if ref is None:
            return None
        seg, addr = ref
        starts, labels = self.starts.get(seg, []), self.seg_labels.get(seg, [])
        i = bisect.bisect_right(starts, addr) - 1
        if i < 0:
            return None
        lab = labels[i]
        end = self.sect[(seg, lab.kind)][1]
        if i + 1 < len(starts):
            end = min(end, starts[i + 1])
        return lab if addr < max(end, lab.end) else None


def align(a: list, b: list) -> tuple[list[tuple[int, int]], bool]:
    """Aligned instruction indices, and whether the alignment is exact (same mnemonic sequence)."""
    if len(a) == len(b) and all(x[0] == y[0] for x, y in zip(a, b)):
        return [(i, i) for i in range(len(a))], True
    sm = difflib.SequenceMatcher(None, [x[0] for x in a], [y[0] for y in b], autojunk=False)
    return [(blk.a + k, blk.b + k) for blk in sm.get_matching_blocks() for k in range(blk.size)], False


def lis(seq: list[int]) -> set[int]:
    """Indices of a longest strictly increasing subsequence of seq."""
    tails, tails_idx, prev = [], [], [-1] * len(seq)
    for k, v in enumerate(seq):
        p = bisect.bisect_left(tails, v)
        if p == len(tails):
            tails.append(v)
            tails_idx.append(k)
        else:
            tails[p], tails_idx[p] = v, k
        prev[k] = tails_idx[p - 1] if p > 0 else -1
    out, k = set(), tails_idx[-1] if tails_idx else -1
    while k >= 0:
        out.add(k)
        k = prev[k]
    return out


def section_of(ref: "Version", r: tuple[str, int]) -> tuple[str, str]:
    return (r[0], ref.by_key[r].kind)


def order_filter(ref: "Version", pairs: dict, votes, dropped: list) -> dict:
    """Drop pairs that break address order within a section, then pairs backed only by inexact
    (changed-function) alignment whose delta disagrees with both nearest exact neighbours.
    Keys and values are (seg, address)."""
    keep = {}
    sections = {section_of(ref, r) for r in pairs}
    for sec in sections:
        ps = sorted((r, o) for r, o in pairs.items() if section_of(ref, r) == sec)
        ok = lis([o[1] for _, o in ps])
        for k, (r, o) in enumerate(ps):
            (keep.__setitem__(r, o) if k in ok else dropped.append((r, o, "order")))
    for sec in sections:
        exact = sorted((r, o) for r, o in keep.items()
                       if section_of(ref, r) == sec and votes[(r, o)]["code"] + votes[(r, o)]["data"])
        keys = [r for r, _ in exact]
        for r, o in sorted(keep.items()):
            if section_of(ref, r) != sec or votes[(r, o)]["code"] + votes[(r, o)]["data"]:
                continue
            k = bisect.bisect_left(keys, r)
            near = [exact[i][1][1] - exact[i][0][1] for i in (k - 1, k) if 0 <= i < len(exact)]
            if near and o[1] - r[1] not in near:
                del keep[r]
                dropped.append((r, o, "delta"))
    return keep


def resolve(votes: dict[tuple[int, int], Counter]) -> dict[int, int]:
    """votes[(r, o)] -> Counter by source. Keep reciprocal majorities."""
    fwd: dict[int, Counter] = defaultdict(Counter)
    back: dict[int, Counter] = defaultdict(Counter)
    for (r, o), c in votes.items():
        n = sum(c.values())
        fwd[r][o] += n
        back[o][r] += n
    out = {}
    for r, c in fwd.items():
        o, n = c.most_common(1)[0]
        if list(c.values()).count(n) > 1:
            continue
        r2, n2 = back[o].most_common(1)[0]
        if r2 == r and list(back[o].values()).count(n2) == 1:
            out[r] = o
    return out


def map_versions(ref: Version, oth: Version, func_pairs: list[tuple[tuple[str, int], tuple[str, int]]]):
    votes: dict[tuple[int, int], Counter] = defaultdict(Counter)
    offmis: Counter = Counter()
    for ra, oa in func_pairs:
        fa, fb = ref.funcs.get(ra), oth.funcs.get(oa)
        if not fa or not fb:
            continue
        al, exact = align(fa, fb)
        for i, j in al:
            x, y = fa[i][1], fb[j][1]
            lx, ly = ref.label_of(x), oth.label_of(y)
            if lx and ly and lx.kind == ly.kind and lx.seg == ly.seg:
                votes[(lx.key, ly.key)]["code" if exact else "code~"] += 1
                if x[1] - lx.vram != y[1] - ly.vram:
                    offmis[(lx.key, ly.key)] += 1
    dropped: list = []
    pairs = order_filter(ref, resolve(votes), votes, dropped)

    # data: pointer words at the same positions of paired labels
    while True:
        new = 0
        for r, o in list(pairs.items()):
            a, b = ref.by_key[r].cells, oth.by_key[o].cells
            if len(a) != len(b):
                continue
            for x, y in zip(a, b):
                lx, ly = ref.label_of(x), oth.label_of(y)
                if x is None or y is None:
                    continue
                if lx and ly and lx.kind == ly.kind and lx.seg == ly.seg and (lx.key, ly.key) not in votes:
                    votes[(lx.key, ly.key)]["data"] += 1
                    new += 1
        if not new:
            break
        dropped.clear()
        pairs = order_filter(ref, resolve(votes), votes, dropped)

    # position: same delta on both sides within a section
    paired_o = set(pairs.values())
    for sec in sorted(set(ref.sect) & set(oth.sect)):
        seg, kind = sec
        rl = [l for l in ref.labels if (l.seg, l.kind) == sec]
        anchors = [(ref.sect[sec][0], oth.sect[sec][0])] + \
                  sorted((r[1], o[1]) for r, o in pairs.items() if section_of(ref, r) == sec) + \
                  [(ref.sect[sec][1], oth.sect[sec][1])]
        keys = [a[0] for a in anchors]
        for lab in rl:
            if lab.key in pairs:
                continue
            k = bisect.bisect_right(keys, lab.vram)
            (r0, o0), (r1, o1) = anchors[k - 1], anchors[min(k, len(anchors) - 1)]
            if o0 - r0 == o1 - r1:
                o = (seg, lab.vram + (o0 - r0))
                ol = oth.by_key.get(o)
                if o in paired_o or (ol is not None and ol.kind != kind):
                    continue
                if ol is None and not (oth.sect[sec][0] <= o[1] < oth.sect[sec][1]):
                    continue
                if ol is None and (inside := oth.label_of(o)) is not None and is_jtbl(inside):
                    continue  # never cut a jump table
                how = "position"
            else:  # the neighbours disagree: take an existing label at either delta
                cands = []
                for d in dict.fromkeys((o0 - r0, o1 - r1)):
                    o = (seg, lab.vram + d)
                    ol = oth.by_key.get(o)
                    if ol is None or ol.kind != kind or o in paired_o or not (o0 <= o[1] and (o[1] < o1 or k == len(anchors) - 1)):
                        continue
                    cands.append((ol.end - ol.vram == lab.end - lab.vram, o))
                same = [o for eq, o in cands if eq]
                if len(same) == 1:
                    o = same[0]
                elif lab.vram == ref.sect[sec][0] and k == 1 and (seg, o0) in oth.by_key and (seg, o0) not in paired_o:
                    o = (seg, o0)
                else:
                    continue
                how = "position~"
            pairs[lab.key] = o
            paired_o.add(o)
            votes[(lab.key, o)][how] += 1
    return pairs, votes, offmis, dropped


def is_jtbl(lab: Label) -> bool:
    return lab.name.startswith("jtbl_")


def placeholder(lab: Label, ver: str) -> str:
    """D_/jtbl_[<ver>_]<vram>; only the reference version (us) has no version tag."""
    prefix = "jtbl" if is_jtbl(lab) else "D"
    return f"{prefix}_{ver}_{lab.vram:08X}" if ver != "us" else f"{prefix}_{lab.vram:08X}"


def from_objects(lab: Label) -> bool:
    """A label of a library object built from source or linked from an archive (its rows come
    from the object, tools/lib_syms.py) or of a pad: splat's dump labels there are not symbols."""
    if lab.piece.startswith("pad/"):
        return True
    src = ROOT / f"{lab.piece}.c"  # none for an archive member (libultra) or a commons block
    return lab.piece.startswith("lib/") and (not src.exists() or "INCLUDE_ASM(" not in src.read_text())


def apply(ref: Version, others: dict[str, tuple[Version, dict]]) -> None:
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    by_addr = {(v, r["seg"], int(r[v], 16)): r for r in rows for v in atlas.VERSIONS if r[v]}
    added = filled = conflicts = 0

    def new_row(lab: Label, ver: str) -> dict:
        nonlocal added
        row = {k: "" for k in atlas.SYM_FIELDS}
        row.update(name=placeholder(lab, ver), kind=lab.kind, seg=lab.seg, status="auto")
        row[ver] = f"{lab.vram:08X}"
        rows.append(row)
        by_addr[(ver, lab.seg, lab.vram)] = row
        added += 1
        return row

    paired = {r for _, pairs in others.values() for r in pairs}
    for lab in ref.labels:
        if (ref.ver, lab.seg, lab.vram) not in by_addr and (lab.key in paired or lab.key in ref.referenced) \
                and not from_objects(lab):
            new_row(lab, ref.ver)
    for ver, (oth, pairs) in others.items():
        for r, o in sorted(pairs.items()):
            if (ref.ver, *r) not in by_addr and from_objects(ref.by_key[r]):
                continue
            row = by_addr[(ref.ver, *r)]
            have = by_addr.get((ver, *o))
            if have is not None and have is not row:
                print(f"conflict: {row['name']} ({ref.ver}) vs {have['name']} ({ver} {o[1]:08X}) already separate rows")
                conflicts += 1
            elif row[ver] and int(row[ver], 16) != o[1]:
                print(f"conflict: {row['name']} has {ver}={row[ver]}, data map says {o[1]:08X}")
                conflicts += 1
            elif not row[ver]:
                row[ver] = f"{o[1]:08X}"
                by_addr[(ver, *o)] = row
                filled += 1
        for lab in oth.labels:
            if (ver, lab.seg, lab.vram) not in by_addr and lab.key in oth.referenced and not from_objects(lab):
                new_row(lab, ver)
    atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, sorted(rows, key=atlas.sort_key))
    print(f"atlas: {added} row(s) added, {filled} address(es) filled, {conflicts} conflict(s)")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("others", nargs="*", metavar="other")
    ap.add_argument("--ref", default="us", choices=atlas.VERSIONS)
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    others = a.others or [v for v in atlas.VERSIONS if v != a.ref]
    if bad := [v for v in others if v not in atlas.VERSIONS or v == a.ref]:
        ap.error(f"bad version(s): {bad}")

    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    ref = Version(a.ref)
    results = {}
    for ver in others:
        oth = Version(ver)
        fp = [((r["seg"], int(r[a.ref], 16)), (r["seg"], int(r[ver], 16))) for r in rows
              if r["kind"] == "func" and r[a.ref] and r[ver]]
        pairs, votes, offmis, dropped = map_versions(ref, oth, fp)
        for r, o, why in dropped:
            if r not in pairs:
                print(f"  dropped {r[0] or 'main'} {r[1]:08X} -> {o[1]:08X} ({why}; {dict(votes[(r, o)])})")
        results[ver] = (oth, pairs)

        out = ROOT / "research/version_map" / f"data_{a.ref}_{ver}.tsv"
        inv = {o: r for r, o in pairs.items()}
        with out.open("w", newline="") as fh:
            w = csv.writer(fh, delimiter="\t", lineterminator="\n")
            w.writerow(["seg", f"{a.ref}_vram", f"{ver}_vram", "kind", "delta", "evidence", "offset_mismatch"])
            for lab in ref.labels:
                o = pairs.get(lab.key)
                ev = votes.get((lab.key, o), Counter()) if o is not None else Counter()
                w.writerow([lab.seg or "main", f"{lab.vram:08X}", f"{o[1]:08X}" if o is not None else "", lab.kind,
                            f"{o[1] - lab.vram:+#x}" if o is not None else "",
                            " ".join(f"{k}:{n}" for k, n in sorted(ev.items())),
                            offmis.get((lab.key, o), "") if o is not None else ""])
            for lab in oth.labels:
                if lab.key not in inv:
                    w.writerow([lab.seg or "main", "", f"{lab.vram:08X}", lab.kind, "", f"only-{ver}", ""])
        ev = Counter()
        for r, o in pairs.items():
            ev[max(votes[(r, o)], key=lambda k: ["position~", "position", "code~", "data", "code"].index(k))] += 1
        per_kind = Counter(ref.by_key[r].kind for r in pairs)
        tot = Counter(l.kind for l in ref.labels)
        print(f"{a.ref}->{ver}: " + ", ".join(f"{k} {per_kind[k]}/{tot[k]}" for k in SECTIONS)
              + f"; by {dict(ev)}; {len(oth.labels) - len(pairs)} {ver} label(s) unpaired; "
              + f"{sum(1 for k in offmis if pairs.get(k[0]) == k[1])} pair(s) with offset mismatches")
        print(f"wrote {out.relative_to(ROOT)}")
    if a.apply:
        apply(ref, results)
    return 0


if __name__ == "__main__":
    sys.exit(main())
