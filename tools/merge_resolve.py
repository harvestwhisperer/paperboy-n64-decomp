#!/usr/bin/env python3
"""Resolve the conflicts a worker branch's merge leaves in the files every worker touches.

    tools/merge_resolve.py csv FILE...     atlas/symbols.csv, atlas/tus.csv, research/nonmatching/tiers.csv
    tools/merge_resolve.py yaml FILE...    config/<ver>/splat.<ver>.yaml piece lines
    tools/merge_resolve.py audit           before committing the merge: every atlas row either side
                                           changed must be in the result (lists what is not)
    tools/merge_resolve.py header FILE... [--theirs]
                                           src/<seg>/<tu>.h declarations (--theirs: the branch's
                                           lines win, for a TU the branch owns)

Run during a conflicted `git merge` (it reads the index's base/ours/theirs stages).
- csv: each conflict hunk becomes the union of both sides' rows, keyed by the first column; a
  row both sides have keeps the side that changed it since the merge base (HEAD's if both did,
  printed for review); a row one side deleted or renamed and the other left as in the base is
  dropped. symbols.csv is re-sorted (`atlas.sort_key`).
- yaml: each hunk becomes the union of its piece lines keyed by ROM offset; a compiled (`.rodata`,
  `.data`, ...) or binary (`...bin`) piece wins over a plain asm piece at the same offset.
- header: rebuilt from both sides: guard, union of includes, forward declarations and
  declarations (one per name), in one `extern "C"` block.
Then: `atlas.py gen`, `atlas.py lint`, `tools/sect_split.py`, `make all-versions`. Generated
files (`symbol_addrs.txt`, `const_syms.ld`) are not resolved here: regenerate them.
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def stage(path: str, n: int) -> str:
    r = subprocess.run(["git", "show", f":{n}:{path}"], cwd=ROOT, capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else ""


def hunks(text: str):
    """Yield ('text', lines) and ('conflict', ours, theirs) pieces."""
    out, ours, theirs, state = [], [], [], None
    for ln in text.splitlines():
        if ln.startswith("<<<<<<<"):
            if out:
                yield ("text", out)
            out, ours, theirs, state = [], [], [], "o"
        elif ln.startswith("=======") and state == "o":
            state = "t"
        elif ln.startswith(">>>>>>>") and state == "t":
            yield ("conflict", ours, theirs)
            state = None
        elif state == "o":
            ours.append(ln)
        elif state == "t":
            theirs.append(ln)
        else:
            out.append(ln)
    if out:
        yield ("text", out)


def resolve_csv(path: str) -> None:
    base = {ln.split(",")[0]: ln for ln in stage(path, 1).splitlines()}
    ours = {ln.split(",")[0] for ln in stage(path, 2).splitlines()}
    theirs = {ln.split(",")[0] for ln in stage(path, 3).splitlines()}
    lines = []
    for h in hunks((ROOT / path).read_text()):
        if h[0] == "text":
            lines += h[1]
            continue
        rows: dict[str, str] = {}
        for r in h[1]:
            k = r.split(",")[0]
            if not (k not in theirs and base.get(k) == r):  # theirs deleted (or renamed) it
                rows[k] = r
        for r in h[2]:
            k = r.split(",")[0]
            if k not in ours and base.get(k) == r:  # ours deleted (or renamed) it
                continue
            if k not in rows:
                rows[k] = r
            elif rows[k] != r:
                if rows[k] == base.get(k):
                    rows[k] = r
                elif r != base.get(k):
                    print(f"{path}: {k}: both sides changed it; kept HEAD's\n  HEAD:   {rows[k]}\n  THEIRS: {r}")
        lines += rows.values()
    (ROOT / path).write_text("\n".join(lines) + "\n")
    if path.endswith("symbols.csv"):
        sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/atlas")]
        import atlas  # noqa: PLC0415
        rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
        atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, sorted(rows, key=atlas.sort_key))


PIECE = re.compile(r"\s*- \[(0x[0-9A-Fa-f]+),\s*([\w.]+)")


def resolve_yaml(path: str) -> None:
    def strong(line: str) -> bool:
        t = PIECE.match(line)[2]
        return t.startswith(".") or t.endswith("bin")

    lines = []
    for h in hunks((ROOT / path).read_text()):
        if h[0] == "text":
            lines += h[1]
            continue
        pick: dict[int, str] = {}
        for ln in h[1] + h[2]:
            m = PIECE.match(ln)
            if not m:
                sys.exit(f"{path}: not a piece line in a conflict: {ln!r}")
            off = int(m[1], 16)
            if off not in pick or (strong(ln) and not strong(pick[off])):
                pick[off] = ln
        lines += [pick[o] for o in sorted(pick)]
    (ROOT / path).write_text("\n".join(lines) + "\n")


SKIP = re.compile(r'^\s*(#ifndef|#define|#endif|#ifdef\s+(__cplusplus|_LANGUAGE_C_PLUS_PLUS)|#if\s+defined\(__cplusplus\)'
                  r'|extern\s+"C"\s*\{|\}\s*$)')


def parse_header(text: str):
    inc, fwd, decls, pending = [], [], [], []
    for ln in text.splitlines():
        s = ln.strip()
        if not s or SKIP.match(s):
            pending = [] if s and not s.startswith("#define") else pending
            continue
        if s.startswith("#include"):
            inc.append(s)
        elif re.fullmatch(r"(class|struct)\s+\w+;", s):
            fwd.append(s)
        elif s.startswith(("//", "/*", "*")):
            pending.append(s)
        else:
            m = re.search(r"(\w+)\s*\(", s) if "(" in s.split("[")[0] else \
                re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=|;)", s)
            decls.append((m[1] if m else s, pending + [s]))
            pending = []
    return inc, fwd, decls


def resolve_header(path: str, theirs_first: bool) -> None:
    ours, theirs = stage(path, 2), stage(path, 3)
    first, second = (theirs, ours) if theirs_first else (ours, theirs)
    guard = re.search(r"#ifndef (\w+)", ours or theirs)[1]
    i1, f1, d1 = parse_header(first)
    i2, f2, d2 = parse_header(second)
    seen, decls = set(), []
    for name, lines in d1 + d2:
        if name not in seen:
            seen.add(name)
            decls += lines
    out = [f"#ifndef {guard}", f"#define {guard}", ""] + list(dict.fromkeys(i1 + i2)) + [""]
    fwd = list(dict.fromkeys(f1 + f2))
    if fwd:
        out += fwd + [""]
    out += ["#ifdef __cplusplus", 'extern "C" {', "#endif"] + decls + ["#ifdef __cplusplus", "}", "#endif", "", "#endif"]
    (ROOT / path).write_text("\n".join(out) + "\n")


def audit() -> int:
    def rows(ref: str, f: str) -> dict[str, str]:
        r = subprocess.run(["git", "show", f"{ref}:{f}"], cwd=ROOT, capture_output=True, text=True)
        return {ln.split(",")[0]: ln for ln in r.stdout.splitlines()}

    base = subprocess.run(["git", "merge-base", "HEAD", "MERGE_HEAD"], cwd=ROOT, capture_output=True,
                          text=True).stdout.strip()
    bad = 0
    for f in ("atlas/symbols.csv", "atlas/tus.csv"):
        b, h, t = rows(base, f), rows("HEAD", f), rows("MERGE_HEAD", f)
        cur = {ln.split(",")[0]: ln for ln in (ROOT / f).read_text().splitlines()}
        for k in sorted(set(b) | set(h) | set(t)):
            hc, tc = h.get(k) != b.get(k), t.get(k) != b.get(k)
            if hc and tc and h.get(k) != t.get(k):
                print(f"{f}: {k}: changed on both sides, now {cur.get(k)!r}")
                continue
            want = h.get(k) if hc else t.get(k) if tc else b.get(k)
            if cur.get(k) != want:
                bad += 1
                print(f"{f}: {k}: expected {want!r}, have {cur.get(k)!r}")
    print(f"audit: {bad} row(s) lost or changed")
    return 1 if bad else 0


def main() -> int:
    if sys.argv[1:2] == ["audit"]:
        return audit()
    if len(sys.argv) < 3 or sys.argv[1] not in ("csv", "yaml", "header"):
        print(__doc__)
        return 2
    mode, files = sys.argv[1], [f for f in sys.argv[2:] if not f.startswith("--")]
    for f in files:
        {"csv": resolve_csv, "yaml": resolve_yaml}.get(mode, lambda p: resolve_header(p, "--theirs" in sys.argv))(f)
        print(f"resolved {f}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
