"""Every binary token file (GolBinParser; tools/assets/gol_bin.py) as text.

Writes `<archive path>.txt` for each file whose extension is in TOKEN_EXTS: the lossless text
form (`gol_bin.py build` turns it back into the same bytes), keywords named from
tools/assets/keywords/<EXT>.tsv. Each file is checked: decode, text, re-encode must give the
original bytes. Format: docs/resources.md (token files).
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


def extract(out: Path) -> Result:
    r = Result()
    names = {}
    n = 0
    for path in jamfs.by_ext(*TOKEN_EXTS):
        data = jamfs.read(path)
        ext = jamfs.ext(path)
        keys = names.setdefault(ext, gol_bin.load_keys(ext))
        try:
            ev = gol_bin.decode(data)
            text = gol_bin.to_text(ev, keys, header=path)
            if gol_bin.encode(gol_bin.from_text(text, keys)) != data:
                raise gol_bin.DecodeError("text round trip differs")
        except Exception as e:  # noqa: BLE001 - every failure is reported
            r.problems.append(f"{path}: {e}")
            continue
        dest = out / f"{path}.txt"
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(text)
        n += 1
    r.summary = f"{n} files"
    return r
