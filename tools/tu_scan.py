#!/usr/bin/env python3
"""Collect .text TU-boundary evidence inside game-code TUs, across every version.

    tools/tu_scan.py [TU ...]     default: every tus.csv row with status `coarse`
                                  writes research/tu/scan/<tu>.tsv, prints a summary

Junk pads are already cut (`tools/tu_split.py`), so every TU starts and ends at a sure boundary.
For each later function start in a TU:

  align    the start is 0x10-aligned (the object alignment of every segment) in every version
           where it exists. A misaligned start cannot begin a TU.
  ro       .rodata feasibility in every version: the labels referenced by the TU's functions
           before the cut and after it are disjoint, and all of the earlier ones lie below the
           later ones ("ok", "shared D_x", "order", or "-" when one side references none). Also
           needs a 0x10-aligned address at or after the end of the earlier part's last label and
           at or below the later part's first label ("align").
  da       the same test for .data, using only labels no other TU references.

Verdicts: `no` (misaligned somewhere), `ro-no` (aligned but .rodata or .data says no), `open`
(aligned, the sections agree or say nothing), `open+` (aligned and both sides have .rodata or
.data that agrees). Needs every version split and built (`make all-versions`).
"""
from __future__ import annotations

import argparse
import csv
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402
import data_map  # noqa: E402

ALIGN = 0x10


def label_end(V: data_map.Version, lab: data_map.Label) -> int:
    return lab.end if lab.end else lab.vram + 4


def refs_by_func(V: data_map.Version, kind: str) -> dict[int, set[int]]:
    """Function start -> addresses of the `kind` labels it references."""
    out: dict[int, set[int]] = {}
    for (_, start), insns in V.funcs.items():
        s = set()
        for _, ref in insns:
            lab = V.label_of(ref)
            if lab is not None and lab.kind == kind:
                s.add(lab.vram)
        out[start] = s
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tus", nargs="*")
    a = ap.parse_args()

    tus = atlas.read_csv(atlas.TUS, atlas.TU_FIELDS)
    targets = a.tus or [r["tu"] for r in tus if r["status"] == "coarse"]
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    vers = {v: data_map.Version(v) for v in atlas.VERSIONS}
    fn_tu = {(v, int(r[v], 16)): r["tu"] for r in rows if r["kind"] == "func" for v in atlas.VERSIONS if r[v]}
    ro_refs = {v: refs_by_func(V, "rodata") for v, V in vers.items()}
    da_refs = {v: refs_by_func(V, "data") for v, V in vers.items()}
    data_users: dict[tuple[str, int], set[str]] = defaultdict(set)
    for v in atlas.VERSIONS:
        for start, labs in da_refs[v].items():
            if (tu := fn_tu.get((v, start))) is not None:
                for lab in labs:
                    data_users[(v, lab)].add(tu)

    totals = defaultdict(int)
    outdir = ROOT / "research/tu/scan"
    outdir.mkdir(parents=True, exist_ok=True)
    for tu in targets:
        funcs = sorted((r for r in rows if r["kind"] == "func" and r["tu"] == tu and r["us"]),
                       key=lambda r: int(r["us"], 16))
        ro: dict[str, list] = {}
        da: dict[str, list] = {}
        for v in atlas.VERSIONS:
            ro[v] = [ro_refs[v].get(int(r[v], 16), set()) if r[v] else None for r in funcs]
            da[v] = [{x for x in da_refs[v].get(int(r[v], 16), set()) if data_users[(v, x)] == {tu}}
                     if r[v] else None for r in funcs]

        def feasible(per_ver, i):
            res = "-"
            for v in atlas.VERSIONS:
                sets = per_ver[v]
                if sets[i] is None:
                    continue
                left = set().union(*(s for s in sets[:i] if s))
                right = set().union(*(s for s in sets[i:] if s))
                if not left or not right:
                    continue
                if left & right:
                    lab = vers[v].by_key.get(("", min(left & right)))
                    return f"shared {lab.name if lab else hex(min(left & right))}"
                if max(left) > min(right):
                    return "order"
                end = label_end(vers[v], vers[v].by_key[("", max(left))])
                if -(-end // ALIGN) * ALIGN > min(right):
                    return "align"
                res = "ok"
            return res

        counts = defaultdict(int)
        with (outdir / f"{tu.replace('/', '_')}.tsv").open("w", newline="") as fh:
            w = csv.writer(fh, delimiter="\t", lineterminator="\n")
            w.writerow(["us", "name", "size", *[f"al_{v}" for v in atlas.VERSIONS], "ro", "da", "n_ro", "n_da",
                        "verdict"])
            for i, r in enumerate(funcs):
                nxt = funcs[i + 1]["us"] if i + 1 < len(funcs) else None
                size = int(nxt, 16) - int(r["us"], 16) if nxt else ""
                n_ro, n_da = len(ro["us"][i] or ()), len(da["us"][i] or ())
                if i == 0:
                    w.writerow([r["us"], r["name"], size, *[""] * len(atlas.VERSIONS), "", "", n_ro, n_da, "start"])
                    continue
                al = {v: (int(r[v], 16) % ALIGN == 0) if r[v] else None for v in atlas.VERSIONS}
                ro_v, da_v = feasible(ro, i), feasible(da, i)
                if any(x is False for x in al.values()):
                    verdict = "no"
                elif ro_v.startswith(("shared", "order", "align")) or da_v.startswith(("shared", "order", "align")):
                    verdict = "ro-no"
                elif "ok" in (ro_v, da_v):
                    verdict = "open+"
                else:
                    verdict = "open"
                counts[verdict] += 1
                w.writerow([r["us"], r["name"], size, *["" if al[v] is None else int(al[v]) for v in atlas.VERSIONS],
                            ro_v, da_v, n_ro, n_da, verdict])
        for k, n in counts.items():
            totals[k] += n
    print(f"{len(targets)} TU(s): " + ", ".join(f"{k} {totals[k]}" for k in ("open+", "open", "ro-no", "no")))
    return 0


if __name__ == "__main__":
    sys.exit(main())
