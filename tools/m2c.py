#!/usr/bin/env python3
"""Run m2c on a function of this game, with the generated C context and its TU's rodata.

    tools/m2c.py FUNC [FUNC ...] [-v us] [--ctx build/m2c/ctx.c] [-- M2C OPTIONS]

FUNC is an atlas name (`func_800FAB20`) or `TU:FUNC`. The asm is splat's
`asm/<ver>/nonmatchings/<tu>/<func>.s`; the TU's `.rodata` asm (its float literals, jump tables
and strings) goes along, and the context comes from `tools/m2c_ctx.py` (rebuilt when missing or
older than a header or the atlas). Output is m2c's draft: a starting point, not finished C.
"""
from __future__ import annotations

import os
import argparse
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402

M2C_DIR = Path(os.environ.get("M2C") or ROOT / "external/m2c")  # github.com/matt-kempster/m2c
M2C = M2C_DIR / "m2c.py"


def stale(ctx: Path) -> bool:
    if not ctx.exists():
        return True
    t = ctx.stat().st_mtime
    deps = list((ROOT / "include").rglob("*.h")) + list((ROOT / "src").rglob("*.h")) + [atlas.SYMBOLS]
    return any(p.stat().st_mtime > t for p in deps)


def main() -> int:
    argv = sys.argv[1:]
    extra = []
    if "--" in argv:
        i = argv.index("--")
        argv, extra = argv[:i], argv[i + 1:]
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("funcs", nargs="+")
    ap.add_argument("-v", "--version", default="us")
    ap.add_argument("--ctx", type=Path, default=ROOT / "build/m2c/ctx.c")
    a = ap.parse_args(argv)
    if stale(a.ctx):
        subprocess.run([sys.executable, str(ROOT / "tools/m2c_ctx.py"), "-o", str(a.ctx)], check=True)
    rows = {r["name"]: r for r in atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)}
    rc = 0
    for f in a.funcs:
        tu, _, name = f.rpartition(":")
        tu = tu or rows.get(name, {}).get("tu", "")
        asm = ROOT / "asm" / a.version / "nonmatchings" / tu / f"{name}.s"
        if not tu or not asm.exists():
            print(f"m2c: no asm for {f} (tu {tu or '?'}; is it still INCLUDE_ASM? run make split)", file=sys.stderr)
            rc = 1
            continue
        files = [str(asm)]
        rod = ROOT / "asm" / a.version / "data" / f"{tu}.rodata.s"
        if rod.exists():
            files.append(str(rod))
        files += [str(p) for p in sorted(asm.parent.glob("*.s")) if p.name.startswith(("D_", "jtbl_"))]
        r = subprocess.run([sys.executable, str(M2C), "-t", "mips-gcc-c", "--context", str(a.ctx),
                            "-f", name, *extra, *files], cwd=ROOT)
        rc |= r.returncode
    return rc


if __name__ == "__main__":
    sys.exit(main())
