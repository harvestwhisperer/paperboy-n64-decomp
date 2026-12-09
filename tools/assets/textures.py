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

Rebuild (`tools/assets/rebuild.py textures`): each PNG back to its BMP, byte-identical with the
archive's while the pixels and palette are unchanged. Every image is encoded in archive order,
replaying the original tool's block buffer (`_lzss.BlockBuffer`, patched where
`config/jam/bmp_buffer.tsv` says), so an edit to one image can change how later ones would
compress only if their pixels change too. The PNG must keep the file's depth: an indexed PNG
(any bit depth) whose indices fit it, or an RGB(A) PNG whose colours are all in the original
palette. Alpha is ignored: transparency comes from the users' colour keys.
"""
from __future__ import annotations

from pathlib import Path

import _lzss
import _texture as T
import gol_bin
import jamfs
import png  # pypng
from extract import Result

BUFFER_PATCHES = jamfs.ROOT / "config" / "jam" / "bmp_buffer.tsv"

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


def buffer_patches() -> dict:
    """{bmp path: None (clear) or (offset, bytes)} from config/jam/bmp_buffer.tsv."""
    out = {}
    for line in BUFFER_PATCHES.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        f = line.split("\t")
        out[f[0]] = None if f[1] == "clear" else (int(f[1]), bytes.fromhex(f[2]))
    return out


def read_png(path: Path, orig: "T.Bmp") -> list:
    """Palette-index rows of an edited PNG, in the original BMP's palette."""
    w, h, rows, info = png.Reader(filename=str(path)).read()
    if (w, h) != (orig.width, orig.height):
        raise T.BmpError(f"{w}x{h}, the BMP is {orig.width}x{orig.height}")
    rows = [list(r) for r in rows]
    if "palette" in info:
        pal = [tuple(c[:3]) for c in info["palette"]]
        if len(pal) > 1 << orig.bpp and any(v >= 1 << orig.bpp for r in rows for v in r):
            raise T.BmpError(f"indices past {1 << orig.bpp} colours: the BMP is {orig.bpp}-bit")
        pal = (pal + [(0, 0, 0)] * (1 << orig.bpp))[:1 << orig.bpp]
        return rows, pal
    if info.get("greyscale"):
        raise T.BmpError("greyscale PNG: save it indexed or as RGB")
    step = 4 if info.get("alpha") else 3
    index = {}
    for i, c in enumerate(orig.palette):
        index.setdefault(c, i)
    out = []
    for r in rows:
        line = []
        for x in range(0, len(r), step):
            c = tuple(r[x:x + 3])
            if c not in index:
                raise T.BmpError(f"colour {c} is not in the palette (save the PNG indexed)")
            line.append(index[c])
        out.append(line)
    return out, list(orig.palette)


def rebuild(src: Path, out: Path, write: bool) -> Result:
    """Write each `src/GAMEDATA/.../<NAME>.png` back to `out/GAMEDATA/.../<NAME>.BMP` (only files
    whose bytes change); with write=False, report every BMP that would differ."""
    r = Result()
    patches = buffer_patches()
    buf = _lzss.BlockBuffer()
    same = changed = 0
    for path in jamfs.by_ext("BMP"):
        if path in patches:
            p = patches[path]
            if p is None:
                buf.buf[:] = bytes(_lzss.BLOCK)
            else:
                buf.buf[p[0]:p[0] + len(p[1])] = p[1]
        orig = T.read_bmp(jamfs.read(path))
        try:
            rows, pal = read_png(src / f"{path.rpartition('.')[0]}.png", orig)
            data = T.write_bmp(orig.width, orig.height, orig.bpp, pal, rows, buf)
        except (OSError, T.BmpError, png.Error) as e:
            r.problems.append(f"{path}: {e}")
            stream = T.pixel_stream(orig.bpp, orig.rows)  # the replay goes on with the archive's
            for i in range(0, len(stream), _lzss.BLOCK):
                buf.load(stream[i:i + _lzss.BLOCK])
            continue
        dest = out / path
        if dest.exists() and dest.read_bytes() == data:
            same += 1
            continue
        changed += 1
        if write:
            dest.write_bytes(data)
        else:
            r.problems.append(f"{path}: differs from the PNG's rebuild")
    verb = "written" if write else "differ"
    r.summary = f"{same + changed} images: {same} unchanged, {changed} {verb}"
    return r
