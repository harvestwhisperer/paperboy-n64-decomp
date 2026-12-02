#!/usr/bin/env python3
"""Per-function evidence sheets for reviewing where a coarse TU should be cut.

    tools/tu_evidence.py [TU ...]     default: every game TU (category `game`)
                                      writes research/tu/review/<seg>_<tu>.txt

Header: the TU's range, its .rodata/.data/.bss pieces (label count and us range), its entries in
the linker-built constructor/destructor lists, and the tables in .data/.rodata that hold pointers
to its functions (vtables, callback tables), with the functions each holds.

One line per function, in us ROM order:
  cut      boundary verdict before this function from research/tu/scan/<tu>.tsv (tools/tu_scan.py):
           `no` (misaligned in some version), `ro-no`, `open`, `open+`, with the .rodata and .data
           feasibility (ok / shared D_x / order / align / -)
  size     us bytes, and the versions the function is absent from
  callers  inside the TU (names) and elsewhere (TU:count, or tbl:<label> for a data table)
  callees  inside the TU (names) and elsewhere (short TU names)
  ro       number of .rodata labels used, and the strings among them
  data     .data/.bss labels used by this TU alone (names), and the number shared with other TUs
  mark     ctor/dtor when the function is in a constructor/destructor list
Needs `make all-versions` and tools/tu_scan.py first.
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

JAL = re.compile(r"\s(?:jal|j)\s+([\w.$]+)\s*$")
INSN = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(.*?)\s*$")
LOCAL = re.compile(r"\.L\w+")
ASCIZ = re.compile(r"\.asciz\s+(\".*\")\s*$")
DLABEL = re.compile(r"^dlabel ([\w.$]+)")
SLOT = re.compile(r"/\* \w+ (\w{8}) \w+ \*/\s+\.word ([\w.$]+)")


def short(tu: str) -> str:
    return tu.rsplit("/", 1)[-1]


def strings(ver: str) -> dict[str, list[str]]:
    """Data label -> the strings in it."""
    out: dict[str, list[str]] = collections.defaultdict(list)
    for f in (ROOT / "asm" / ver / "data").rglob("*.s"):
        cur = None
        for ln in f.read_text(errors="replace").splitlines():
            if m := DLABEL.match(ln):
                cur = m[1]
            elif cur and (m := ASCIZ.search(ln)):
                out[cur].append(m[1][1:-1])
    return out


def ctor_lists(ver: str) -> dict[str, str]:
    """Function -> `ctor`/`dtor` for the first word of every 0x10 slot of the linker-built lists."""
    out = {}
    for f in (ROOT / "asm" / ver / "data" / "link").glob("*.s"):
        mark = "dtor" if "dtor" in f.name else "ctor"
        for ln in f.read_text().splitlines():
            if (m := SLOT.search(ln)) and int(m[1], 16) % 16 == 0 and m[2] != "0x00000000":
                out[m[2]] = mark
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tus", nargs="*")
    ap.add_argument("--outdir", default="research/tu/review")
    a = ap.parse_args()

    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    funcs = [r for r in rows if r["kind"] == "func"]
    tus = {r["tu"]: r for r in atlas.read_csv(atlas.TUS, atlas.TU_FIELDS)}
    targets = a.tus or [t for t, r in tus.items() if r["category"] == "game"]
    tu_of = {r["name"]: r["tu"] for r in funcs}
    lab_tu = {r["name"]: r["tu"] for r in rows if r["kind"] in ("rodata", "data", "bss")}
    strs = strings("us")
    marks = ctor_lists("us")

    us = data_map.Version("us")
    name_at = {int(r["us"], 16): r["name"] for r in funcs if r["us"]}

    # call graph (us): jal/j targets, address-taken function refs in code, and pointers in data
    calls = collections.defaultdict(set)
    body = collections.defaultdict(list)  # function -> instructions, local labels masked
    callers = collections.defaultdict(set)  # callee -> function names, or "tbl:<label>"
    for s in (ROOT / "asm/us").rglob("*.s"):
        if s.relative_to(ROOT / "asm/us").parts[0] == "data":
            continue
        me = None
        for ln in s.read_text(errors="replace").splitlines():
            if ln.startswith("glabel "):
                me = ln.split()[1]
            elif ln.startswith("endlabel "):
                me = None
            if me and (m := INSN.match(ln)):
                body[me].append(LOCAL.sub(".L", m[1]))
            if me and (m := JAL.search(ln)) and m[1] in tu_of and m[1] != me:
                calls[me].add(m[1])
                callers[m[1]].add(me)
    for fv, ins in us.funcs.items():
        me = name_at.get(fv[1])
        for _, t in ins:
            if t and t[1] in name_at and me and name_at[t[1]] != me:
                calls[me].add(name_at[t[1]])
                callers[name_at[t[1]]].add(me)
    tables = collections.defaultdict(list)  # data label -> functions it points to, in order
    for lab in us.labels:
        if lab.kind == "bss" or lab.name.startswith("jtbl_") or lab_tu.get(lab.name, "").startswith("link/"):
            continue  # constructor/destructor lists: only slot heads are entries (`mark` column)
        for t in lab.cells:
            if t and t[1] in name_at:
                callers[name_at[t[1]]].add("tbl:" + lab.name)
                tables[lab.name].append(name_at[t[1]])

    # identical code elsewhere (3+ instructions): e.g. per-object copies of inline functions
    same = collections.defaultdict(list)
    for n, b in body.items():
        if len(b) >= 3:
            same["\n".join(b)].append(n)
    twins = {n: [m for m in ns if m != n] for ns in same.values() if len(ns) > 1 for n in ns}

    # section labels used per function, and the TUs using each
    used = {}
    users = collections.defaultdict(set)
    for fv, ins in us.funcs.items():
        n = name_at.get(fv[1])
        if n:
            used[n] = {lab for _, t in ins if (lab := us.label_of(t)) and lab.kind in ("rodata", "data", "bss")}
            for lab in used[n]:
                users[lab.name].add(tu_of.get(n))

    scan = {}
    for f in (ROOT / "research/tu/scan").glob("*.tsv"):
        for r in csv.DictReader(f.open(), delimiter="\t"):
            scan[r["name"]] = r

    outdir = ROOT / a.outdir
    outdir.mkdir(parents=True, exist_ok=True)
    for tu in targets:
        mine = sorted((r for r in funcs if r["tu"] == tu and r["us"]), key=lambda r: int(r["us"], 16))
        extra = [r["name"] for r in funcs if r["tu"] == tu and not r["us"]]
        names = {r["name"] for r in funcs if r["tu"] == tu}
        end = int(tus[tu]["us"].split("-")[1], 16)
        rom2vram = int(mine[0]["us"], 16) - int(tus[tu]["us"].split("-")[0], 16)
        lines = [f"# {tu}  us rom {tus[tu]['us']}  vram {int(mine[0]['us'], 16):08X}-{end + rom2vram:08X}"
                 f"  {len(names)} functions" + (f"  (not in us: {', '.join(extra)})" if extra else "")]
        for kind in ("rodata", "data", "bss"):
            labs = sorted((l for l in us.labels if l.kind == kind and lab_tu.get(l.name) == tu), key=lambda l: l.vram)
            if labs:
                lines.append(f"# {kind}: {len(labs)} labels {labs[0].vram:08X}-{max(l.end or l.vram for l in labs):08X}")
        for n in sorted(names & marks.keys()):
            lines.append(f"# {marks[n]} list: {n}")
        for lab, fs in sorted(tables.items()):
            if names & set(fs):
                inside = [f for f in fs if f in names]
                outside = collections.Counter(short(tu_of[f]) for f in fs if f not in names)
                lines.append(f"# table {lab} ({lab_tu.get(lab) and short(lab_tu[lab]) or '?'}, {len(fs)} ptrs): "
                             + " ".join(inside)
                             + ("  + elsewhere " + " ".join(f"{k}:{c}" for k, c in sorted(outside.items())) if outside else ""))
        lines.append("# cut | func | us vram | size | absent | callers in TU | callers elsewhere | "
                     "callees in TU | callees elsewhere | ro: n, strings | data/bss: private; shared n | mark")
        for i, r in enumerate(mine):
            n = r["name"]
            s = scan.get(n, {})
            if i == 0:
                cut = "START"
            else:
                cut = s.get("verdict", "?")
                if cut != "no":
                    cut += f" ro:{s.get('ro', '?')} da:{s.get('da', '?')}"
            nxt = int(mine[i + 1]["us"], 16) if i + 1 < len(mine) else end + rom2vram
            absent = ",".join(v for v in atlas.VERSIONS if not r[v]) or "-"
            cin = sorted(c for c in callers[n] if c in names)
            cout = collections.Counter(c if c.startswith("tbl:") else short(tu_of[c])
                                       for c in callers[n] if c not in names)
            ein = sorted(c for c in calls[n] if c in names)
            eout = sorted({short(tu_of[c]) for c in calls[n] if c not in names})
            labs = sorted(used.get(n, ()), key=lambda l: l.vram)
            ro = [l for l in labs if l.kind == "rodata"]
            st = [x[:40] for l in ro for x in strs.get(l.name, ())][:6]
            da = [l for l in labs if l.kind != "rodata"]
            priv = [l.name for l in da if users[l.name] == {tu}]
            shared = len(da) - len(priv)
            lines.append(" | ".join([
                cut, n, r["us"], f"0x{nxt - int(r['us'], 16):X}", absent,
                " ".join(cin) or "-",
                " ".join(f"{k}:{c}" if not k.startswith("tbl:") else k for k, c in sorted(cout.items())) or "-",
                " ".join(ein) or "-", " ".join(eout) or "-",
                f"{len(ro)}" + (": " + " || ".join(st) if st else ""),
                (" ".join(priv) or "-") + (f"; shared {shared}" if shared else ""),
                marks.get(n, "") or "-",
                (f"{len(twins[n])}: " + " ".join(sorted({short(tu_of.get(m, '?')) for m in twins[n]})[:6])
                 if n in twins else "-")]))
        (outdir / f"{tu.removeprefix('src/').replace('/', '_')}.txt").write_text("\n".join(lines) + "\n")
    print(f"wrote {len(targets)} sheet(s) to {outdir.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
