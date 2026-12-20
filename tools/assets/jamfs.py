"""Access to the LJAM archive's files for the asset tools.

The archive is byte-identical in every version (docs/versions.md), so the tools read the tree
`make split` extracts (assets/jam/, `ljam.py extract`); `ensure()` extracts it from splat's
`assets/us/jam.bin` when it is missing. Paths are the archive's own (`GAMEDATA/UI/ETEXT.GDB`,
upper case); `find` looks a name up the way the game does (case-insensitive, `\\` or `/`).
"""
from __future__ import annotations

import os
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
JAM_DIR = ROOT / "assets" / "jam"
EXTRACT_DIR = ROOT / "assets" / "extract"
LAYOUT = ROOT / "config" / "jam" / "layout.tsv"


def ensure() -> Path:
    if not (JAM_DIR / "GAMEDATA").is_dir():
        src = ROOT / "assets" / "us" / "jam.bin"
        if not src.exists():
            sys.exit(f"error: {JAM_DIR} and {src} are missing; run `make split`")
        subprocess.run([sys.executable, str(ROOT / "tools/assets/ljam.py"), "extract", str(src), str(JAM_DIR)],
                       check=True)
    return JAM_DIR


@lru_cache(maxsize=None)
def files() -> tuple[str, ...]:
    """Every file path in the archive, in layout (tree) order."""
    out = []
    cur = ""
    for line in LAYOUT.read_text().splitlines():
        f = line.split("\t")
        if f[0] == "dir":
            cur = f[1] if len(f) > 1 else ""
        elif f[0] == "file":
            out.append(f"{cur}/{f[1]}" if cur else f[1])
    return tuple(out)


def by_ext(*exts: str) -> list[str]:
    want = {e.upper().lstrip(".") for e in exts}
    return [p for p in files() if p.rpartition(".")[2] in want]


@lru_cache(maxsize=None)
def _index() -> dict[str, str]:
    return {p.upper(): p for p in files()}


def find(name: str, base: str = "GAMEDATA") -> str | None:
    """The archive path of `name` (relative to `base` unless it starts with GAMEDATA)."""
    n = name.replace("\\", "/").strip("/").upper()
    for cand in (n, f"{base.upper()}/{n}"):
        if cand in _index():
            return _index()[cand]
    return None


def read(path: str) -> bytes:
    return (ensure() / path).read_bytes()


def ext(path: str) -> str:
    return path.rpartition(".")[2].upper()


def parallel(fn, jobs: list, workers: int = 8):
    """fn(job) for every job, in order, over processes (at most half the machine's cores)."""
    workers = min(workers, max(1, (os.cpu_count() or 2) // 2), len(jobs) or 1)
    if workers == 1:
        yield from map(fn, jobs)
        return
    with ProcessPoolExecutor(workers) as pool:
        yield from pool.map(fn, jobs, chunksize=max(1, len(jobs) // (workers * 8)))
