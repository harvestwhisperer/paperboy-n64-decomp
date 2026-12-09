"""The engine's .BMP images and the texture sets (.TDB) and material databases (.MDB) that use
them: decoding to palette indices / RGBA, and writing PNG. Used by the image kinds and by the
model converters.

The archive's BMPs are not Windows bitmaps (`GolBmpFile::readHeader`, src/main/gol_bmp_file.cpp,
also reads 'BM' files, but none are in the archive). Layout, little-endian:

    u8   depth byte: bits 2-5 the bits per pixel (4 or 8 in the archive), bit 7 = no palette
    u8   palette entries - 1 (ignored at depth > 8 or with bit 7)
    u16  width, u16 height
    n*3  palette, B G R per entry (the reader sets alpha 255)
    blocks until width*height pixels are read: u16 size, u16 stored size, then `stored` bytes;
         stored < size: LZSS (tools/assets/_lzss.py, `lzss_decompress` in src/main/lzss.cpp),
         else raw. Blocks hold 1000 bytes of rows (the last one the rest).

The decompressed stream is the rows, (width*bpp + bpp) / 8 bytes each (4 bpp: (width+1)/2,
the high nibble first: `GolImgFile::remapRowIdx4`), row 0 first. Rows are not padded to 4 bytes;
blocks may split a row (`GolBmpFile::readToSurface` carries the rest over).

How a texture set uses an image (`GolTextureSet::load`/`loadImages`, `GolTexture::loadImage`,
src/main/gol_texture_set.cpp, gol_texture.cpp): the TDB names each texture (8 characters); the
image is `<name>.bmp` (`GolBmpFile::open` adds the extension) in the current directory, which
the loader sets to the model's own directory. `Flip` (TDB 0x28) makes `readToSurface` write the
file's row 0 to the surface's last row. `ColorKey r g b` (0x2C): `GolImgFile::mapPalette` makes
the palette entry with that colour transparent (alpha 0), and every entry of the same colour
maps to it (`findOrAddColor` matches RGB), so all of them are transparent. The N64 surface keeps
the depth (CI4 / CI8, `emitMaterial` loads a RGBA16 TLUT), so the PNGs here are indexed, with the
file's 8-bit palette colours (the TLUT rounds them to 5 bits).

API (paths are archive paths, `GAMEDATA/FX/FXWATER.BMP`):

    bmp = load_bmp(path)              Bmp: width, height, bpp, palette [(r, g, b)], rows (indices,
                                      file order: row 0 first)
    write_bmp(w, h, bpp, palette, rows, buffer)   the file's bytes back (byte-identical with the
                                      archive's when `buffer` replays it: textures.rebuild)
    img = bmp.texture(flip, key)      Image as the game's surface holds it (flip, colour key)
    img = texture(bmp_path, entry)    the same from a TdbTexture
    img.rgba_rows()                   [bytes] RGBA8888 rows (row 0 = surface row 0 = t 0)
    img.write_png(dest)               indexed PNG (tRNS when a colour is keyed)
    read_tdb(path) -> [TdbTexture]    name, flags, colour key, the BMP's path
    read_mdb(path) -> [MdbMaterial]   colours, flags, texture name (_material.py has the details)
    material_texture(mdb_path, name)  (bmp path, TdbTexture) of a material's texture, or None
    find_texture(name, directory)     (bmp path, TdbTexture) of a texture name seen from a dir
"""
from __future__ import annotations

from dataclasses import dataclass, field
from functools import lru_cache
from pathlib import Path

import _lzss
import gol_bin
import jamfs
import png  # pypng


class BmpError(Exception):
    pass


@dataclass
class Bmp:
    width: int
    height: int
    bpp: int
    palette: list  # [(r, g, b)]
    rows: list  # [bytes]: one palette index per pixel, file order
    depth_byte: int = 0
    colors: int = 0  # palette entries in the file
    blocks: int = 0  # data blocks
    packed: int = 0  # LZSS blocks among them

    def texture(self, flip: bool = False, key: tuple | None = None) -> "Image":
        rows = self.rows[::-1] if flip else list(self.rows)
        alpha = None
        if key is not None:
            alpha = [0 if c == tuple(key) else 255 for c in self.palette]
            if 0 not in alpha:
                alpha = None
        return Image(self.width, self.height, rows, list(self.palette), alpha)


def read_bmp(data: bytes) -> Bmp:
    """Parse one archive BMP (`GolBmpFile::readHeader` and `readToSurface`)."""
    if data[:2] == b"BM":
        raise BmpError("Windows BMP: none in the archive, not handled")
    if len(data) < 6:
        raise BmpError("short header")
    bpp = data[0] & 0x3C
    if bpp not in (4, 8, 0x18, 0x20):
        raise BmpError(f"depth byte {data[0]:#x}: {bpp} bits per pixel")
    if bpp > 8:
        raise BmpError(f"{bpp} bits per pixel: none in the archive, not handled")
    npal = 0 if data[0] & 0x80 else data[1] + 1
    if npal == 0:
        raise BmpError("paletted depth without a palette")
    w = data[2] | data[3] << 8
    h = data[4] | data[5] << 8
    off = 6
    pal = [(data[off + 3 * i + 2], data[off + 3 * i + 1], data[off + 3 * i]) for i in range(npal)]
    off += 3 * npal
    # unused entries up to the depth's count stay black (the reader zeroes past the count)
    pal += [(0, 0, 0)] * ((1 << bpp) - len(pal))
    scan = ((w + 1) * 4 if bpp == 4 else bpp * w) >> 3
    need = scan * h
    out = bytearray()
    blocks = packed = 0
    while len(out) < need:
        if off + 4 > len(data):
            raise BmpError(f"data ends after {len(out)} of {need} bytes")
        size = data[off] | data[off + 1] << 8
        stored = data[off + 2] | data[off + 3] << 8
        off += 4
        if stored < size:
            out += _lzss.decompress(data, off, size)
            packed += 1
        else:
            out += data[off:off + size]
        off += stored
        blocks += 1
    if off != len(data):
        raise BmpError(f"{len(data) - off} bytes after the image data")
    rows = []
    for y in range(h):
        r = out[y * scan:(y + 1) * scan]
        if bpp == 4:
            r = bytes(v for b in r for v in (b >> 4, b & 0xF))[:w]
        rows.append(bytes(r))
    return Bmp(w, h, bpp, pal, rows, data[0], npal, blocks, packed)


def pixel_stream(bpp: int, rows: list) -> bytes:
    """The rows as the file stores them (4 bpp: two pixels a byte, the high nibble first)."""
    if bpp == 8:
        return b"".join(bytes(r) for r in rows)
    out = bytearray()
    for r in rows:
        r = bytes(r) + b"\0" * (len(r) & 1)
        out += bytes((r[i] << 4) | r[i + 1] for i in range(0, len(r), 2))
    return bytes(out)


def write_bmp(width: int, height: int, bpp: int, palette: list, rows: list,
              buffer: "_lzss.BlockBuffer | None" = None) -> bytes:
    """An archive BMP from palette indices, as the original tool wrote it: the header (depth
    byte = bits per pixel, the palette's entry count), then 1000-byte blocks, each LZSS unless
    that is not shorter (`_lzss`). `buffer` is the tool's block buffer, replayed in archive order
    for byte-identical output (`BlockBuffer`); without it a fresh one is used."""
    if bpp not in (4, 8):
        raise BmpError(f"{bpp} bits per pixel: only 4 and 8 are written")
    if not 0 < len(palette) <= 1 << bpp:
        raise BmpError(f"{len(palette)} palette entries for {bpp} bits per pixel")
    if len(rows) != height or any(len(r) != width for r in rows):
        raise BmpError("rows do not match the size")
    if any(max(r, default=0) >= len(palette) for r in rows):
        raise BmpError("a pixel's index is past the palette")
    out = bytearray((bpp, len(palette) - 1, width & 0xFF, width >> 8, height & 0xFF, height >> 8))
    for r, g, b in palette:
        out += bytes((b, g, r))
    buffer = buffer or _lzss.BlockBuffer()
    data = pixel_stream(bpp, rows)
    for i in range(0, len(data), _lzss.BLOCK):
        block = data[i:i + _lzss.BLOCK]
        packed = _lzss.compress(block, buffer.tail(len(block)))
        buffer.load(block)
        body = packed if len(packed) < len(block) else block
        out += len(block).to_bytes(2, "little") + len(body).to_bytes(2, "little") + body
    return bytes(out)


@lru_cache(maxsize=512)
def load_bmp(path: str) -> Bmp:
    return read_bmp(jamfs.read(path))


@dataclass
class Image:
    """A texture as the game's surface holds it: palette indices, row 0 = surface row 0."""
    width: int
    height: int
    rows: list  # [bytes] indices
    palette: list  # [(r, g, b)]
    alpha: list | None = None  # per palette entry, None = opaque

    def rgba_rows(self) -> list:
        a = self.alpha or [255] * len(self.palette)
        lut = [bytes((*c, a[i])) for i, c in enumerate(self.palette)]
        return [b"".join(lut[i] for i in r) for r in self.rows]

    def rgba_bytes(self) -> bytes:
        return b"".join(self.rgba_rows())

    def write_png(self, dest, rgba: bool = False) -> None:
        dest = Path(dest)
        dest.parent.mkdir(parents=True, exist_ok=True)
        with open(dest, "wb") as f:
            if rgba:
                png.Writer(self.width, self.height, greyscale=False, alpha=True).write(
                    f, self.rgba_rows())
                return
            bitdepth = 4 if len(self.palette) <= 16 else 8
            pal = [(*c, self.alpha[i]) if self.alpha else c for i, c in enumerate(self.palette)]
            png.Writer(self.width, self.height, palette=pal, bitdepth=bitdepth).write(f, self.rows)


# ---------------------------------------------------------------- texture sets (TDB)
# keyword values: tools/assets/keywords/TDB.tsv (GolTextureSet::load)
TDB_LIST = 0x27
TDB_FLAGS = {0x28: "Flip", 0x2A: "Bmp", 0x2B: "Tga", 0x2D: "Flag100", 0x2E: "Flag200"}


@dataclass
class TdbTexture:
    name: str
    flags: int = 0  # GolTexture::flags as load() sets them (before 0x800)
    keywords: list = field(default_factory=list)  # the keyword names, in file order
    color_key: tuple | None = None  # ColorKey r g b
    value: int | None = None  # 0x29 int (GolTexture::unk34)
    tdb: str = ""  # the TDB's path

    @property
    def flip(self) -> bool:
        return bool(self.flags & 4)

    @property
    def directory(self) -> str:
        return self.tdb.rpartition("/")[0]


def _expect(r: gol_bin.Reader, kind: str, value=None):
    t = r.next()
    if t[0] != kind or (value is not None and t[1] != value):
        raise gol_bin.DecodeError(f"expected {kind} {value}, got {t}")
    return t[1]


def _array(r: gol_bin.Reader) -> int:
    """`GolFileParser::beginArray`: [ n ] {"""
    _expect(r, "[")
    n = _expect(r, "int")
    _expect(r, "]")
    _expect(r, "{")
    return n


def read_tdb(path: str) -> list:
    """`GolTextureSet::load`: TextureList [ n ] { Texture "name" { keywords } ... }."""
    r = gol_bin.Reader(jamfs.read(path))
    _expect(r, "key", TDB_LIST)
    n = _array(r)
    out = []
    for _ in range(n):
        _expect(r, "key", TDB_LIST)
        t = TdbTexture(_expect(r, "str"), tdb=path)
        _expect(r, "{")
        while (tok := r.next())[0] != "}":
            if tok[0] != "key":
                raise gol_bin.DecodeError(f"{t.name}: unexpected {tok}")
            k = tok[1]
            if k == 0x28:
                t.flags |= 4
            elif k == 0x29:
                t.value = _expect(r, "int")
                t.flags |= 1
            elif k == 0x2A:
                t.flags = (t.flags | 8) & ~0x10
            elif k == 0x2B:
                t.flags = (t.flags | 0x10) & ~8
            elif k == 0x2C:
                t.color_key = tuple(_expect(r, "int") for _ in range(3))
                t.flags |= 0x20
            elif k == 0x2D:
                t.flags |= 0x100
            elif k == 0x2E:
                t.flags |= 0x200
            else:
                raise gol_bin.DecodeError(f"{t.name}: unknown TDB keyword {k:#x}")
            t.keywords.append({0x29: "Value", 0x2C: "ColorKey"}.get(k) or TDB_FLAGS[k])
        out.append(t)
    _expect(r, "}")
    if r.next()[0] is not None:
        raise gol_bin.DecodeError("data after the texture list")
    return out


@lru_cache(maxsize=None)
def _tdb(path: str) -> tuple:
    return tuple(read_tdb(path))


@lru_cache(maxsize=None)
def _textures_by_name() -> dict:
    """{NAME: [TdbTexture]} over every TDB, in archive order."""
    out = {}
    for p in jamfs.by_ext("TDB"):
        for t in _tdb(p):
            out.setdefault(t.name.upper()[:8], []).append(t)
    return out


def bmp_path(name: str, directory: str) -> str | None:
    """The image a texture name loads from `directory` (GolBmpFile::open adds .bmp)."""
    return jamfs.find(f"{directory}/{name[:8]}.BMP")


def find_texture(name: str, directory: str) -> tuple | None:
    """(bmp path, TdbTexture) for a texture name used by a file in `directory`.

    The game looks a material's texture up by name among the texture sets loaded on the device
    (`GolRenderDevice::findTexture`); the first set to load a name owns it, and a later set with
    the same name skips its image. Here: a TDB in the same directory first, then any TDB with
    that name whose image exists (TRACKOBJ's `palette` comes from TRACKOBJ/S/)."""
    cands = _textures_by_name().get(name.upper()[:8], [])
    for t in sorted(cands, key=lambda t: t.directory != directory):
        b = bmp_path(t.name, t.directory)
        if b:
            return b, t
    return None


def texture_bmp(t: "TdbTexture") -> str | None:
    """The image a TDB entry loads: in its own directory, else (when the game would find the
    name already loaded) the same name elsewhere (`find_texture`)."""
    b = bmp_path(t.name, t.directory)
    if b:
        return b
    f = find_texture(t.name, t.directory)
    return f[0] if f else None


def texture(path: str, t: "TdbTexture | None" = None) -> Image:
    """The surface the game builds from a BMP for a TDB entry (flip, colour key)."""
    bmp = load_bmp(path)
    if t is None:
        return bmp.texture()
    return bmp.texture(t.flip, t.color_key)


# ---------------------------------------------------------------- material databases (MDB)
@dataclass
class MdbMaterial:
    name: str
    flags: int = 0x50A694  # GolMaterialSettings::flags (defaults from GolMaterialDatabase::load)
    ambient: tuple = (255, 255, 255, 255)  # 0x28, color2: emitLights' ambient light colour
    diffuse: tuple = (255, 255, 255, 255)  # 0x29, color1: the directional lights' colour
    texture: str | None = None  # 0x2C
    alpha_func: int = 2  # unk10
    alpha_ref: int = 0  # unk11
    src_blend: int = 1  # unk12
    dst_blend: int = 0  # unk13: also the opacity of 0x46/0x4D-0x50
    keywords: list = field(default_factory=list)  # (keyword, args) in file order
    mdb: str = ""


def read_mdb(path: str) -> list:
    """`GolMaterialDatabase::load` (src/seg2/gol_material_database.cpp): MaterialList [ n ] {
    Material "name" { keywords } ... }. Flags as the loader sets them."""
    r = gol_bin.Reader(jamfs.read(path))
    _expect(r, "key", 0x27)
    n = _array(r)
    out = []
    for _ in range(n):
        _expect(r, "key", 0x27)
        m = MdbMaterial(_expect(r, "str"), mdb=path)
        _expect(r, "{")
        while (tok := r.next())[0] != "}":
            if tok[0] != "key":
                raise gol_bin.DecodeError(f"{m.name}: unexpected {tok}")
            k = tok[1]
            args = []
            f = m.flags
            if k in (0x28, 0x29):
                args = [_expect(r, "int") for _ in range(4)]
                if k == 0x28:
                    m.ambient = tuple(args)
                else:
                    m.diffuse = tuple(args)
            elif k == 0x2A:
                f = (f & ~4) | 2
            elif k == 0x2B:
                f = (f & ~2) | 4
            elif k == 0x2C:
                full = _expect(r, "str")
                m.texture = full[:8]  # setTexture keeps 8 characters
                args = [full]
                f |= 8
            elif k == 0x2D:
                f = (f & ~0x10) | 0x20
            elif k == 0x2E:
                f = (f & ~0x20) | 0x10
            elif k == 0x2F:
                f = (f & ~0x80) | 0x40
                fn = r.next()
                if fn[0] == "key" and 0x30 <= fn[1] <= 0x37:
                    m.alpha_func = fn[1] - 0x30
                args = [("key", fn[1]) if fn[0] == "key" else fn[1]]
                if m.alpha_func not in (0, 6):
                    m.alpha_ref = _expect(r, "int")
                    args.append(m.alpha_ref)
            elif k == 0x38:
                f = (f & ~0x1200) | 0x2100
                fac = []
                for _ in range(2):
                    b = r.next()
                    if b[0] != "key" or not 0x39 <= b[1] <= 0x43:
                        raise gol_bin.DecodeError(f"{m.name}: blend factor {b}")
                    fac.append(b[1] - 0x39)
                    args.append(("key", b[1]))
                m.src_blend, m.dst_blend = fac
            elif k == 0x44:
                f = (f & ~0x800) | 0x400
            elif k == 0x45:
                f = (f & ~0x400) | 0x800
            elif k == 0x47:
                f |= 0x4000
            elif k == 0x48:
                f = (f & ~0x10000) | 0x8000
            elif k == 0x49:
                f = (f & ~0x8000) | 0x10000
            elif k == 0x4A:
                f |= 0x20000
            elif k == 0x4B:
                f = (f & ~0x100000) | 0x80000
            elif k == 0x4C:
                f = (f & ~0x400000) | 0x200000
            elif k in (0x46, 0x4D, 0x4E, 0x4F, 0x50):
                m.dst_blend = _expect(r, "int")
                args = [m.dst_blend]
                f = (f & ~0x2100) | 0x1200
            else:
                raise gol_bin.DecodeError(f"{m.name}: unknown MDB keyword {k:#x}")
            m.flags = f
            m.keywords.append((k, args))
        out.append(m)
    _expect(r, "}")
    if r.next()[0] is not None:
        raise gol_bin.DecodeError("data after the material list")
    return out


@lru_cache(maxsize=None)
def _mdb(path: str) -> tuple:
    return tuple(read_mdb(path))


def material_texture(mdb_path: str, material: str) -> tuple | None:
    """(bmp path, TdbTexture) of an MDB material's texture, None if it has none."""
    for m in _mdb(mdb_path):
        if m.name.upper()[:8] == material.upper()[:8]:
            if m.texture is None:
                return None
            return find_texture(m.texture, mdb_path.rpartition("/")[0])
    raise KeyError(f"{mdb_path}: no material {material!r}")
