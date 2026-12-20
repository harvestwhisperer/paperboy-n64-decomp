"""Every binary token file (GolBinParser; tools/assets/gol_bin.py) as text.

Writes `<archive path>.txt` for each file whose extension is in TOKEN_EXTS: the lossless text
form (`gol_bin.py build` turns it back into the same bytes), keywords named from
tools/assets/keywords/<EXT>.tsv. Each file is checked: decode, text, re-encode must give the
original bytes. Format: docs/resources.md (token files).

Rebuild (`tools/assets/rebuild.py tokens`): an edited `.txt` is encoded back as written (every
encoding choice is in the text: value types, structs, repeats), so all 3,444 round-trip.
"""
from __future__ import annotations

from pathlib import Path

import gol_bin
import jamfs
from extract import Result

KIND = "tokens"
ORDER = 10
DOC = "tokens/GAMEDATA/.../<file>.txt: every token file in the lossless text form"

# extensions of the files GolBinParser reads (docs/resources.md)
TOKEN_EXTS = ("ADB", "BBB", "BDB", "BVB", "CDB", "CEB", "DMB", "EDB", "FDB", "GDB", "HDB", "HLB",
              "IDB", "LDB", "MDB", "OBB", "OCB", "ODB", "PGB", "SCB", "SDB", "SMB", "SPB", "SRB",
              "TDB", "UDB", "WDB")


def _text(path: str) -> str:
    return gol_bin.to_text(gol_bin.decode(jamfs.read(path)), gol_bin.load_keys(jamfs.ext(path)), header=path)


def _extract_file(job: tuple) -> str | None:
    """Writes one file's text; the problem, if any."""
    out, path = job
    try:
        text = _text(path)
        if gol_bin.encode(gol_bin.from_text(text, gol_bin.load_keys(jamfs.ext(path)))) != jamfs.read(path):
            raise gol_bin.DecodeError("text round trip differs")
    except Exception as e:  # noqa: BLE001 - every failure is reported
        return f"{path}: {e}"
    dest = out / f"{path}.txt"
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(text)
    return None


def extract(out: Path) -> Result:
    r = Result()
    paths = jamfs.by_ext(*TOKEN_EXTS)
    r.problems = [p for p in jamfs.parallel(_extract_file, [(out, p) for p in paths]) if p]
    r.summary = f"{len(paths) - len(r.problems)} files"
    return r


def _rebuild_file(job: tuple) -> tuple[str | None, bytes | None]:
    """(problem, bytes) of one file; (None, None) when its text is missing or unedited."""
    src, every, path = job
    f = src / f"{path}.txt"
    if not f.exists():
        return None, None
    text = f.read_text()
    if not every and text == _text(path):
        return None, None
    try:
        return None, gol_bin.encode(gol_bin.from_text(text, gol_bin.load_keys(jamfs.ext(path))))
    except Exception as e:  # noqa: BLE001 - every failure is reported
        return f"{path}: {e}", None


def rebuild(src: Path, every: bool) -> tuple:
    """Token files from `src/GAMEDATA/.../<file>.txt`: those whose text differs from the
    archive file's (every=True: all)."""
    r = Result()
    files = {}
    paths = jamfs.by_ext(*TOKEN_EXTS)
    for path, (problem, data) in zip(paths, jamfs.parallel(_rebuild_file, [(src, every, p) for p in paths])):
        if problem:
            r.problems.append(problem)
        elif data is not None:
            files[path] = data
    r.summary = f"{len(paths)} token files"
    return r, files
