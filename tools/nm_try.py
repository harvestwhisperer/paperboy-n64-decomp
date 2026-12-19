#!/usr/bin/env python3
"""Compare variants of a source file with the ROM: which wording of a draft is closest.

    tools/nm_try.py [-v us] [-j 4] [-d] src/<seg>/<tu>.cpp FUNC[,FUNC...] VARIANT.cpp ...

Each VARIANT is a whole copy of the source, anywhere; it is compiled with -DNON_MATCHING and the flags of
the source it stands for. Prints `diff shape` (tools/nm_rank.py) per function and variant, best first;
-d adds the aligned diff of the best one. Needs a matching build (make VERSION=<ver>).
"""
from __future__ import annotations

import argparse
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import compare_func as cf  # noqa: E402
import nm_rank  # noqa: E402


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-v", "--version", default="us", choices=list(cf.BASEROMS))
    ap.add_argument("-j", "--jobs", type=int, default=4)
    ap.add_argument("-d", "--show", action="store_true")
    ap.add_argument("src")
    ap.add_argument("funcs")
    ap.add_argument("variants", nargs="+", type=Path)
    a = ap.parse_args()
    rom, funcs = nm_rank.Rom(a.version), a.funcs.split(",")
    opt = "-O3" if a.src in cf.make_var("print-o3-srcs", a.version) else "-O2"

    def one(kv: tuple[int, Path]):
        k, v = kv
        d = Path(tmp) / str(k)
        d.mkdir()
        try:
            cf.preprocess(v, a.version, d / "in.i", ["NON_MATCHING"])
            obj = cf.compile_obj("sn281", "modern", [opt], d / "in.i", d, cxx=v.suffix == ".cpp")
            return v, [nm_rank.compare_obj(obj, f, rom) for f in funcs]
        except (SystemExit, KeyError) as e:
            return v, f"ERROR {e}"[:600]

    with tempfile.TemporaryDirectory(prefix="nmtry_", dir=cf.ROOT / "build") as tmp:
        with ThreadPoolExecutor(a.jobs) as ex:
            res = list(ex.map(one, enumerate(a.variants)))
    good = sorted((r for r in res if not isinstance(r[1], str)), key=lambda r: sum(x["diff"] for x in r[1]))
    for v, rs in good:
        print("  ".join(f"{x['diff']:>4} {x['shape']:>4}" for x in rs), v.name)
    for v, e in (r for r in res if isinstance(r[1], str)):
        print(v.name, e)
    if a.show and good:
        for f, r in zip(funcs, good[0][1]):
            print(f"\n== {f} {good[0][0].name}  (draft | ROM)")
            for k, (m, x, y) in enumerate(r["rows"]):
                print(f"{m} {k:4d} {x:<44} | {y}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
