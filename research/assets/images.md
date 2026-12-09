# Images, textures, materials, fonts (assets pass 1, worker I)

Formats: BMP (473), TDB (263), MDB (263), IDB (1), FDB (1), and the fonts built from them.
Tools: `tools/assets/_texture.py` (decoder and resolvers, used by the model converters),
kinds `textures`, `materials`, `fonts`; keyword tables `tools/assets/keywords/{TDB,MDB,IDB,FDB}.tsv`.
Every name below is tentative (no strings in the game name these keywords), evidence is the
reader function given.

## BMP: the engine's image format

Read by `GolBmpFile` (`src/main/gol_bmp_file.cpp`; a `GolImgFile`): `open` adds `.bmp` to a name
without it and opens it in the current directory; `readHeader` parses the header and palette;
`readToSurface` (textures, font images), `readToTiledSurface` (IDB images) and `readToBuffer`
decode the pixels. `readHeader` also reads Windows 'BM' files (core, info and OS/2 v2 headers,
uncompressed only), but the archive has none: all 473 use the compact header.

| Offset | Size | Field |
|---|---|---|
| 0 | 1 | depth byte: bits 2-5 = bits per pixel (4, 8, 24, 32 accepted); bit 7 = no palette |
| 1 | 1 | palette entries - 1 (ignored above 8 bpp or with bit 7) |
| 2 | 2 | width |
| 4 | 2 | height |
| 6 | 3n | palette, B G R per entry (the reader sets alpha 255) |
| | | data blocks until the image is complete |

A data block: u16 size, u16 stored size, then `stored` bytes; stored < size means LZSS
(`lzss_decompress`, `src/main/lzss.cpp`: the first byte literal, then 8-flag control bytes, bit 7
first; a set flag is a back reference b0 b1 [b2]: distance `((b0 & 0xF0) << 4) + b1`, length
`0x12 - (b0 & 0xF)`, or `0x12 + b2` when the low nibble is 0; `00 00` ends the block), else raw.
The decompressed stream is the rows, `((width + 1) * 4) / 8` bytes at 4 bpp, `width * bpp / 8`
otherwise, not padded, row 0 first; blocks may end inside a row (`readToSurface` carries the rest
over; `readHeader` sets the internal `compression` to 0x80 for this layout). 4-bit pixels: the
high nibble first (`GolImgFile::remapRowIdx4`). Row 0 is the top of the picture (checked on
`LEGAL.BMP`, `SMALLFNT.BMP`, `NINTENDO.BMP`).

Archive facts (all 473 decode, every byte used):
- 446 are 4 bpp with 16 colours, 27 are 8 bpp with 256; no direct-colour images, no bit 7.
- Sizes: 64x64 (249), 32x32 (167), 16x16 (51), 8x8 (2), 4x4 (`TRACKOBJ/S/PAPRTEXT`), and three
  screens: `SMALLFNT` 900x14 (the debug font strip), `MOVIES/TITLES/MIDWAY` 320x240 and `LEGAL`
  264x132 (the IDB's).
- Blocks hold at most 1000 bytes (the reader's block buffer `unk8F0` is 0x5DC bytes; LZSS
  input goes to its end, the output to its start); 403 files have only LZSS blocks, 70 also
  raw ones.
- 9 BMPs also parse as token streams (`PAPRTEXT`, `FONTS/TITLE/FTUB`, `FONTS/PAPER/FNSEMI`,
  `FX/FXFONT{E,F,I,J,N,U}`): by accident. The depth byte 0x04 is the int token, which swallows
  the palette count and the width; any byte from 0x27 up is a keyword, so short files often
  parse to the end. The game reads them only as images.
- Every BMP is loaded by some TDB, IDB or FDB entry (470 TDB, 2 IDB, 1 FDB).

How the game uses an image (`GolTexture::loadImage`, `GolImgFile::mapPalette`, `setupConversion`;
`N64RenderContext::emitMaterial`): the N64 surface keeps the depth (CI4 or CI8 with a RGBA16
TLUT: `gDPLoadTLUT_pal16/256`, `gDPLoadTextureBlock(_4b)`; the palette rounds to 5 bits). A
colour key makes the palette entry of that RGB transparent; `findOrAddColor` matches RGB, so
every entry of that colour maps to it. `Flip` writes file row 0 to the surface's last row.

Converter (`textures` kind): `textures/GAMEDATA/.../<NAME>.png`, indexed (4 or 8 bit) with the
file's 8-bit palette, upright (file order; Flip not applied), tRNS alpha 0 on the key's entries
when the users give a colour key (they never disagree); `textures/index.tsv`: size, depth,
palette size, blocks, LZSS blocks, key, transparent entries, flip, users. 473/473 converted.
For models: `_texture.texture(bmp, tdb_entry)` gives the surface as the game builds it (flipped
when the TDB says Flip), so glTF UVs (s/w, t/h) map directly; with the upright PNGs use
v = 1 - t/h for flipped textures.

## TDB: texture set

Loaded by `GolTextureSet::load(device, name, binary)` (`src/main/gol_texture_set.cpp`) through
`N64TextureSet`. Callers: `TrackObjManager::acquireTextures(name)` (`<name>.TDB` in the current
directory: track objects `TrackObj::...` (`track_obj.cpp`), the house sets `ssnons`, `sssubs`,
`ssdelv`, `generic` from `TrackObj\S` at start-up, effects (`effect_database.cpp`), the text
drawer's fonts), and `N64Scene::loadResources` (cinema worlds: `<name>.tdf`, which
`GolBinParser::selectDriver` turns into `.tdb`).

```
Texture [ n ] {
  Texture "name" { keyword ... }      name: 8 chars, the image <name>.bmp in the current dir
  ...
}
```

| Value | Name | Reader effect (GolTexture::flags) | Files |
|---|---|---|---|
| 0x27 | Texture | list and entry keyword | all |
| 0x28 | Flip | flags 4: `readToSurface(flip)`, file row 0 to the surface's last row | 290 entries |
| 0x29 | Param | int into `unk34`, flags 1; nothing reads it on N64 | none |
| 0x2A | Bmp | flags 8, clears 0x10: `loadImages` reads with `gBmpReader` | all 494 |
| 0x2B | Tga | flags 0x10, clears 8: `gTgaReader` (without 8) | none |
| 0x2C | ColorKey r g b | flags 0x20, `unk30`: transparent colour | 254 |
| 0x2D | Flag100 | flags 0x100; only `GolTexture::func_80029278` reads it, uncalled | 126 |
| 0x2E | Flag200 | flags 0x200; only `func_8002926C`, uncalled | none |

Named 8/8 (Param, Flag100, Flag200 by what the loader does only). Facts: 263 files, 172 empty
(`Texture [ 0 ] { }`: 128 in `UI/`, the tracks' `COLLIDE`/`NHMAP` (27), 15 in `TRACKOBJ/`, 2 in
`FX/`), 494 entries. A texture name
already registered on the device is skipped (`findTexture`; the first set to load a name owns
it): 13 TRACKOBJ roof/house sets name `palette`, which only `TRACKOBJ/S/` has (the house sets the
manager loads first), and `TRACKS/FTONE/FTONE.TDB` names `ltwatr`, which its directory lacks
(the `MOVIES/FTONE` cinema set or a track set has loaded it). `Flag100` marks the first textures
of most track ground sets (always with Flip): the ground tiles; no N64 code reads it.
Patterns: FONTS (158) and most FX (46) entries are `Bmp ColorKey`, not flipped; all the others
are `Bmp Flip`, with ColorKey for 50 (`UI/`, MOVIES, some track and object textures).
Converter (`materials` kind): `materials/<path>.json` per TDB: each texture's keywords, flags,
flip, key, BMP, PNG, size; `found_elsewhere` when the image is another directory's.

## MDB: material database

Loaded by `GolMaterialDatabase::load` (`src/seg2/gol_material_database.cpp`) through
`N64MaterialSet`; callers as for TDB (`acquireMaterials`, `N64Scene` `.mdf`). Each material starts
from defaults (colours white, flags 0x50A694 = smooth, modulate... see below, alpha function 2,
source blend 1, destination 0), then the keywords change it; `GolMaterial::importFrom` copies
it. `N64RenderContext::emitMaterial` / `emitLights` (`src/main/n64_render_context.cpp`) turn it
into RDP state.

```
Material [ n ] {
  Material "name" { keyword ... }
  ...
}
```

| Value | Name | Arguments | Reader effect (flags) / N64 meaning | Use |
|---|---|---|---|---|
| 0x27 | Material | name | list and entry keyword | |
| 0x28 | Ambient | r g b a | `color2`: `emitLights` scales the ambient light | 804 |
| 0x29 | Diffuse | r g b a | `color1`: scales each directional light | 804 |
| 0x2A | Flat | | 2, clears 4: no `G_SHADING_SMOOTH` | 1 |
| 0x2B | Smooth | | 4, clears 2: `G_SHADING_SMOOTH` (default) | 510 |
| 0x2C | Texture | name | 8; `findTexture` (asserts "Mat def file references unknown texture: ") | 497 |
| 0x2D | Modulate | | 0x20, clears 0x10: `G_CC_MODULATERGB(A)` | 463 |
| 0x2E | Decal | | 0x10, clears 0x20: `G_CC_DECALRGB(A)` | 1 |
| 0x2F | AlphaTest | func [ref] | 0x40, clears 0x80: `G_AC_THRESHOLD`, blend alpha = ref | 0 |
| 0x30-0x37 | AlphaFunc0-7 | | the function (`unk10`); 0 and 6 take no ref; ignored on N64 | 0 |
| 0x38 | Blend | src dst | 0x2100, clears 0x1200: blended render modes | 0 |
| 0x39-0x43 | blend factors 0-10 | | `unk12`/`unk13`; 0 Zero, 1 One (the defaults), 6 SrcAlpha and 8 InvSrcAlpha (`importFrom` uses 6/8 for keyed textures; 6 with 1 is additive in `emitMaterial`) | 0 |
| 0x44 | Bilinear | | 0x400, clears 0x800: `G_TF_BILERP` (default) | 166 |
| 0x45 | PointFilter | | 0x800, clears 0x400: `G_TF_POINT` | 0 |
| 0x46 | Opacity | int | 0x1200, clears 0x2100; `unk13`: fog colour alpha, render mode blending by it | 77 |
| 0x47 | Flag4000 | | 0x4000; no N64 reader | 0 |
| 0x48 / 0x49 | Flag8000 / Flag10000 | | 0x8000 (default) / 0x10000, exclusive; no reader | 0 |
| 0x4A | Flag20000 | | 0x20000; no reader | 0 |
| 0x4B | Flag80000 | | 0x80000, clears 0x100000 (default); no reader | 0 |
| 0x4C | Flag200000 | | 0x200000, clears 0x400000 (default); no reader | 0 |
| 0x4D-0x50 | Opacity2-5 | int | the same as Opacity | 0 |

Named 42/42; 25 carry only their number (function, factor or flag bit) because the N64 code
does not use them (the loader keeps the PC engine's full set). Default flags 0x50A694 = 0x400000
0x100000 0x8000 0x2000 0x400 (bilinear) 0x200 (not blended) 0x80 (no alpha test) 0x10 (decal!)
0x4 (smooth). Textured: 449 Modulate, 48 decal (the 47 glyph materials of `FONTS/PAPER/NFONTS.MDB`, which
name no combiner and keep the default, and one `STALIEN` material that says Decal); untextured
(307): the decal bit, mostly default, means nothing without a texture.
Facts: 263 files, none empty, 804 materials, 497 textured; every texture name is in the TDB of
the same name and directory; colours alpha always 255; Ambient differs from Diffuse in 247.
Opacity values 32-255 (192 most). 7 TDB textures are not used by their MDB (`COLLIDE.TDB` of
DTBASIC/DTISLAND, `WAFFLY` `fxffly`).
Converter (`materials` kind): `materials/<path>.json` per MDB: keywords, flags, ambient, diffuse,
shading, combine, filter, opacity / alpha test / blend when set, and the texture with its TDB,
flip, key, BMP and PNG. `_texture.read_mdb` and `material_texture(mdb, name)` give the same to
the model tools.

## IDB: image database

Loaded by `GolImageDatabase::load` (`src/seg2/gol_image_database.cpp`) through
`N64TiledSurfaceSet`; the only caller is `CinemaScene::loadImageSets` (`src/seg3/cinema_scene.cpp`),
with the names a cinema's CEB lists (`MOVIES/TITLES/PBOY.CEB` lists `intro-01`, worker S).
Each image is a `TiledSurface` (split into tiles the N64 can load), read by
`GolBmpFile::readToTiledSurface`. Same layout as TDB, its own keyword values:

| Value | Name | Reader effect (TiledSurface::texFlags) | Files |
|---|---|---|---|
| 0x27 | Image | list and entry keyword | |
| 0x28 | Flip | 4: `readToTiledSurface` reverses the rows | 0 |
| 0x29 | Bmp | 8, clears 0x10 | 2 |
| 0x2A | Tga | 0x10, clears 8 | 0 |
| 0x2B | ColorKey r g b | 0x20, `colorKey` | 0 |
| 0x2C | Color r g b | `unk46` (default white) | 0 |

Named 6/6. One file, `MOVIES/TITLES/INTRO-01.IDB`: `MIDWAY` and `LEGAL` (the title screens).
Converter: `materials/GAMEDATA/MOVIES/TITLES/INTRO-01.IDB.json`.

## FDB: font table

Loaded by `GolFontTable::load` (`src/main/gol_font_table.cpp`) through `N64FontSet`; callers
`DebugText::loadFont` (`game.fdb`, from `GAMEDATA`) and `CinemaScene::loadFonts` (names from a
cinema's file; no cinema in the archive lists one, worker S to confirm). Then
`GolFontBase::createFromTable` builds each font from the image named like the font.

```
Font [ n ] {
  Font "name" { Bmp  ColorKey r g b  Spacing n  Chars [ "!" 34 "#" ... ] }
}
```

| Value | Name | Reader effect (GolFontBase) | GAME.FDB |
|---|---|---|---|
| 0x27 | Font | list and entry; the name is also the image's | `smallfnt` |
| 0x28 | Bmp | flags 8, clears 0x10: `build` uses `gBmpReader` | yes |
| 0x29 | Tga | flags 0x10, clears 8 | |
| 0x2A | ColorKey r g b | flags 0x20, `unk34` | 0 0 0 |
| 0x2B | Chars [ ... ] | `readCharList`: one-character strings or ints (u16), the glyphs after the space in image order | 62 |
| 0x2C | Spacing n | `unk1C` (`getSpacing`) | 1 |
| 0x2D | Color r g b | `unk38` (`getColor`, default white) | |

Named 7/7. Glyphs (`GolFontBase::measureGlyphs`): the image's column 0 is the reference; glyph 0
is the space, as wide as the run of reference columns at the left (12 in SMALLFNT); the first
listed glyph starts one column after that run, so it loses its first column (SMALLFNT's `!` is
columns 12-15, the game takes 13-15); every later glyph starts after a run of reference columns
and ends before the next. A missing glyph asserts "Incomplete font image". `GAME.FDB`'s list has
62 characters; the strip has 63 glyphs, `!` to the backtick without `^`. The list labels the
`/` glyph `\` and the `]` glyph `[` (both characters appear twice; `/` and `]` cannot be
drawn) and stops at `_`, leaving the backtick out.
Converter (`fonts` kind): `fonts/GAME.FDB/smallfnt.json` (settings, each glyph's code, x and
width) and `fonts/GAME.FDB/smallfnt/<code>.png` per glyph (63, black transparent).

## The text drawer's fonts (FONTS/)

`TextRenderer_Init` (`src/seg2/text_renderer.cpp`) loads up to three fonts from
`GAMEDATA\FONTS\<dir>`, each a texture set and a material set of one name, and one
`GolModelMaterialTable` per glyph image, named in a list in the function:

| Font (bit) | Directory | Sets ("x.mdf" literal) | Images | Glyph table (.data) |
|---|---|---|---|---|
| main (1) | MAINFONT | MFONTS.TDB/.MDB (`mfonts.mdf`) | 64: FUA-FUZ, IPAPER, IPAPER10, FSY0-9, FSY<sign>, the A/B/C buttons, GICOIN, arrows | `gMainFontGlyphs` |
| paper (4) | PAPER | NFONTS (`nfonts.mdf`) | 47: FNUA-FNUZ, FN0-9, FN<sign> | `gPaperFontGlyphs` |
| title (2) | TITLE | TFONTS (`tfonts.mdf`) | 47: FTUA-FTUZ, FT0-9, FT<sign> | `gTitleFontGlyphs` |

The `.mdf` names are literals; `Name8_Copy` cuts them at the dot and
`TrackObjManager::acquireTextures` / `acquireMaterials` add `.TDB` / `.MDB`. The glyphs are 3D:
the seven colour objects (`gTextColorNames`, `FONTS/F_<COLOUR>.GDB`, worker G) draw the
character's material. Each glyph table has 123 entries of 3 bytes (s8 image index, -1 none;
u8 advance in tenths, `getAdvance`/`getWidth`; u8 always 0), indexed by character code 0-122,
padded to 4 bytes (us ROM 0xF1460 / 0xF15D4 / 0xF1748, pal 0x210 later, the same bytes).
Lower case maps to the upper-case images. Main font control codes: 1-6 the A, B and C-button
icons, 7 the coin, 8 the paper icon (advance 0), 26/27 the right/left arrows. The title and
paper tables map `/` to image 45 (APOS) like `'`, so `FTSLASH`/`FNSLASH` are never drawn;
main's `IPAPER10` has no character either.
Converter (`fonts` kind): `fonts/text/<font>.json` (per character its image, material, BMP,
PNG and advance; the image list with textures; unused images) and `fonts/text/<font>.png`
(the drawable characters in code order, 16 per row). The tables come from `baserom.z64`.

## Proposals

Code (names from the readers above; the coordinator applies):
- `GolMaterial`: `color1` -> `diffuse`, `color2` -> `ambient`; `unk1C` alphaFunc, `unk1D`
  alphaRef, `unk1E` srcBlend, `unk1F` dstBlend (also the opacity of 0x46); `unk14` holds the
  material's own name (`load` stores `name` there), so `getTextureName`/`setTextureName` ->
  `getName`/`setName`; `func_800212D4` -> `isModulated` (flag 0x20), `func_800212C8` ->
  `isBilinear` (0x400). Same for `GolMaterialSettings` (`color1/2`, `unk10-13`).
- `GolTexture`: `unk30` colorKey (accessors already say so), `unk34` param, `unk38` imageName;
  `func_80029260` -> `isBmp` (flag 8: `loadImages` picks `gBmpReader`), `func_80029254` -> `isTga`.
- `GolBmpFile` / `GolImgFile`: `unk40` width, `unk44` height, `unk48` stride, `unk68`
  paletteCount, `unkECC` dataOffset, `unkED0` imageSize, `unkED4` compression (0x80 = the
  archive's LZSS blocks), `unk8F0` blockBuffer (0x1000), `unk9C` keyReplaceColor.
- `GolFontBase`: `unk14` spaceWidth, `unk18` height, `unk1C` spacing, `unk20` glyphCount,
  `unk24` glyphs (`unk0` char, `unk2` x, `unkA` width), `unk28` flags, `unk2C` imageName,
  `unk34` colorKey, `unk38` color.
- `TiledSurface::unk46` -> `color`. `TextRenderer_Glyph::unk2` is always 0.
- Comments: `GolTextureSet::load`, `GolMaterialDatabase::load`, `GolImageDatabase::load`,
  `GolFontTable::load` could name their keywords after the tables (the keyword enums could be
  `include/ids/` constants).

Shared files:
- `docs/resources.md`: the sections above, per format. `docs/assets.md`: the three kinds.
- `tools/assets/tokens.py` / `files.py`: nothing needed.

## Open questions

- What `Flag100` (TDB 0x2D) meant to the PC engine (the ground-tile textures carry it).
- The blend factor and alpha function enumerations beyond the values the N64 code pins down.
- Whether any cinema loads a font table (`CinemaScene::loadFonts`) or a second IDB.
