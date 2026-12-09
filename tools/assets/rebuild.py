#!/usr/bin/env python3
"""Build archive files back from their converted forms (the reverse of extract.py): reads
assets/extract/<kind>/ and writes the game's files into assets/jam/, which the build packs.

    python3 tools/assets/rebuild.py [KIND ...|all] [--check [--fresh]] [-i DIR] [-o DIR] [--list]

A kind module that can rebuild defines `rebuild(src, every) -> (Result, {archive path: bytes})`
(src: its assets/extract/<kind>/ directory). Normally (every=False) a kind returns only the
files whose converted form was edited: it compares each converted file with what extract would
write from the archive's current file, so stale or untouched forms never overwrite anything.
The driver writes the files whose bytes change; two kinds giving different bytes for one file
(both forms edited) is an error and neither is written.

`--check` builds every file a kind can (every=True), writes nothing and fails on any file whose
bytes differ from assets/jam/. With `--fresh` it first converts the kinds into a temporary
directory, so it is the round-trip test on its own (`make assets-check`).
Kinds and their rules: docs/assets.md.
"""
from __future__ import annotations

import argparse
import sys
import tempfile
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import jamfs  # noqa: E402
from extract import kinds  # noqa: E402


def rebuilders() -> dict:
    return {k: m for k, m in kinds().items() if hasattr(m, "rebuild")}


def main() -> int:
    ks = rebuilders()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("what", nargs="*", metavar="KIND", help=f"{', '.join(ks)} or all (default)")
    ap.add_argument("-i", "--src", type=Path, default=jamfs.EXTRACT_DIR, help="converted files (extract.py's output)")
    ap.add_argument("-o", "--out", type=Path, default=jamfs.JAM_DIR, help="archive tree to write")
    ap.add_argument("--check", action="store_true", help="build every file; write nothing; fail on any difference")
    ap.add_argument("--fresh", action="store_true", help="with --check: convert into a temporary directory first")
    ap.add_argument("--list", action="store_true", help="list the kinds that rebuild")
    a = ap.parse_args()
    if a.list:
        for k, m in ks.items():
            print(f"{k:12} {getattr(m, 'DOC', '')}")
        return 0
    if bad := [k for k in a.what if k not in ks and k != "all"]:
        ap.error(f"unknown kind {', '.join(bad)} (choose from {', '.join(ks)}, all)")
    if a.fresh and not a.check:
        ap.error("--fresh goes with --check")
    chosen = list(ks.values()) if not a.what or "all" in a.what else [ks[k] for k in a.what]
    jamfs.ensure()
    problems = 0
    tmp = tempfile.TemporaryDirectory(prefix="rebuild-") if a.fresh else None
    built: dict[str, tuple[str, bytes]] = {}
    conflicts = set()
    for m in chosen:
        if tmp:
            r = m.extract(Path(tmp.name) / m.KIND)
            if r.problems:
                print(f"{m.KIND}: conversion failed: {r.problems[0]}")
                problems += 1
                continue
        src = (Path(tmp.name) if tmp else a.src) / m.KIND
        if not src.is_dir():
            print(f"{m.KIND}: {src} is missing; run `tools/assets/extract.py {m.KIND}` first")
            problems += 1
            continue
        t = time.time()
        r, files = m.rebuild(src, a.check)
        same = differ = 0
        for path, data in files.items():
            if path in built and built[path][1] != data:
                if not a.check:
                    print(f"  {m.KIND}: {path}: edited in {built[path][0]} too, with different bytes")
                    conflicts.add(path)
                    problems += 1
            built.setdefault(path, (m.KIND, data))
            dest = a.out / path
            if dest.exists() and dest.read_bytes() == data:
                same += 1
            else:
                differ += 1
                if a.check:
                    r.problems.append(f"{path}: the rebuild differs from the archive's file")
        if a.check:
            print(f"{m.KIND}: {r.summary}; {len(files)} files: {same} identical, {differ} differ "
                  f"({time.time() - t:.0f}s)")
        else:
            print(f"{m.KIND}: {r.summary}; {len(files)} edited: {differ} to write ({time.time() - t:.0f}s)")
        for p in r.problems:
            print(f"  {m.KIND}: {p}")
        problems += len(r.problems)
    if not a.check:
        n = 0
        for path, (_, data) in built.items():
            dest = a.out / path
            if path in conflicts or (dest.exists() and dest.read_bytes() == data):
                continue
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(data)
            n += 1
        print(f"rebuild: {n} files written to {a.out}/")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
