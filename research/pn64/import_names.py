#!/usr/bin/env python3
"""Rename map from paperboy-n64's symbols: research/pn64/renames.tsv (for `atlas.py rename --map`).

    research/pn64/import_names.py

Imports, for the classes in research/pn64/classes.tsv: vtables, constructors, destructors and
methods with real names (Lego Racers or behaviour names; not `vfuncN`/`virtN`/`func_<vram>`/`unkN`
slot or address placeholders), as GCC 2.x mangled names with this project's class names in place
of paperboy-n64's (`_vt.6GolApp`, `__12Unk_80002B30`, `readAt__9GolStreamUlPvUlPl`). Also
`__pure_virtual`, the compiler runtime's pure-virtual handler that abstract vtables point to.
A row is imported only where the atlas has a placeholder at that address. Status: tentative for
Racers/behaviour classes and named methods; empty for an `Unk_` class's vtable, constructor and
destructor (`atlas.py rename` keeps those `auto`).
"""
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PN = ROOT / "external/paperboy-n64"  # a clone of github.com/marijnvdwerf/paperboy-n64
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402
import gen_c  # noqa: E402

PLACEHOLDER = re.compile(r"^(vfunc\d+|virt\d+|func_[0-9A-Fa-f]{8}|unk\w*|sub_\w+)$")
CLASSREF = re.compile(r"(\d+)([A-Za-z_]\w*)")


def translate(name: str, cmap: dict[str, str]) -> str:
    """Replace every length-prefixed class name in a mangled name by this project's name."""
    out, i = [], 0
    while i < len(name):
        m = CLASSREF.match(name, i)
        if m and (i == 0 or not name[i - 1].isdigit()):
            n = int(m[1])
            ident = m[2][:n]
            if len(m[2]) < n and m[2] in cmap:  # paperboy-n64's `_vt.6Bilby`: a wrong length
                ident, n = m[2], len(m[2])
            if len(m[2]) >= n and ident in cmap:
                new = cmap[ident]
                out.append(f"{len(new)}{new}")
                i = m.start(2) + n
                continue
        out.append(name[i])
        i += 1
    return "".join(out)


def main() -> int:
    classes = list(csv.DictReader((ROOT / "research/pn64/classes.tsv").open(), delimiter="\t"))
    cmap = {c["pn64"]: c["ours"] for c in classes if c["ours"] != "?"}
    racers = {c["ours"] for c in classes if c["kind"] in ("racers", "behaviour")}
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    at = {}
    for r in rows:
        if r["us"]:
            at.setdefault(int(r["us"], 16), []).append(r)
    out, skipped = [], []
    for ln in (PN / "symbol_addrs.txt").read_text().splitlines():
        m = re.match(r"\s*([^\s=]+)\s*=\s*0x([0-9A-Fa-f]+)", ln)
        if not m:
            continue
        name, addr = m[1], int(m[2], 16)
        src = gen_c.source_name(name)
        if name == "__pure_virtual":
            new, cls = name, None
        elif not src or "::" not in src:
            continue
        else:
            cls = src[:-2] if src.endswith("::") else src.rpartition("::")[0]
            meth = "" if src.endswith("::") else src.rpartition("::")[2]
            if cls.split("::")[0] not in cmap:
                skipped.append(f"{name}: class not mapped")
                continue
            if meth and not meth.startswith("~") and meth != cls.split("::")[-1] and PLACEHOLDER.match(meth):
                continue  # slot/address placeholder: keeps func_<vram> through an asm label
            new = translate(name, cmap)
        kind = "rodata" if name.startswith("_vt.") else "func"
        cands = [r for r in at.get(addr, []) if r["kind"] == kind]
        if not cands:
            skipped.append(f"{name}: no {kind} row at {addr:08X}")
            continue
        r = cands[0]
        if r["name"] == new:
            continue
        if r["status"] != "auto":
            skipped.append(f"{name}: {r['name']} at {addr:08X} is {r['status']}")
            continue
        ours = cls and cmap[cls.split("::")[0]]
        method = cls is not None and kind == "func" and not name.startswith(("_._", "__"))
        status = "named" if cls is None else ("tentative" if ours in racers or method else "")
        why = ("GCC runtime pure-virtual handler (abstract vtable slots)" if cls is None else
               f"paperboy-n64 {name}" + (" (Lego Racers class name)" if status == "tentative" else ""))
        out.append((r["name"], new, status, why))
    # vtables from the class map (paperboy-n64 does not name every one)
    for c in classes:
        if not c["vtable"] or c["ours"] == "?":
            continue
        new = f"_vt.{len(c['ours'])}{c['ours']}"
        r = next((r for r in at.get(int(c["vtable"], 16), []) if r["kind"] == "rodata"), None)
        if r is None or r["name"] == new or any(o[1] == new for o in out):
            continue
        if r["status"] != "auto":
            skipped.append(f"{new}: {r['name']} is {r['status']}")
            continue
        out.append((r["name"], new, "tentative" if c["ours"] in racers else "", "vtable of the class (research/pn64/classes.tsv)"))
    names = [n for _, n, _, _ in out]
    dup = {n for n in names if names.count(n) > 1}
    if dup:
        print("duplicate new names:", sorted(dup))
        out = [o for o in out if o[1] not in dup]
    with (ROOT / "research/pn64/renames.tsv").open("w") as fh:
        for o in out:
            fh.write("\t".join(o) + "\n")
    print(f"{len(out)} renames -> research/pn64/renames.tsv; {len(skipped)} skipped")
    for s in skipped:
        print("  " + s)
    return 0


if __name__ == "__main__":
    sys.exit(main())
