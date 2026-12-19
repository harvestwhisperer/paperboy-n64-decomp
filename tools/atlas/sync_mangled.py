#!/usr/bin/env python3
"""Rename atlas functions whose C++ signature (so mangled name) changed in the source.

    tools/atlas/sync_mangled.py "why" [--map MAP.tsv] [--apply] [TU ...]

Run after changing parameter types, with the objects compiled (`make -k build-us`; the link may
fail on the old names). A TU's object has its functions in ROM order, as the atlas has: each TU's
two lists are compared, and where only the argument part of the mangled name differs the atlas row
takes the compiler's name (`atlas.py rename`, journaled). With --map, the `Class old new why` rows
that tools/field_rename.py applied count as the same method, and a row `- Class_Verb Class::verb why`
is a free function that became a method. Anything else that differs is listed.
"""
from __future__ import annotations

import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402


def stem(name: str) -> str:
    """Method and class of a mangled name (`f__6Player`), or a free function's name."""
    m = re.match(r"(.*?__)(\d+)(\w+)", name)
    if m:
        return m[1] + m[3][:int(m[2])]
    return re.sub(r"__F\w*$", "", name)


def main() -> int:
    args = [a for a in sys.argv[1:] if a != "--apply"]
    renamed = {}
    if "--map" in args:
        i = args.index("--map")
        for line in open(args[i + 1]):
            f = line.rstrip("\n").split("\t")
            if len(f) > 2 and f[0] == "-":  # a free function made a method: `-  Class_Verb  Class::verb  why`
                cls, _, meth = f[2].partition("::")
                renamed[f[1]] = (f"{meth}__{cls}", f[3] if len(f) > 3 else "")
            elif len(f) > 2 and line[0] != "#":
                renamed[f"{f[1]}__{f[0]}"] = (f"{f[2]}__{f[0]}", f[3] if len(f) > 3 else "")
        del args[i:i + 2]
    if not args:
        print(__doc__)
        return 1
    why, only = args[0], set(args[1:])
    tus = defaultdict(list)
    for r in atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS):
        if r["kind"] == "func" and r["tu"].startswith("src/") and r["us"]:
            tus[r["tu"]].append((int(r["us"], 16), r["name"], r["status"] if r["scope"] != "static" else "skip"))
    items, bad = [], 0
    for tu, rows in sorted(tus.items()):
        obj = ROOT / f"build/us/{tu}.o"
        if (only and tu not in only) or not obj.exists():
            continue
        out = subprocess.run(["mips-linux-gnu-readelf", "-sW", str(obj)], capture_output=True, text=True).stdout
        syms = [l.split() for l in out.splitlines() if " FUNC " in l and " UND " not in l]
        have = [s[7] for s in sorted(syms, key=lambda s: int(s[1], 16))]
        want = [n for _, n, _ in sorted(rows)]
        if have == want:
            continue
        if len(have) != len(want):
            print(f"{tu}: {len(have)} functions in the object, {len(want)} in the atlas")
            bad += 1
            continue
        for h, w, st in zip(have, want, [s for _, _, s in sorted(rows)]):
            if h == w or st == "skip" or stem(w).startswith(h + "__"):
                continue
            new, note = renamed.get(stem(w), ("", ""))
            if new == stem(h):
                print(f"{tu}: {w} -> {h}")
                items.append((w, h, "tentative" if st == "auto" else st, note or why))
            elif stem(h) == stem(w) or w.startswith("func_"):
                print(f"{tu}: {w} -> {h}")
                items.append((w, h, "tentative" if st == "auto" else st, why))
            else:
                print(f"{tu}: {w} != {h}")
                bad += 1
    print(f"{len(items)} to rename, {bad} other difference(s)")
    if items and "--apply" in sys.argv:
        return atlas.cmd_rename(items)
    return bad > 0


if __name__ == "__main__":
    sys.exit(main())
