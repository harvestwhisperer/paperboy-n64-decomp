"""The archive's file index: every entry with its offset, size, kind and the code that reads it.

Writes `files/index.tsv` (path, offset, size, shared-with, extension, format) from the archive
and the format table FORMATS (docs/resources.md has the evidence).
"""
from __future__ import annotations

from pathlib import Path

import jamfs
import ljam
from extract import Result

KIND = "files"
ORDER = 0
DOC = "files/index.tsv: every archive entry with offset, size, shared block and format"

# extension -> (format, reader); kept in step with docs/resources.md
FORMATS = {
    "ADB": ("token", "GolAnimationTable (.adb)"),
    "BBB": ("token", "Bbb_Read"),
    "BDB": ("token", "BspTree (.bdb)"),
    "BFX": ("libmus", "MusSoundBank (.bfx)"),
    "BIN": ("libmus", "MusSong (.bin)"),
    "BMP": ("image", "GolBmpFile (.bmp)"),
    "BVB": ("token", "GolBoundingVolume (.bvb)"),
    "CDB": ("token", "CinemaState (PBOY.CDB/PGRL.CDB)"),
    "CEB": ("token", "CinemaScene (.ceb)"),
    "DMB": ("token", "Dmb_Read"),
    "EDB": ("token", "Edb_Read (Master.EDB)"),
    "FDB": ("token", "GolFontTable (.fdb)"),
    "GDB": ("token", "GolModelBase (.gdb)"),
    "HDB": ("token", "HeadlineDb (headline.hdb)"),
    "HLB": ("token", "HeadlineDb lists (HEADLINE.HLB/GENERAL.HLB)"),
    "IDB": ("token", "GolImageDatabase (.idb)"),
    "LDB": ("token", "Ldb_Read"),
    "MBK": ("text", "MusMusicBank (.mbk)"),
    "MDB": ("token", "GolMaterialDatabase (.mdb)"),
    "OBB": ("token", "ObbParser (.OBB)"),
    "OCB": ("token", "Ocb_Read"),
    "ODB": ("token", "Odb_Read"),
    "PGB": ("token", "GroundTable (pgb_scb_reader)"),
    "PTR": ("libmus", "MusSoundBank (.ptr)"),
    "SBK": ("text", "MusSoundBank (.sbk)"),
    "SCB": ("token", "Route (pgb_scb_reader)"),
    "SDB": ("token", "GolSkeletonBase (.sdb)"),
    "SMB": ("token", "SfxSet_ReadSmb"),
    "SPB": ("token", "SfxRegistry_ReadSpb"),
    "SRB": ("token", "SfxBank_ReadSrb"),
    "TDB": ("token", "GolTextureSet (.tdb)"),
    "TXT": ("text", ""),
    "UDB": ("token", "Udb_Read"),
    "WBK": ("libmus", "MusSoundBank (.wbk)"),
    "WDB": ("token", "World/MovieSet (.wdb)"),
}


def extract(out: Path) -> Result:
    r = Result()
    data = (jamfs.ROOT / "assets" / "us" / "jam.bin").read_bytes()
    root, _ = ljam.parse(data)
    first = {}
    rows = ["path\toffset\tsize\tshared_with\text\tformat\treader"]
    for path, off, size in ljam.entries(root):
        e = jamfs.ext(path)
        fmt, reader = FORMATS.get(e, ("?", ""))
        if e not in FORMATS:
            r.problems.append(f"{path}: unknown extension")
        shared = first.setdefault((off, size), path)
        rows.append(f"{path}\t{off:#08x}\t{size}\t{'' if shared == path else shared}\t{e}\t{fmt}\t{reader}")
    out.mkdir(parents=True, exist_ok=True)
    (out / "index.tsv").write_text("\n".join(rows) + "\n")
    r.summary = f"{len(rows) - 1} entries"
    return r
