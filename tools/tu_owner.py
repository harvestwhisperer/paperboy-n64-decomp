#!/usr/bin/env python3
"""Assign .rodata, .data and .bss labels to TUs and record the result.

    tools/tu_owner.py [--apply]     writes research/tu/owners.tsv; --apply fills atlas `tu` (and .bss scope)

Each code segment (main, seg2, seg3) is linked rodata-first, every section in object order. A
segment's labels belong to the TUs of that segment. .rodata is file-local: a label referenced from
code belongs to the referencing TU. .data and .bss can be referenced from any TU (seg2/seg3 code
reads main's).

Assignment (per segment and section, us): labels in address order get TUs in .text order, never
going back (dynamic programming), changing TU only where a 16-aligned address lies after the
previous label's start; a change right after linker junk (tools/sect_junk.py) is preferred.
Score: per label, the number of distinct addresses in it that the
assigned TU references (a struct or array used field by field counts once per field, whether or
not the atlas splits it into labels), plus, for a table of function pointers (a vtable), the
number of the TU's functions it holds that no other table holds (inherited methods point to the
base class), or of all its functions when every one is the same TU's (a base class's own table,
whose methods the derived tables inherit): a vtable is emitted with its class's methods, while
constructors elsewhere only refer to it; a TU change at a label that is not 16-aligned costs 0.5
(objects start 16-aligned; a reference outweighs it). Per label:
  ref        assigned TU references it (rodata: the only TU that does)
  slots      assigned TU's functions are in it (a vtable), but its code does not refer to it
  inside     unreferenced, with the same TU on both sides
  edge       unreferenced, between two different TUs (owner uncertain)
  conflict   referenced, but not by the assigned TU (cross-TU use, or a wrong cut)
--apply writes the TU into atlas/symbols.csv for `ref`, `inside` and `conflict` labels (the
monotone owner; a conflict is mostly a vtable or global used from another TU). An `edge` label right
after linker junk gets the monotone owner; another keeps an existing TU if it is one of its two neighbours (object starts set by tools/sect_split.py);
other labels are cleared. Library labels (a `lib/` TU) keep their TU, which comes from the
library objects (tools/lib_syms.py, tools/ultralib.py), and RSP microcode data keeps
its `rsp/` TU, and the linker-built constructor/destructor lists their `link/` TU (basis `rsp`;
not part of the assignment). libgcc's .rodata precedes libultra's, though its .text follows it.

A .bss label used by two TUs, or by a TU other than its owner, cannot be a static: --apply sets its
scope to `global` (a common); the others keep a blank scope.
"""
from __future__ import annotations

import argparse
import collections
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402
import data_map  # noqa: E402
import sect_junk  # noqa: E402

FORCE = 10 ** 6  # score that pins a label to its fixed owner (a library object's label)
SEGMENT = re.compile(r"- name: (\w+)\n\s+type: code\n\s+start: 0x[0-9A-Fa-f]+\n\s+vram: (0x[0-9A-Fa-f]+)")
CODE = re.compile(r"^\s*- \[0x([0-9A-Fa-f]+), (\w+), ([^\]]+)\]", re.M)


def segments(ver: str) -> list[tuple[str, int]]:
    """(segment, vram start) of the code segments, in vram order."""
    text = (ROOT / "config" / ver / f"splat.{ver}.yaml").read_text()
    return sorted(((m[1], int(m[2], 16)) for m in SEGMENT.finditer(text)), key=lambda s: s[1])


def seg_of(segs: list[tuple[str, int]], vram: int) -> str:
    out = segs[0][0]
    for name, start in segs:
        if vram >= start:
            out = name
    return out


def tu_segments(ver: str) -> dict[str, str]:
    """TU -> code segment it sits in (config order)."""
    out, seg = {}, None
    for ln in (ROOT / "config" / ver / f"splat.{ver}.yaml").read_text().splitlines():
        if m := re.match(r"^\s*- name: (\w+)", ln):
            seg = m[1]
        elif (m := CODE.match(ln)) and m[2] in atlas.CODE_TYPES:
            out[m[3]] = seg
    return out


def assign(labels, users, order, junk=frozenset()):
    """Monotone TU assignment maximizing agreement with references. users[i]: TU -> score of
    label i for that TU (distinct addresses referenced, vtable slots; FORCE for a fixed owner). A change of TU at a label that starts right after linker
    junk (`junk`: addresses) earns a bonus smaller than one reference."""
    n, m = len(labels), len(order)
    NEG = -10 ** 9
    best = [[NEG] * m for _ in range(n)]
    back = [[0] * m for _ in range(n)]
    for j in range(m):
        best[0][j] = users[0].get(order[j], 0)
    for i in range(1, n):
        aligned = labels[i].vram % 16 == 0
        # an object starts 16-aligned: a new TU needs a boundary after the previous label's start
        can_move = (labels[i - 1].vram | 15) + 1 <= labels[i].vram
        run_j, run_v = 0, NEG  # max over k < j of best[i-1][k]
        for j in range(m):
            stay = best[i - 1][j]
            move = run_v - (0 if aligned else 0.5) + (0.25 if labels[i].vram in junk else 0) if can_move else NEG
            if stay >= move:
                best[i][j], back[i][j] = stay, j
            else:
                best[i][j], back[i][j] = move, run_j
            best[i][j] += users[i].get(order[j], 0)
            if best[i - 1][j] > run_v:
                run_v, run_j = best[i - 1][j], j
    j = max(range(m), key=lambda k: best[n - 1][k])
    out = [0] * n
    for i in range(n - 1, -1, -1):
        out[i] = j
        j = back[i][j]
    return [order[k] for k in out]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()

    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    tu_of = {int(r["us"], 16): r["tu"] for r in rows if r["kind"] == "func" and r["us"] and r["tu"]}
    tus = [r for r in atlas.read_csv(atlas.TUS, atlas.TU_FIELDS) if r["us"]]
    tseg = tu_segments("us")
    order = [r["tu"] for r in sorted(tus, key=lambda r: int(r["us"].split("-")[0], 16))
             if r["category"] not in ("boot", "rsp", "pad")]
    # owners fixed elsewhere: RSP microcode data (its layout), linker-built lists (`link/`)
    rsp_tus = {r["tu"] for r in atlas.read_csv(atlas.TUS, atlas.TU_FIELDS) if r["category"] in ("rsp", "link")}
    rsp_owned = {int(r["us"], 16): r["tu"] for r in rows if r["tu"] in rsp_tus and r["us"]}
    segs = segments("us")
    V = data_map.Version("us")
    junk = {int(d["boundary"], 16) for d in sect_junk.read()}
    fixed = {(r["kind"], int(r["us"], 16)): r["tu"] for r in rows
             if r["us"] and r["kind"] in ("rodata", "data", "bss") and r["tu"].startswith(("lib/", "pad/"))}

    result = {}
    scope: dict[int, str] = {}
    out = ROOT / "research/tu/owners.tsv"
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["us_vram", "name", "section", "tu", "basis", "referenced_by"])
        lines = []
        n_tables = collections.Counter(f for l in V.labels for f in {c[1] for c in l.cells if c})
        for kind in ("rodata", "data", "bss"):
            users = collections.defaultdict(lambda: collections.defaultdict(set))  # label -> TU -> addresses
            for (_, f), ins in V.funcs.items():
                for _, t in ins:
                    lab = V.label_of(t)
                    if lab and lab.kind == kind and f in tu_of:
                        users[lab.vram][tu_of[f]].add(t)
            # a table of function pointers (vtable) is emitted with the functions it holds
            # (only functions no other table holds: inherited methods point to the base class)
            slots = collections.defaultdict(lambda: collections.defaultdict(set))
            for l in V.labels:
                if l.kind == kind:
                    held = {c[1] for c in l.cells if c and c[1] in tu_of}
                    if len({tu_of[f] for f in held}) == 1 and len(held) > 1:
                        own = held  # every slot is one TU's: a base class's own table
                    else:
                        own = {f for f in held if n_tables[f] == 1}
                    for f in own:
                        slots[l.vram][tu_of[f]].add(f)
            lines += [[f"{l.vram:08X}", l.name, kind, rsp_owned[l.vram], "rsp",  # owner: microcode layout
                       " ".join(sorted(users.get(l.vram, {})))]
                      for l in V.labels if l.kind == kind and l.vram in rsp_owned]
            for seg, _ in segs:
                # pads (linker padding after a library object) lie between objects: not assigned
                labs = [l for l in V.labels if l.kind == kind and l.vram not in rsp_owned
                        and seg_of(segs, l.vram) == seg and not fixed.get((kind, l.vram), "").startswith("pad/")]
                if not labs:
                    continue
                kind_order = [t for t in order if tseg.get(t) == seg]
                if kind == "rodata":  # libgcc's .rodata precedes libultra's (its .text follows it)
                    gcc = [t for t in kind_order if t.startswith("lib/gcc/")]
                    rest = [t for t in kind_order if t not in gcc]
                    at = next((i for i, t in enumerate(rest) if t.startswith("lib/libultra/")), len(rest))
                    kind_order = rest[:at] + gcc + rest[at:]
                weights = [{t: len(users.get(l.vram, {}).get(t, set()) | slots.get(l.vram, {}).get(t, set()))
                            for t in {*users.get(l.vram, {}), *slots.get(l.vram, {})}} for l in labs]
                for i, l in enumerate(labs):  # a library label's owner is fixed (its object): force it
                    if (t := fixed.get((kind, l.vram), "")).startswith("lib/"):
                        weights[i] = {t: FORCE}
                own = assign(labs, weights, kind_order, junk)
                us = [set(users.get(l.vram, {})) for l in labs]
                sl = [set(slots.get(l.vram, {})) for l in labs]
                c = collections.Counter()
                for i, (lab, t) in enumerate(zip(labs, own)):
                    if t in us[i]:
                        basis = "ref"
                    elif t in sl[i]:
                        basis = "slots"  # holds pointers to the owner's functions (a vtable)
                    elif us[i]:
                        basis = "conflict"
                    else:
                        prev_t = own[i - 1] if i else None
                        next_t = own[i + 1] if i + 1 < len(own) else None
                        basis = "inside" if prev_t in (None, t) and next_t in (None, t) else "edge"  # segment ends count as inside
                    c[basis] += 1
                    nb = {own[i - 1] if i else None, own[i + 1] if i + 1 < len(own) else None, t}
                    result[(kind, lab.vram)] = (t, basis, nb)
                    lines.append([f"{lab.vram:08X}", lab.name, kind, t, basis, " ".join(sorted(us[i]))])
                    if kind == "bss" and (len(us[i]) > 1 or us[i] - {t}):
                        scope[lab.vram] = "global"  # used by two TUs, or by a TU other than its owner
                print(f"{seg} {kind}: {len(labs)} labels -> " + ", ".join(f"{k} {v}" for k, v in sorted(c.items())))
        w.writerows(sorted(lines, key=lambda ln: int(ln[0], 16)))
    print(f"wrote {out.relative_to(ROOT)}")

    if a.apply:
        n = 0
        for r in rows:
            if r["kind"] in ("rodata", "data", "bss") and r["us"]:
                if (r["kind"], int(r["us"], 16)) not in result:
                    continue
                t, basis, nb = result[(r["kind"], int(r["us"], 16))]
                if r["tu"].startswith(("lib/", "pad/")) or r["tu"] in rsp_tus:
                    continue  # owner from the library objects (tools/lib_syms.py, ultralib.py) / the microcode layout
                if basis in ("ref", "slots", "inside", "conflict"):  # conflict: used from another TU too
                    new = t
                elif basis == "edge" and int(r["us"], 16) in junk:
                    new = t  # right after linker junk: the next object starts here
                elif basis == "edge" and r["tu"] in nb:
                    new = r["tu"]
                else:
                    new = ""
                if r["tu"] != new:
                    r["tu"] = new
                    n += 1
                if r["kind"] == "bss" and r["status"] != "lib":
                    r["scope"] = scope.get(int(r["us"], 16), "")
        atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, rows)
        print(f"atlas: tu updated on {n} rodata/data/bss row(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
