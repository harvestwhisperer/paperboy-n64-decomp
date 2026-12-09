#!/usr/bin/env python3
"""Convert the LJAM archive's files: each file's bytes as the game loads them are in assets/jam/
(`make split`); this writes converted files where a standard or readable format exists.

    python3 tools/assets/extract.py [KIND ...|all] [-o DIR] [--list]

Each kind is a module in tools/assets/ that defines `KIND` (its name), `ORDER` (run order),
`DOC` (one line: what it writes) and `extract(out) -> Result`; modules are found automatically
(helpers start with `_` or are listed in HELPERS). Output goes to assets/extract/<kind>/
(gitignored). The archive is the same in every version, so there is no version argument.
Exit status 1 if any file failed to convert; each failure is listed.
Formats: docs/resources.md; outputs: docs/assets.md.
"""
from __future__ import annotations

import argparse
import importlib
import sys
import time
from dataclasses import dataclass, field
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import jamfs  # noqa: E402

HELPERS = {"extract", "rebuild", "jamfs", "ljam", "gol_bin"}


@dataclass
class Result:
    summary: str = ""
    problems: list[str] = field(default_factory=list)


def kinds() -> dict:
    """Every extractor module, by KIND, in ORDER."""
    mods = []
    for p in sorted(HERE.glob("*.py")):
        if p.stem in HELPERS or p.stem.startswith("_"):
            continue
        m = importlib.import_module(p.stem)
        if hasattr(m, "KIND") and hasattr(m, "extract"):
            mods.append(m)
    mods.sort(key=lambda m: (getattr(m, "ORDER", 50), m.KIND))
    return {m.KIND: m for m in mods}


def main() -> int:
    ks = kinds()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("what", nargs="*", metavar="KIND", help=f"{', '.join(ks)} or all (default)")
    ap.add_argument("-o", "--out", type=Path, default=jamfs.EXTRACT_DIR, help="output directory")
    ap.add_argument("--list", action="store_true", help="list the kinds and what each writes")
    a = ap.parse_args()
    if a.list:
        for k, m in ks.items():
            print(f"{k:12} {getattr(m, 'DOC', '')}")
        return 0
    if bad := [k for k in a.what if k not in ks and k != "all"]:
        ap.error(f"unknown kind {', '.join(bad)} (choose from {', '.join(ks)}, all)")
    chosen = list(ks.values()) if not a.what or "all" in a.what else [ks[k] for k in a.what]
    jamfs.ensure()
    problems = 0
    for m in chosen:
        t = time.time()
        r = m.extract(a.out / m.KIND)
        print(f"{m.KIND}: {r.summary} ({time.time() - t:.0f}s)")
        for p in r.problems:
            print(f"  {m.KIND}: {p}")
        problems += len(r.problems)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
