"""The game's fonts: the font table (.FDB) and the text drawer's three glyph-image fonts.

1. `GAME.FDB` (`GolFontTable::load`, src/main/gol_font_table.cpp; DebugText::loadFont loads it):
   each font is one image strip named like the font (`SMALLFNT.BMP`), cut into glyphs the way
   `GolFontBase::measureGlyphs` does (src/main/gol_font_base.cpp, gol_font_base_inline.cpp): the
   image's column 0 is the reference; glyph 0 is the space, as wide as the run of columns equal
   to it at the left; the next glyph starts one column after that run (the game skips a column
   there); each later glyph starts after a run of reference columns and ends at the next one.
   Writes `fonts/<FDB>/<font>.json` (settings, the character list, each glyph's x and width)
   and `fonts/<FDB>/<font>/<code>.png` per glyph (the font's colour key transparent).
2. The text drawer (`TextRenderer_Init`, src/seg2/text_renderer.cpp) has three fonts, each a
   material set and texture set in `FONTS/<dir>/` ("mfonts.mdf" -> MAINFONT/MFONTS.TDB and .MDB,
   "nfonts.mdf" -> PAPER/NFONTS, "tfonts.mdf" -> TITLE/TFONTS: Name8_Copy cuts the name at the
   dot, TrackObjManager::acquireTextures / acquireMaterials add .TDB / .MDB) and a list of
   material names, one
   per glyph image (the 3D colour objects F_<COLOUR>.GDB draw them). Characters map to images
   through tables in the code's .data (`gMainFontGlyphs`, `gTitleFontGlyphs`,
   `gPaperFontGlyphs`: per character code 0..122 an image index (-1 none) and an advance in
   tenths, `TextRenderer::getGlyphIndex`, `getAdvance`); this reads them from the ROM.
   Writes `fonts/text/<font>.json` (per character its image, material, BMP, PNG and advance)
   and `fonts/text/<font>.png`, a sheet of the glyphs in character order (16 per row).
"""
from __future__ import annotations

from pathlib import Path

import _texture as T
import gol_bin
import jamfs
import materials
import png
import textures
from extract import Result

KIND = "fonts"
ORDER = 40
DOC = "fonts/: GAME.FDB's fonts cut into glyphs, the text drawer's fonts as character maps and sheets"

FDB_KEYS = gol_bin.load_keys("FDB")

# TextRenderer_Init's image (material) names, in image index order
MAIN_NAMES = [
    "FUA", "FUB", "FUC", "FUD", "FUE", "FUF", "FUG", "FUH", "FUI", "FUJ", "FUK", "FUL", "FUM",
    "FUN", "FUO", "FUP", "FUQ", "FUR", "FUS", "FUT", "FUU", "FUV", "FUW", "FUX", "FUY", "FUZ",
    "IPAPER", "IPAPER10", "FSY0", "FSY1", "FSY2", "FSY3", "FSY4", "FSY5", "FSY6", "FSY7",
    "FSY8", "FSY9", "FSYQUES", "FSYPERD", "FSYPARL", "FSYPARR", "FSYEXCL", "FSYSEMI",
    "FSYDASH", "FSYCOMA", "FSYCOLN", "FSYAPOS", "FSYBUTA", "FSYBUTB", "FSYBUTCU", "FSYBUTCD",
    "FSYBUTCR", "FSYBUTCL", "FSYSLASH", "GICOIN", "FSYPLUS", "FSYRAROW", "FSYLAROW",
    "FSYEQUAL", "FSYAT", "FSYSTAR", "FSYHASH", "FSYQUOT"]
_SMALL = ["UA", "UB", "UC", "UD", "UE", "UF", "UG", "UH", "UI", "UJ", "UK", "UL", "UM", "UN", "UO",
          "UP", "UQ", "UR", "US", "UT", "UU", "UV", "UW", "UX", "UY", "UZ", "0", "1", "2", "3",
          "4", "5", "6", "7", "8", "9", "QUES", "PERD", "PARL", "PARR", "EXCL", "SEMI", "DASH",
          "COMA", "COLN", "APOS", "SLASH"]
PAPER_NAMES = ["FN" + s for s in _SMALL]
TITLE_NAMES = ["FT" + s for s in _SMALL]

# font, directory, material set, names, glyph table: the us ROM offset of its .data symbol
# (gMainFontGlyphs 0x80129080, gTitleFontGlyphs 0x801291F4, gPaperFontGlyphs 0x80129368; pal
# has them 0x210 bytes later in the ROM, the same bytes). 123 entries of 3 bytes (s8 image
# index, u8 advance in tenths, u8 unused), padded to 4 bytes.
TEXT_FONTS = [
    ("main", "MAINFONT", "MFONTS", MAIN_NAMES, 0xF1460, 0x40),
    ("title", "TITLE", "TFONTS", TITLE_NAMES, 0xF15D4, 0x2F),
    ("paper", "PAPER", "NFONTS", PAPER_NAMES, 0xF1748, 0x2F),
]
GLYPHS = 123
PAL_DELTA = 0x210


def _rom(name: str) -> bytes | None:
    p = jamfs.ROOT / name
    return p.read_bytes() if p.exists() else None


# ---------------------------------------------------------------- the font table
def read_fdb(path: str) -> list:
    """`GolFontTable::load`: FontList [ n ] { Font "name" { keywords } ... }."""
    r = gol_bin.Reader(jamfs.read(path))
    T._expect(r, "key", 0x27)
    n = T._array(r)
    fonts = []
    for _ in range(n):
        T._expect(r, "key", 0x27)
        f = {"name": T._expect(r, "str"), "keywords": [], "flags": 0, "color_key": None,
             "spacing": None, "color": [255, 255, 255], "chars": []}
        T._expect(r, "{")
        while (tok := r.next())[0] != "}":
            k = tok[1]
            if tok[0] != "key" or k not in FDB_KEYS:
                raise gol_bin.DecodeError(f"{f['name']}: unexpected {tok}")
            f["keywords"].append(FDB_KEYS[k])
            if k == 0x28:
                f["flags"] = (f["flags"] | 8) & ~0x10
            elif k == 0x29:
                f["flags"] = (f["flags"] | 0x10) & ~8
            elif k == 0x2A:
                f["flags"] |= 0x20
                f["color_key"] = [T._expect(r, "int") for _ in range(3)]
            elif k == 0x2C:
                f["spacing"] = T._expect(r, "int")
            elif k == 0x2D:
                f["color"] = [T._expect(r, "int") for _ in range(3)]
            elif k == 0x2B:  # GolFontTable::readCharList
                T._expect(r, "[")
                while (c := r.next())[0] != "]":
                    if c[0] == "str":
                        if len(c[1]) >= 2:
                            raise gol_bin.DecodeError(f"{f['name']}: character {c[1]!r}")
                        f["chars"].append(ord(c[1][0]) if c[1] else 0)
                    elif c[0] == "int":
                        f["chars"].append(c[1])
                    else:
                        raise gol_bin.DecodeError(f"{f['name']}: character {c}")
        fonts.append(f)
    T._expect(r, "}")
    return fonts


def measure_glyphs(img: T.Image, count: int) -> list:
    """`GolFontBase::measureGlyphs`: [(x, width)] for the space and `count` glyphs."""
    cols = [tuple(img.palette[row[x]] for row in img.rows) for x in range(img.width)]
    ref = cols[0]

    def run(x, sep):
        i = x
        while i < img.width and (cols[i] == ref) == sep:
            i += 1
        return i - x

    r = run(0, True)
    out = [(0, r)]
    x = r + 1
    for i in range(1, count + 1):
        if i != 1:
            x += run(x, True)
        w = run(x, False)
        if w == 0:
            raise ValueError(f"incomplete font image: glyph {i} missing")
        out.append((x, w))
        x += w
    return out


def _crop(img: T.Image, x: int, w: int) -> T.Image:
    return T.Image(w, img.height, [r[x:x + w] for r in img.rows], img.palette, img.alpha)


def _code_name(c: int) -> str:
    return f"{c:04X}"


def extract_fdb(path: str, out: Path, r: Result) -> int:
    d = path.rpartition("/")[0]
    n = 0
    for f in read_fdb(path):
        bmp = jamfs.find(f"{d}/{f['name'][:8]}.BMP")
        if bmp is None:
            r.problems.append(f"{path}: {f['name']}: no image")
            continue
        img = T.load_bmp(bmp).texture(False, tuple(f["color_key"]) if f["color_key"] else None)
        chars = [0x20] + f["chars"]
        try:
            spans = measure_glyphs(img, len(f["chars"]))
        except ValueError as e:
            r.problems.append(f"{path}: {f['name']}: {e}")
            continue
        base = out / path.rpartition("/")[2] / f["name"]
        glyphs = []
        for c, (x, w) in zip(chars, spans):
            _crop(img, x, w).write_png(base / f"{_code_name(c)}.png")
            glyphs.append({"code": c, "char": chr(c), "x": x, "width": w})
        j = {"file": path, "reader": "GolFontTable::load, GolFontBase::measureGlyphs",
             "font": f["name"], "keywords": f["keywords"], "flags": f"{f['flags']:#x}",
             "color_key": f["color_key"], "spacing": f["spacing"], "color": f["color"],
             "image": {"bmp": bmp, "png": textures.png_path(bmp), "width": img.width,
                       "height": img.height},
             "glyphs": glyphs}
        base.parent.mkdir(parents=True, exist_ok=True)
        (base.parent / f"{f['name']}.json").write_text(_dumps(j) + "\n")
        n += 1
    return n


def _dumps(j) -> str:
    return materials.dumps(j)


# ---------------------------------------------------------------- the text drawer's fonts
def glyph_table(rom: bytes, off: int) -> list:
    t = rom[off:off + GLYPHS * 3]
    return [((t[3 * c] ^ 0x80) - 0x80, t[3 * c + 1], t[3 * c + 2]) for c in range(GLYPHS)]


def extract_text_font(font, out: Path, r: Result, us: bytes, pal: bytes | None) -> None:
    name, dirname, mset, names, off, limit = font
    table = glyph_table(us, off)
    if pal is not None and glyph_table(pal, off + PAL_DELTA) != table:
        r.problems.append(f"{name}: the pal glyph table differs from us")
    d = f"GAMEDATA/FONTS/{dirname}"
    mdb = f"{d}/{mset}.MDB"
    mats = {m.name.upper(): m for m in T._mdb(mdb)}
    images = []
    for i, n in enumerate(names):
        m = mats.get(n.upper())
        e = {"index": i, "material": n}
        if m is None:
            r.problems.append(f"{mdb}: no material {n}")
            images.append(e)
            continue
        found = T.find_texture(m.texture, d) if m.texture else None
        if not found:
            r.problems.append(f"{mdb}: {n}: no texture")
            images.append(e)
            continue
        bmp, t = found
        e.update({"texture": t.name, "tdb": t.tdb, "bmp": bmp, "png": textures.png_path(bmp),
                  "flip": t.flip, "color_key": list(t.color_key) if t.color_key else None})
        images.append(e)
    chars = []
    used = set()
    for c, (idx, adv, unk) in enumerate(table):
        if idx == -1 and adv == 0:
            continue
        ok = idx != -1 and idx < limit  # TextRenderer::getGlyphIndex
        e = {"code": c, "char": chr(c) if 32 <= c < 127 else None, "index": idx if ok else None,
             "advance": adv}
        if unk:
            e["unk2"] = unk
        if ok:
            e["image"] = images[idx].get("material")
            used.add(idx)
        chars.append(e)
    unused = [images[i]["material"] for i in range(len(images)) if i not in used]
    j = {"font": name, "dir": d, "materials": mdb, "textures": f"{d}/{mset}.TDB",
         "reader": "TextRenderer_Init, TextRenderer::getGlyphIndex / getAdvance",
         "glyph_table_rom_us": f"{off:#x}", "chars": chars, "images": images,
         "unused_images": unused}
    dest = out / "text"
    dest.mkdir(parents=True, exist_ok=True)
    (dest / f"{name}.json").write_text(_dumps(j) + "\n")
    # sheet: the drawable characters in code order, 16 per row, the game's colour keys
    cells = [(c["code"], images[c["index"]]) for c in chars if c.get("index") is not None]
    imgs = []
    for code, im in cells:
        if "bmp" not in im:
            continue
        b = T.load_bmp(im["bmp"])
        imgs.append(b.texture(False, tuple(im["color_key"]) if im["color_key"] else None))
    if not imgs:
        return
    cw = max(i.width for i in imgs) + 2
    ch = max(i.height for i in imgs) + 2
    cols = 16
    rows_n = (len(imgs) + cols - 1) // cols
    canvas = [bytearray(cw * cols * 4) for _ in range(ch * rows_n)]
    for k, im in enumerate(imgs):
        ox, oy = (k % cols) * cw + 1, (k // cols) * ch + 1
        for y, row in enumerate(im.rgba_rows()):
            canvas[oy + y][ox * 4:(ox + im.width) * 4] = row
    with open(dest / f"{name}.png", "wb") as fp:
        png.Writer(cw * cols, ch * rows_n, greyscale=False, alpha=True).write(fp, canvas)


def extract(out: Path) -> Result:
    r = Result()
    n = 0
    for p in jamfs.by_ext("FDB"):
        try:
            n += extract_fdb(p, out, r)
        except Exception as e:  # noqa: BLE001 - every failure is reported
            r.problems.append(f"{p}: {e}")
    us = _rom("baserom.z64")
    pal = _rom("baserom.pal.z64")
    t = 0
    if us is None:
        r.problems.append("baserom.z64 missing: the text drawer's glyph tables are in the code")
    else:
        for font in TEXT_FONTS:
            try:
                extract_text_font(font, out, r, us, pal)
                t += 1
            except Exception as e:  # noqa: BLE001
                r.problems.append(f"{font[0]}: {e}")
    r.summary = f"{n} font table fonts, {t} text drawer fonts"
    return r
