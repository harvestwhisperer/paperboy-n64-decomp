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
    "ADB": ("token", "GolAnimationTable::load"),
    "BBB": ("token", "Bbb_Read"),
    "BDB": ("token", "BspTree::load"),
    "BFX": ("libmus", "MusSoundBank::load"),
    "BIN": ("libmus", "MusSong::load"),
    "BMP": ("image", "GolBmpFile::readHeader"),
    "BVB": ("token", "GolBoundingVolume::load"),
    "CDB": ("token", "GolMovieSet::load"),
    "CEB": ("token", "CinemaScene::load"),
    "DMB": ("token", "Dmb_Read"),
    "EDB": ("token", "Edb_Read"),
    "FDB": ("token", "GolFontTable::load"),
    "GDB": ("token", "GolModelBase::load"),
    "HDB": ("token", "Headline_LoadLists"),
    "HLB": ("token", "Headline_LoadPage"),
    "IDB": ("token", "GolImageDatabase::load"),
    "LDB": ("token", "Ldb_Read"),
    "MBK": ("text", "MusMusicBank::readSongNames (GAMEMSC.MBK only)"),
    "MDB": ("token", "GolMaterialDatabase::load"),
    "OBB": ("token", "Obb_Load"),
    "OCB": ("token", "Ocb_Read"),
    "ODB": ("token", "Odb_Read"),
    "PGB": ("token", "Pgb_Read"),
    "PTR": ("libmus", "MusSoundBank::load, MusAudioDriver::init (GENMIDI)"),
    "SBK": ("text", "(not read)"),
    "SCB": ("token", "Scb_Read"),
    "SDB": ("token", "GolSkeletonBase::readBlock"),
    "SMB": ("token", "SfxSet_ReadSmb"),
    "SPB": ("token", "SfxRegistry_ReadSpb"),
    "SRB": ("token", "SfxBank_ReadSrb"),
    "TDB": ("token", "GolTextureSet::load"),
    "TXT": ("text", "(not read)"),
    "UDB": ("token", "Udb_Read"),
    "WBK": ("libmus", "MusSoundBank::load, MusAudioDriver::init (GENMIDI)"),
    "WDB": ("token", "World::load"),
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
