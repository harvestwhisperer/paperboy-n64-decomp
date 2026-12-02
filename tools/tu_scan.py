#!/usr/bin/env python3
"""Collect .text TU-boundary evidence inside game-code TUs, across every version.

    tools/tu_scan.py [TU ...]     default: every game TU (category `game`)
                                  writes research/tu/scan/<tu>.tsv, prints a summary

Junk pads are already cut (`tools/tu_split.py`), so every TU starts and ends at a sure boundary.
For each later function start in a TU:

  align    the start is 0x10-aligned (the object alignment of every segment) in every version
           where it exists. A misaligned start cannot begin a TU.
  ro       .rodata feasibility in every version: the TU's own labels (atlas `tu`; a vtable or
           table of another TU says nothing) referenced by its functions (a table holding a
           function that no other table holds counts as referenced by it) before the cut and after
           it are disjoint, and all of the earlier ones lie below the
           later ones ("ok", "shared D_x", "order", or "-" when one side references none). Also
           needs a 0x10-aligned address at or after the end of the earlier part's last label and
           at or below the later part's first label ("align").
  da       the same test for .data, using only labels no other TU references.
  junk     linker junk in the TU's .rodata/.data piece (tools/sect_junk.py) ends an object at
           boundary B: the cut fits B when every own label of that section referenced before it
           lies below B and every one after it at or above B. Shown as `B/n`, n = the number of
           aligned, section-feasible starts that fit B (n = 1: the junk alone places the cut).

Verdicts: `no` (misaligned somewhere), `ro-no` (aligned but .rodata or .data says no), `open`
(aligned, the sections agree or say nothing), `open+` (aligned and both sides have .rodata or
.data that agrees), `junk` (open or open+, and the only start that fits a junk boundary).
Needs every version split and built (`make all-versions`) and tools/sect_junk.py run.
"""
from __future__ import annotations

import argparse
import csv
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402
import data_map  # noqa: E402
import sect_junk  # noqa: E402

ALIGN = 0x10


def label_end(V: data_map.Version, lab: data_map.Label) -> int:
    return lab.end if lab.end else lab.vram + 4


def refs_by_func(V: data_map.Version, kind: str, owner: dict[int, str] | None = None,
                 fn_tu: dict[int, str] | None = None) -> dict[int, set[int]]:
    """Function start -> addresses of the `kind` labels it references (with `owner`, only labels
    owned by the function's own TU)."""
    out: dict[int, set[int]] = {}
    for (_, start), insns in V.funcs.items():
        s = set()
        for _, ref in insns:
            lab = V.label_of(ref)
            if lab is not None and lab.kind == kind:
                if owner is None or owner.get(lab.vram) == fn_tu.get(start):
                    s.add(lab.vram)
        out[start] = s
    # a table (vtable) that holds a function, and no other function's table, goes with it
    n_tables = Counter(f for l in V.labels for f in {c[1] for c in l.cells if c})
    for lab in V.labels:
        if lab.kind == kind and not lab.name.startswith("jtbl_"):
            for c in lab.cells:
                if c and c[1] in out and n_tables[c[1]] == 1 and \
                        (owner is None or owner.get(lab.vram) == fn_tu.get(c[1])):
                    out[c[1]].add(lab.vram)
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tus", nargs="*")
    a = ap.parse_args()

    tus = atlas.read_csv(atlas.TUS, atlas.TU_FIELDS)
    targets = a.tus or [r["tu"] for r in tus if r["category"] == "game"]
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    vers = {v: data_map.Version(v) for v in atlas.VERSIONS}
    fn_tu = {(v, int(r[v], 16)): r["tu"] for r in rows if r["kind"] == "func" for v in atlas.VERSIONS if r[v]}
    owner = {v: {int(r[v], 16): r["tu"] for r in rows if r["kind"] in ("rodata", "data") and r[v]}
             for v in atlas.VERSIONS}
    tu_at = {v: {int(r[v], 16): r["tu"] for r in rows if r["kind"] == "func" and r[v]} for v in atlas.VERSIONS}
    ro_refs = {v: refs_by_func(V, "rodata", owner[v], tu_at[v]) for v, V in vers.items()}
    own_us = {v: refs_by_func(vers["us"], v, owner["us"], tu_at["us"]) for v in ("rodata", "data")}
    junk = defaultdict(list)  # tu -> [(section, boundary)]
    for d in sect_junk.read():
        if d["where"] == "inside":
            junk[d["tu"]].append((d["section"], int(d["boundary"], 16)))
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

        def fits(kind, b, i):
            sets = [own_us[kind].get(int(r["us"], 16), set()) for r in funcs]
            left = set().union(*sets[:i])
            right = set().union(*sets[i:])
            return bool(left) and max(left) < b and all(x >= b for x in right)

        verdicts = {}
        for i, r in enumerate(funcs[1:], 1):
            al = all(int(r[v], 16) % ALIGN == 0 for v in atlas.VERSIONS if r[v])
            ro_v, da_v = feasible(ro, i), feasible(da, i)
            if not al:
                verdicts[i] = "no"
            elif ro_v.startswith(("shared", "order", "align")) or da_v.startswith(("shared", "order", "align")):
                verdicts[i] = "ro-no"
            else:
                verdicts[i] = "open+" if "ok" in (ro_v, da_v) else "open"
        jfit = defaultdict(list)  # i -> ["B/n"]
        for kind, b in junk.get(tu, ()):
            ok = [i for i, vd in verdicts.items() if vd in ("open", "open+") and fits(kind, b, i)]
            for i in ok:
                jfit[i].append(f"{b:08X}/{len(ok)}")
                if len(ok) == 1:
                    verdicts[i] = "junk"

        counts = defaultdict(int)
        with (outdir / f"{tu.replace('/', '_')}.tsv").open("w", newline="") as fh:
            w = csv.writer(fh, delimiter="\t", lineterminator="\n")
            w.writerow(["us", "name", "size", *[f"al_{v}" for v in atlas.VERSIONS], "ro", "da", "n_ro", "n_da",
                        "junk", "verdict"])
            for i, r in enumerate(funcs):
                nxt = funcs[i + 1]["us"] if i + 1 < len(funcs) else None
                size = int(nxt, 16) - int(r["us"], 16) if nxt else ""
                n_ro, n_da = len(ro["us"][i] or ()), len(da["us"][i] or ())
                if i == 0:
                    w.writerow([r["us"], r["name"], size, *[""] * len(atlas.VERSIONS), "", "", n_ro, n_da, "", "start"])
                    continue
                al = {v: (int(r[v], 16) % ALIGN == 0) if r[v] else None for v in atlas.VERSIONS}
                ro_v, da_v = feasible(ro, i), feasible(da, i)
                verdict = verdicts[i]
                counts[verdict] += 1
                w.writerow([r["us"], r["name"], size, *["" if al[v] is None else int(al[v]) for v in atlas.VERSIONS],
                            ro_v, da_v, n_ro, n_da, " ".join(jfit.get(i, ())), verdict])
        for k, n in counts.items():
            totals[k] += n
    print(f"{len(targets)} TU(s): " + ", ".join(f"{k} {totals[k]}" for k in ("junk", "open+", "open", "ro-no", "no")))
    return 0


if __name__ == "__main__":
    sys.exit(main())
