"""Every BMP image in the archive as PNG (the engine's own format; tools/assets/_texture.py).

Writes `textures/GAMEDATA/.../<NAME>.png` for each .BMP: an indexed PNG (4 or 8 bits, the
file's palette with its 8-bit colours), in the file's row order (the picture upright: row 0 at
the top). A BMP that a texture set (TDB), image database (IDB) or font table (FDB) loads with a
colour key gets that colour transparent (tRNS alpha 0 for every palette entry of the key's
colour, as `GolImgFile::mapPalette` does). TDB `Flip` is not applied: the game's surface for a
flipped texture is this picture upside down (`_texture.texture()` gives the surface's order).

`textures/index.tsv`: path, width, height, bits per pixel, palette entries (from the header),
data blocks, LZSS blocks, colour key, transparent palette entries, flip (TDB), and the users
(`TDB:entry`, `IDB:entry`, `FDB:font`).
Readers: GolBmpFile::readHeader / readToSurface (src/main/gol_bmp_file.cpp), lzss_decompress.
"""
from __future__ import annotations

from pathlib import Path

import _texture as T
import gol_bin
import jamfs
from extract import Result

KIND = "textures"
ORDER = 20
DOC = "textures/GAMEDATA/.../<NAME>.png: every BMP as indexed PNG (colour keys as tRNS); index.tsv"


def png_path(bmp: str) -> str:
    """The PNG this kind writes for an archive BMP, relative to assets/extract/."""
    return f"{KIND}/{bmp.rpartition('.')[0]}.png"


def _entries(path: str, flags: dict) -> list:
    """[(name, colour key, flip)] of an IDB or FDB: List [ n ] { Entry "name" { ... } ... }.
    `flags` maps the format's keyword values: "key" (r g b follow), "flip"."""
    toks = list(gol_bin.Reader(jamfs.read(path)))
    out = []
    for i, t in enumerate(toks):
        if t == ("key", 0x27) and toks[i + 1][0] == "str":
            out.append([toks[i + 1][1], None, False])
        elif out and t == ("key", flags.get("key")):
            out[-1][1] = tuple(v for _, v in toks[i + 1:i + 4])
        elif out and t == ("key", flags.get("flip")):
            out[-1][2] = True
    return out


def _other_uses() -> list:
    """(bmp, user, colour key, flip) for the IDB images (GolImageDatabase::load: ColorKey 0x2B,
    Flip 0x28) and the FDB fonts (GolFontTable::load: ColorKey 0x2A; the image is the font's
    name). Both load from the current directory, the file's own (GAME.FDB: GAMEDATA)."""
    out = []
    for ext, flags in (("IDB", {"key": 0x2B, "flip": 0x28}), ("FDB", {"key": 0x2A})):
        for p in jamfs.by_ext(ext):
            d = p.rpartition("/")[0]
            for name, key, flip in _entries(p, flags):
                out.append((jamfs.find(f"{d}/{name[:8]}.BMP"), f"{p}:{name}", key, flip))
    return out


def uses() -> dict:
    """{bmp path: [(user, colour key, flip)]} over the TDBs, IDBs and FDBs."""
    u: dict = {}
    for p in jamfs.by_ext("TDB"):
        for t in T._tdb(p):
            b = T.texture_bmp(t)
            if b:
                u.setdefault(b, []).append((f"{p}:{t.name}", t.color_key, t.flip))
    for b, user, key, flip in _other_uses():
        if b:
            u.setdefault(b, []).append((user, key, flip))
    return u


def extract(out: Path) -> Result:
    r = Result()
    users = uses()
    rows = ["path\twidth\theight\tbpp\tpalette\tblocks\tlzss\tcolor_key\ttransparent\tflip\tusers"]
    n = 0
    for path in jamfs.by_ext("BMP"):
        try:
            bmp = T.load_bmp(path)
        except Exception as e:  # noqa: BLE001 - every failure is reported
            r.problems.append(f"{path}: {e}")
            continue
        us = users.get(path, [])
        keys = {k for _, k, _ in us}
        if len(keys) > 1:
            r.problems.append(f"{path}: users disagree on the colour key: {sorted(map(str, keys))}")
        key = next(iter(keys)) if len(keys) == 1 else None
        img = bmp.texture(False, key)
        img.write_png(out / f"{path.rpartition('.')[0]}.png")
        flips = {f for _, _, f in us}
        trans = [i for i, a in enumerate(img.alpha or []) if a == 0]
        rows.append("\t".join(map(str, [
            path, bmp.width, bmp.height, bmp.bpp, bmp.colors,
            bmp.blocks, bmp.packed, " ".join(map(str, key)) if key else "",
            " ".join(map(str, trans)), "/".join(sorted("flip" if f else "-" for f in flips)),
            " ".join(u for u, _, _ in us)])))
        n += 1
    (out / "index.tsv").write_text("\n".join(rows) + "\n")
    unused = sum(1 for p in jamfs.by_ext("BMP") if p not in users)
    r.summary = f"{n} images ({unused} loaded by no TDB/IDB/FDB: by code or unused)"
    return r
