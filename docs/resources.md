# Resource formats

The game's data is one archive, `game.jam`, the ROM's `jam` segment (`docs/rom_layout.md`):
11,329,696 bytes, byte-identical in `us` and `pal`. Every format below is read by code in `src/`;
the evidence for each field is that code. Tools: `tools/assets/` (outputs: `docs/assets.md`).

## LJAM archive

Read by `GolFileSource` / `GolDirEntry` (`src/main/gol_file_source.cpp`); `GolApp` opens
`game.jam`. The game asks for paths like `GAMEDATA\AUDIO\GENMIDI.WBK` and `findFile` walks them
one `\`-separated name at a time. All numbers are little-endian (the PC tools' byte order; the
reader assembles them byte by byte).

| Offset | Size | Field |
|---|---|---|
| 0x0 | 4 | magic `LJAM` (`open__13GolFileSource` checks it) |
| 0x4 | | the root directory table |

A directory table:

| Size | Field |
|---|---|
| 4 | file count |
| 20 × n | file entries: name (12 bytes, NUL-padded), data offset from the archive start, size |
| 4 | sub-directory count |
| 16 × n | directory entries: name (12 bytes), offset of its table |

The root holds one directory, `GAMEDATA`. Facts the rebuild depends on (`tools/assets/ljam.py`,
`config/jam/layout.tsv`):
- The 55 tables are contiguous, in depth-first order (a table, then its sub-directories' tables
  in entry order). They end at 0x141FC; `!!!!` fills up to the first data block at 0x14200.
- Names are 8.3, upper case, zero after the NUL. Within a directory the file entries are not
  sorted (44 of 55 tables).
- Data blocks start on 2-byte boundaries; the gap is one zero byte. The archive ends on a
  2-byte boundary.
- 4,056 file entries share 3,930 blocks: entries with the same name in different directories
  and the same bytes point at one block (`LTWATR.BMP` is in 11 directories). Files with equal
  bytes but different names have their own blocks. One empty file shares the offset of the
  block after it.
- The block order mostly follows the tree order, but not always (`TRACKS/WTRIVER/LT-FLOW.BMP`
  shares `TRACKS/SBBASIC`'s copy, which comes later), so the layout file records it.

`NOTHING.TXT` holds `09/03/99` and CR LF; no code reads it.

## Token files

27 of the 36 extensions (3,444 files) are token streams that `GolBinParser::nextToken`
(`src/main/gol_bin_parser.cpp`) reads; the format readers pull typed values from it through
`GolFileParser` (`expectToken`, `readInt`, `readFloat`, `readString`, `beginArray`). They are the
compiled form of the engine's text files: the extension registry in `n64_scene` still lists the
text extensions (`.tdf .mdf .adf .gdf .sdf .bdf .maf`), and the `ParrotToken` names are this
project's.

A stream is a sequence of tokens; the first byte says what follows. Numbers are little-endian.

| Byte | Token | Payload | The reader sees |
|---|---|---|---|
| 0x02 | string | NUL-terminated (the reader takes at most 63 bytes) | string |
| 0x03 | float | f32 | float |
| 0x04 | int | s32 | int |
| 0x05 / 0x06 | `{` / `}` | | |
| 0x07 / 0x08 | `[` / `]` | | |
| 0x0B | signed byte | u8 | int (read unsigned: the reader does not sign-extend) |
| 0x0C | byte | u8 | int |
| 0x0D | short | s16 | int |
| 0x0E | unsigned short | u16 | int |
| 0x0F | fixed 4.12 | s16 | float, value / 4096 |
| 0x10 | fixed 11.5 | s16 | float, value / 32 |
| 0x11 | short float | s16 | float, value |
| 0x12 | normal byte | u8 | float, value × (1/127) |
| 0x13 | extended keyword | u16 | keyword (≥ 0x100) |
| 0x14 | repeat | u16 count, then a token type (0x13 + u16 allowed) | count × that type, payloads only |
| 0x15 | array | s32 | `[`, int, `]`, `]` (`sArrayTokenSequence`) |
| 0x16 | struct definition | id (0x17–0x26), member count, member types | nothing; defines the struct |
| 0x17–0x26 | struct | the members' payloads in order | the members as tokens |
| other | keyword | | keyword: the format's section and field ids, from 0x27 up |

A struct definition lists member token types (value types, keywords, punctuation); a struct
token then supplies only the members' payloads. A repeat of a struct type gives `count`
instances. Struct definitions last until the parser is closed (`GolBinParser::close` calls
`GolFileParser::init`, which clears them). The longest string in the archive is 59 bytes. The same field can be any numeric token: a vertex is
a struct of `q0 q0 q0 q12 q12 u8 u8 u8 u8` where its numbers fit, else plain floats and ints.

### The original compiler

`gol_bin.compile_tokens(tokens, ext)` turns plain values (keywords, i32, f32, strings) into the
original bytes of all 3,444 files (`gol_bin.py check`):

- Each format has a fixed set of structs (`gol_bin.STRUCTS`: GDB, ADB, SDB, BVB, BDB, WDB, MDB,
  TDB). They are tried on every token, not only where they are meant: an ADB's times, counts
  and frame numbers all become its one-`i16` struct, four offsets between -1 and 1 a rotation's.
- A struct's tokens are matched one by one with every struct still possible; the longest one
  completed is written. When none completes, all the tokens read so far are written plain, the
  one that failed included, and matching starts after them. (So after a vertex that does not
  fit, its colour is `38 (34 5 255)` or `(38 34 5) 255` depending on which number failed.)
- A number fits a compact type by its range; fixed-point types truncate the fraction. `n8` takes
  -1 < v <= 1 (no file has -127, and one offset of -1.0 is `q5`).
- A run of 4 or more units of one type is a `repeat`; a struct is defined once, just before the
  run of equal units that precedes its first use.

The common shapes: `key [ n ] { ... }` for a list of n items (`beginArray`), `key value` for a
field, `{ key value ... }` for a record. Keyword values are per format; OBB reuses the same
values in different places with different meanings (its keyword table, below).

### Text form

`tools/assets/gol_bin.py dump FILE` prints a token file as text, `build` turns the text back
into the same bytes (`extract.py tokens` checks every file). One keyword per line, blocks
indented:

| Text | Token |
|---|---|
| `Name` / `k2a` | keyword (named from `tools/assets/keywords/<EXT>.tsv`, else hex) |
| `x0123` / `Name!` | extended keyword (0x13) |
| `"text"` | string (`\"`, `\\`, `\xNN`) |
| `12` | int; `1.5` float (shortest form that gives the same f32) |
| `7u8`, `7i8`, `-3i16`, `3u16` | byte, signed byte, short, unsigned short |
| `0.25q12`, `1.5q5`, `-3q0` | fixed 4.12, fixed 11.5, short float: the value the game sees |
| `64n8` | normal byte, the raw byte (the game sees 64/127) |
| `{ } [ ]` | punctuation |
| `def 18: k29 i32 i32 ;` | struct definition |
| `(18: k29 1 2)` | struct instance: the members' values, keyword members by name |
| `repeat N u8: ...` / `repeat N s18: (18: ...) ...` / `repeat N array: ...` ... `end` | repeat |
| `array 5` | array token |

Keyword tables (`tools/assets/keywords/<EXT>.tsv`): `value, name, context, status, evidence`.
The generic dump uses the rows with an empty context; a format whose values mean different
things in different places gives each place a context (OBB: `VAR`, `op`, `AS`, `MS`, `EV`;
ODB's animation-state table uses OBB's `AS` names). Names come from the reader's code
(`tentative`) unless the game has them (`confirmed`): the game's only keyword strings are OBB's
`gObbKeywords` (540 names, `src/seg2/obb_loader.cpp`), which also name SRB's sound ids and ODB's
animation states.

## Formats at a glance

| Ext | Files | What | Reader | Keywords named (confirmed) | Section |
|---|---|---|---|---|---|
| BMP | 473 | image: CI4/CI8, LZSS blocks | `GolBmpFile::readHeader` | (binary) | images |
| TDB | 263 | texture set | `GolTextureSet::load` | 8 | images |
| MDB | 263 | material database | `GolMaterialDatabase::load` | 42 | images |
| IDB | 1 | cinema image database | `GolImageDatabase::load` | 6 | images |
| FDB | 1 | font table | `GolFontTable::load` | 7 | images |
| GDB | 615 | model: vertices, faces, command list | `GolModelBase::load` | 12 | models |
| SDB | 494 | skeleton | `GolSkeletonBase::readBlock` | 4 | models |
| ADB | 492 | animations | `GolAnimationTable::load` | 12 | models |
| ODB | 425 | object data: animation states, parts | `Odb_Read` | 172 (143) | models |
| BVB | 32 | collision volume | `GolBoundingVolume::load` | 7 | models |
| BBB | 23 | per-bone boxes | `Bbb_Read` | 1 | models |
| BDB | 17 | track BSP tree | `BspTree::load` | 5 | models |
| LDB | 118 | level and UI screen database | `Ldb_Read` | 121 | levels |
| OCB | 109 | object descriptions | `Ocb_Read` | 88 | levels |
| SCB | 29 | route: houses | `Scb_Read` | 5 | levels |
| UDB | 3 | level list | `Udb_Read` | 36 | levels |
| PGB | 1 | ground types | `Pgb_Read` | 17 | levels |
| DMB | 1 | demo recording | `Dmb_Read` | 36 | levels |
| EDB | 1 | effect database | `Edb_Read` | 35 | levels |
| HDB | 1 | headline lists | `Headline_LoadLists` | 20 | levels |
| HLB | 2 | headline texts | `Headline_LoadPage` | 1 | levels |
| OBB | 251 | object behaviour script | `Obb_Load` | 562 (540) | scripts |
| CDB | 9 | movie set | `GolMovieSet::load` | 22 | scripts |
| CEB | 9 | cinema scene | `CinemaScene::load` | 64 | scripts |
| WDB | 16 | cinema world | `World::load` | 37 | scripts |
| WBK, PTR | 22 + 22 | libmus wave and pointer banks | `MusSoundBank::load`, `MusAudioDriver::init` | (binary) | audio |
| BIN | 57 | libmus song | `MusSong::load` | (binary) | audio |
| BFX | 21 | libmus effect bank | `MusSoundBank::load` | (binary) | audio |
| SMB | 14 | a sound set's effect names | `SfxSet_ReadSmb` | 4 | audio |
| SPB | 1 | named sounds | `SfxRegistry_ReadSpb` | 9 | audio |
| SRB | 253 | an object's sound bank | `SfxBank_ReadSrb` | 103 (71) | audio |
| MBK | 8 | text: song list (`GAMEMSC.MBK`; the movie ones unread) | `MusMusicBank::readSongNames` | (text) | audio |
| SBK | 8 | text: sample names (unread) | | (text) | audio |
| TXT | 1 | `NOTHING.TXT` (unread) | | (text) | |

## Readers without files

Two seg3 readers load formats the archive has no file of: `ParticleEffectSet` sets the extension
`.emb` (emitter descriptions, `EmitterDesc::parse`: keywords 0x27..0x35) and `MaterialAnim`
`.mab` (`readTracks`: 0x27..0x2A). `CinemaScene` loads them per `.emb` set name; no CEB names one.

## Images, textures, materials, fonts

Formats: BMP (473), TDB (263), MDB (263), IDB (1), FDB (1), and the fonts built from them.
Tools: `tools/assets/_texture.py` (decoder and resolvers, used by the model converters),
kinds `textures`, `materials`, `fonts`; keyword tables `tools/assets/keywords/{TDB,MDB,IDB,FDB}.tsv`.
Every name below is tentative (no strings in the game name these keywords), evidence is the
reader function given.

### BMP: the engine's image format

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
- Blocks hold at most 1000 bytes (the reader's block buffer `blockBuffer` is 0x5DC bytes; LZSS
  input goes to its end, the output to its start); 403 files have only LZSS blocks, 70 also
  raw ones. Every block but the last is 1000 bytes; a block is raw exactly when LZSS would not
  shorten it.
- The original encoder is recovered (`tools/assets/_lzss.py`, evidence in
  `research/assets/lzss.md`): greedy matches found in a red-black tree of the block's positions
  (273-byte keys, first strictly longer node on the walk from the root), lengths 18-20 cut to
  17, comparisons reading past the block into the tool's never-cleared 1000-byte buffer
  (images encoded in archive order; `config/jam/bmp_buffer.tsv` patches it in four places).
  It reproduces all 1,058 blocks.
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
Rebuild (`tools/assets/rebuild.py textures`): PNG back to BMP, 473/473 byte-identical.
For models: `_texture.texture(bmp, tdb_entry)` gives the surface as the game builds it (flipped
when the TDB says Flip), so glTF UVs (s/w, t/h) map directly; with the upright PNGs use
v = 1 - t/h for flipped textures.

### TDB: texture set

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
| 0x29 | Param | int into `param`, flags 1; nothing reads it on N64 | none |
| 0x2A | Bmp | flags 8, clears 0x10: `loadImages` reads with `gBmpReader` | all 494 |
| 0x2B | Tga | flags 0x10, clears 8: `gTgaReader` (without 8) | none |
| 0x2C | ColorKey r g b | flags 0x20, `colorKey`: transparent colour | 254 |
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
Rebuilt from that JSON (`rebuild.py materials`, with MDB and IDB; 527/527 byte-identical): the
keyword list in order plus `color_key`/`param`; struct encoding as the exporter did (`ColorKey`).

### MDB: material database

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
| 0x30-0x37 | AlphaFunc0-7 | | the function (`alphaFunc`); 0 and 6 take no ref; ignored on N64 | 0 |
| 0x38 | Blend | src dst | 0x2100, clears 0x1200: blended render modes | 0 |
| 0x39-0x43 | blend factors 0-10 | | `srcBlend`/`dstBlend`; 0 Zero, 1 One (the defaults), 6 SrcAlpha and 8 InvSrcAlpha (`importFrom` uses 6/8 for keyed textures; 6 with 1 is additive in `emitMaterial`) | 0 |
| 0x44 | Bilinear | | 0x400, clears 0x800: `G_TF_BILERP` (default) | 166 |
| 0x45 | PointFilter | | 0x800, clears 0x400: `G_TF_POINT` | 0 |
| 0x46 | Opacity | int | 0x1200, clears 0x2100; `dstBlend`: fog colour alpha, render mode blending by it | 77 |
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

### IDB: image database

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
| 0x2C | Color r g b | `TiledSurface::color` (default white) | 0 |

Named 6/6. One file, `MOVIES/TITLES/INTRO-01.IDB`: `MIDWAY` and `LEGAL` (the title screens).
Converter: `materials/GAMEDATA/MOVIES/TITLES/INTRO-01.IDB.json`.

### FDB: font table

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
| 0x2A | ColorKey r g b | flags 0x20, `colorKey` | 0 0 0 |
| 0x2B | Chars [ ... ] | `readCharList`: one-character strings or ints (u16), the glyphs after the space in image order | 62 |
| 0x2C | Spacing n | `spacing` (`getSpacing`) | 1 |
| 0x2D | Color r g b | `color` (`getColor`, default white) | |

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

### The text drawer's fonts (FONTS/)

`init__12TextRendererll` (`src/seg2/text_renderer.cpp`) loads up to three fonts from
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


## Models, skeletons, animations, object data, collision

Formats GDB, SDB, ADB, ODB, BVB, BBB, BDB: all token files (`docs/resources.md`). Readers that
replay the game's parsers: `tools/assets/_model.py`; converters: kinds `models` and `volumes`;
glTF writer and checker: `tools/assets/_glb.py`; keyword tables
`tools/assets/keywords/{GDB,SDB,ADB,ODB,BVB,BBB,BDB}.tsv`. Every file of the seven extensions
parses, converts and round-trips (`gol_bin.py check`) with the names.

Common facts (each section below relies on them):
- **Axes.** The game's world is z up: `TrackObj::load` sets entities to forward (1, 0, 0), up
  (0, 0, 1); `GolOrientedEntity::setOrientation` builds rows forward, up x forward, up (right
  handed); track bounds and ODB parts have small z and large x/y. The converters keep the
  game's numbers under a root node rotated -90 degrees about x (glTF is y up).
- **Matrices are row-vector** (`GolTransform`: row 3 is the translation, `transformPoint` is
  v * M, world = local * parent). `GolTransform::setRotation` fills M with the standard
  column-vector matrix of q (normalised by 2/|q|^2), so a point is rotated by the *conjugate*
  of the stored quaternion. A glTF rotation is therefore (-x, -y, -z, w). Checked on the data:
  with the conjugate, skinned meshes close their seams between bones (AAEYE 13 coincident
  cross-bone vertex pairs vs 0, ACBOSS 50 vs 12, ASTELE 18 vs 12).
- **Model sets.** `TrackObj::load` (src/seg2/track_obj.cpp) loads one stem through
  `TrackObjManager` (`acquireTextures` TDB, `acquireMaterials` MDB, `acquireSkeleton` SDB (+BBB
  with description flag 0x400), `acquireAnims` ADB (the description's first part name with
  flag 0x2000), `acquireBdb` BDB, `acquireModel` GDB, `acquireBoundingVolume` BVB), per the
  part bits 0x4/0x2/0x10/0x20/0x40/0x1/0x200; the directory is `TrackObj\<first letter>`
  (`GameObjectManager::makeObject`). Cinema worlds load the same formats by name through
  `N64Scene::loadResources` (`.gdf/.sdf/.adf/.bdf` names; the binary parser swaps the
  extension), the font renderer its glyph quads from `FONTS/` (`TextRenderer`, material tables
  replaced per glyph), the effects their models from `FX/` (`EffectMaster::loadResources`).
- **Stems** (archive): 217 GDB+SDB+ADB+ODB, 151 the same with MDB+TDB, 79 GDB+SDB+ADB, 58 GDB
  only, 35 GDB+MDB+TDB, 23 with a BBB, 21 SDB+ADB without a GDB, 17 track worlds
  GDB+BDB+MDB+TDB, 17 BVB+MDB+TDB, 16 GDB+ODB, 15 BVB+GDB+MDB+ODB+TDB, and 4 rarer mixes: 636
  model sets.

### GDB: model (615 files)

Read by `GolModelBase::load` (src/main/gol_model_base.cpp) with `N64Model`'s vertex readers
(src/main/n64_model.cpp, n64_*vertex_array.cpp); `N64Model::load` then computes the bounds and
the display-list size. Callers: `TrackObjManager::acquireModel` (`<name>.GDB`, shared or own
copy by `desc->ownModel`), `N64Scene::loadResources`; `GolModelMaterialTable::load` reads only the
material table of a `.gdb` (`N64Scene`'s material tables).

| Keyword | Name | Layout | Field |
|---|---|---|---|
| 0x27 | Material | `[n] { "name" ... }` | material table: `GolModelMaterialTable::read`, each name (8 chars) looked up on the device (`findMaterial`; asserts when missing) |
| 0x2A | ColorVertices | `[n] { x y z s t r g b a ... }` | `N64ColorVertexArray`: x y z as (s16), s t as (s16)(f * 127 * 32) (s10.5), RGBA bytes. Every GDB |
| 0x28 | TexVertices | `[n] { x y z s t ... }` | `N64TexVertexArray`, colour 255. Unused |
| 0x29 | LitVertices | `[n] { x y z s t nx ny nz ... }` | `N64LitVertexArray`, normal (s8)(f * 127). Unused |
| 0x34 | Vertices | `[n] { x y z ... }` | `GdbVertexArray` floats. Unused in GDB (BVB's form) |
| 0x2D | Faces | `[n] { a b c ... }` | `GdbModelIndexArray`: vertex-*buffer slots* (0..31), not vertex indices |
| 0x2E | Commands | `[n] { ... }` | `readCommands`, below |
| 0x33 | Scale | float | `scale`: the entity matrix is scaled by it (`getLodMatrix`, `getMatrix34Scaled`, bounds). All but `TRACKS/SBBASIC/SBBASIC.GDB` |

Commands (`readCommands`, one 32-bit word each, top nibble the opcode):

| Keyword | Name | Args | Word | Drawn by `buildDisplayList` |
|---|---|---|---|---|
| 0x31 | LoadVertices | slot start count | 0x0: slot<<22, (count-1)<<16, start (slot < 32, slot+count <= 32) | `gSPVertex` vertices start.. into the buffer at slot |
| 0x2D | Faces | start count | 0x1: count<<16, start (count < 256) | faces start.. as G_TRI1/G_TRI2 |
| 0x27 | Material | index | 0x4 | `emitMaterial(materialTable[index])` |
| 0x32 | Bone | index | 0x5 | skinned lists: `gSPMatrix(bones[index])` if index < bone count |
| 0x2F / 0x30 | PushBone / PopBone | index / - | 0x5 (a 10-deep stack) | unused in the archive |
| (none) | | | 0x6 | end (`allocFacesAndCommands__12GolModelBaselUl` writes it) |

A bone word is held until the next other command (consecutive ones overwrite). In the archive:
27,216 words (10,310 loads, 9,522 face runs, 4,107 bones, 3,277 materials); up to 3,860
vertices and 2,521 faces per model. 340 GDBs have bone words (all with an SDB of the same stem,
every bone index in range, the first bone before the first load); 133 more have an SDB but no
bone words (rigid mesh, the skeleton only animates); 142 have no SDB.

Skinning: vertices are stored in the space of the bone selected when they are loaded, and the
bone matrices are the bones' world matrices without an inverse bind
(`N64Skeleton::buildBoneMatrices`), so the bind pose is the SDB pose. Texture coordinates: the
material sets `gSPTexture` scale = width << 9 (width/128), so texel = st/32 * width/128 and
UV = st / 4096 (1.0 spans the texture, t = 0 is the surface's row 0). Culling: back faces
(`G_CULL_BACK`, n64_render_context.cpp).

**Converter** (`models`): a glb per model set, `<dir>/<STEM>.glb` + `.json`: one primitive
per material run, positions in model units under `<STEM>.model` (scale = Scale), COLOR_0,
TEXCOORD_0 = st/4096, a skin when the GDB has bone words (JOINTS_0 = the loading bone,
positions moved to the bind pose, inverse bind matrices from the SDB; joint 0 is the model
root for vertices loaded before any bone word; none are). Materials: named after the GDB
table, resolved in an MDB (the set's own, then the directory's, then TRACKOBJ/S's house and
generic sets, then any: 383 own, 319 same directory, 124 GENERIC, 17 SSSUBS, 7 MFONTS for the
FONTS quads; the device's real search order is the load order, so a name defined in two sets
may resolve differently in game), textured through `_texture.py` (341 of 850 materials have a
texture), alpha from the MDB flags (0x40 MASK at alpha_ref/255, 0x100 BLEND, 0x1000 BLEND with
dst_blend/255: tentative), NEAREST sampling for flag 0x800.

### SDB: skeleton (494 files)

Read by `GolSkeletonBase::load` / `readBlock` (src/seg2/gol_skeleton_base.cpp) into
`N64Skeleton` (src/main/n64_skeleton.cpp); callers `TrackObjManager::acquireSkeleton`,
`N64Scene::loadResources`.

```
Bone [n] {
  Bone "name" { Position x y z  Rotation x y z w  Parent "name" }   # each optional
  ...
}
```

| Keyword | Name | Field |
|---|---|---|
| 0x27 | Bone | the list (top level) and each entry; a later top-level block would replace the skeleton |
| 0x28 | Position | local translation (`setPosition`, row 3) |
| 0x29 | Rotation | quaternion x y z w (`setRotation`; not unit in some files, e.g. SACAT's root has |q| = 0.5: normalised) |
| 0x2A | Parent | the parent's name; must be an earlier bone (parseError 0xE) |

1 to 59 bones. Bone order is the index the GDB's Bone words and the ADB's tracks use. Names
are 8 characters (GolNameTable).

**Converter**: bones as glTF nodes (translation, conjugated rotation) under `<STEM>.model`; JSON
`skeleton` with the stored values. 21 SDB+ADB sets have no GDB (skeleton and animations only).

### ADB: animations (492 files)

Read by `GolAnimationTable::load` (src/main/gol_animation_table.cpp), `CmbModelPartTrackData::
read` (cmb_model_part_track_data.cpp), `CmbModelPartData::read` (cmb_model_part_data.cpp);
callers `TrackObjManager::acquireAnims` (scales each Position by 0.8 unless the description
has flag 0x8000), `N64Scene::loadResources`. Played by `GolAnimatedEntity`
(src/main/gol_animated_entity.cpp: `poseSkeleton`, `update`, `playAnim`).

```
TrackData {
  Offsets [n] { x y z ... }          # Vec3f
  Rotations [n] { x y z w ... }      # Quat4b: (s8)(f * 127) each (the files use n8 bytes)
  Times [n] { t ... }                # u16 key frames
}
Tracks [n] { rotStart rotTimeBase rotCount offsetStart offsetTimeBase offsetCount ... }
Anim [n] {
  Anim "name" { Frames n LoopFrames n Speed n Velocity x y z Position x y z Bounds x y z r Tracks base }
}
```

| Keyword | Name | Field |
|---|---|---|
| 0x27 | TrackData | the key arrays |
| 0x28/0x29/0x2A | Offsets / Rotations / Times | keys; a track's keys are a run of each |
| 0x2B | Tracks | top level: the tracks; in an Anim: `field20`, its first track (track base + bone index) |
| 0x2C | Anim | the list and each entry (name, 8 chars; `GolNameTable`) |
| 0x2D | Frames | `field24`: a non-looping play stops at Frames - 1 |
| 0x2E | LoopFrames | `field26`: the loop length (`wrapValue`); Frames + 1 in all 1,696 |
| 0x2F | Speed | speed = n * 0.001: key frames per millisecond (`update` adds dt * speed; dt is in ms, cf. `RoundClock::update`); 30 in 1,695, 15 in one |
| 0x30 | Velocity | the entity's velocity while it plays (`setAnim`) |
| 0x31 | Bounds | centre, radius (`updateBounds`) |
| 0x32 | Position | the entity's target point (`setAnim`) |

Sampling (`sampleOffset`/`sampleRotation`): the first key later than the time; linear offsets,
`quat_nlerp` rotations (shortest way, not normalised; `setRotation` normalises); before the
first key and after the last the value runs from the last key to the first over
LoopFrames - (last - first) frames. The file's rotation bytes lose up to a unit on the way in: the
reader's float × 127 is truncated (26 becomes 25). Offsets the exporter wrote as `n8` bytes are read
unsigned, so a small negative one arrives near 2 (-0.04 as 1.98): 9 files have such keys (LEFTBAR,
RIGHTBAR, SBUTTON, SRBUTTON, SORCAR, ACBOSS, ACFORC, HSANKR, PULSE2). A track with no keys of a kind leaves the bone's current
value (the previous animation's pose, not the SDB's). 35 tracks have equal key times (the inner
keys of such a run are never sampled). 152 animations have no keys at all (UI placeholders
named `noname`/`a0`).

**Converter**: a glTF animation per animation with keys (1,544), channels per bone, times =
key / Speed seconds, wrap keys added at 0 and LoopFrames, quaternions conjugated and sign
aligned; equal-time runs keep their first key and their last 1/1000 frame later. The JSON has
every animation with its keys per bone as the exporter wrote them and the fields above, and builds the
file back (`_model.write_adb`). The key arrays follow from the per-bone keys: the tracks are in
animation, then bone order, and each takes its rotations, their times, its offsets and their times
from the first place the array already has that run, else appends it (`pool_tracks`; an empty array
gets one unused key). The exporter compared the keys before rounding them, so 17 files share fewer
than the rounded keys allow: `rotAt`/`posAt` on those tracks give the file's place.

### ODB: object database (425 files)

Read by `Odb_Read` (src/seg2/odb_reader.cpp) into `OdbFile` (include/types/odb_file.h), through
`GameObjectManager::getOdb` (shared by name), called by `GameObjectManager::makeObject` (a
scripted object's parts) and `AnimWorldObject::load` (each part's table).

```
AnimStates [n] { AS_xxx ... }        # 425 files
Parts [n] { { Name "desc" Value 0 Position x y z Forward x y z Up x y z } ... }   # 19 files
```

| Keyword | Name | Field |
|---|---|---|
| 0x2C | AnimStates | entry i: the animation-state keyword of ADB animation i (`TokenList::setAt(token, i)`); the game finds an animation with `data->indexOf(state)` (`ui_model_item`, `ui_command_item`, `game_settings`; scripts set states) |
| 0x2D | Parts | child objects: `makeObject` makes one per record (`gObjectDescDb->find(name)`, position, orientation) and attaches it |
| 0x2E | Name | the child's object description (8 chars) |
| 0x2F | Value | `OdbRecord::value`, 0 in every file; use unknown |
| 0x30 / 0x31 / 0x32 | Position / Forward / Up | the child's place (world units, relative to the object) |
| 0x2B | Ignored | an empty case in the reader; unused |

The table's keywords are the OBB animation-state values (`gObbKeywords`' `AS_` names, context
`AnimState` in ODB.tsv: 144 confirmed): the ADB animation at the same index has the matching
name in every set (AS_MOVE "move" 101, AS_IDLE "idle" 184, AS_HIT1 "hit1" 118, AS_A0 "a0" 133
...). Values 0xB7-0xCC are UI states not in `gObbKeywords`; named after their ADB animations
(tentative: AS_PRESS, AS_NORMAL, AS_GETFOCUS, AS_INFOCUS, AS_UNFOCUS, AS_RTOUT ... used by
`ui_command_item` 0xC1-0xC4, `ui_model_item` 0xB7/0xBD/0xBF). 0xBC never appears. Seven UI
ODBs have a string `"noname"` as the only entry: `nextToken` then returns the token type
(2), so the table holds 2. In the generic dump the table's entries print as raw `kNN` (the
structural names take the empty context; 0x2C-0x32 would collide).

**Converter**: in the model set's JSON (`odb.animStates` with names, `odb.records`), and the
records as empty nodes `<STEM>.odb/<name>` (world units, orientation from forward/up). The
names come from OBB.tsv's context `AS` (worker S: `GameObject::enterBehavior` plays the
animation whose table entry is the behaviour state's AnimationState), then ODB.tsv's
`AnimState` rows for the UI states; the glTF animations are named `<state>/<name>`
(`AS_MOVE/move`) and the JSON animations carry `state`.

### BVB: bounding volume (32 files)

Read by `GolBoundingVolume::load` (src/seg2/gol_bounding_volume.cpp) via
`TrackObjManager::acquireBoundingVolume` (part bit 0x200): 15 TRACKOBJ objects (roofs, ramps,
tents) and every track's `COLLIDE.BVB` (17).

| Keyword | Name | Field |
|---|---|---|
| 0x27 | Materials | `GolModelMaterialTable::read`: MDB names (grass, sand, water, reset, dirtroad ...): a ray hit reports the face's material |
| 0x34 | Vertices | `GdbVertexArray` floats |
| 0x2D | Faces | v0 v1 v2 material |
| 0x8E | FixedNodes | front back (-1 solid, -2 empty, else a node) nx ny nz (ints / 2^30) faceStart faceCount; all 32 files |
| 0x8B | Nodes | the float form: front back (int, 0x8C Solid, 0x8D Empty) nx ny nz d faceStart faceCount; d is read and dropped; unused |

A node's plane passes through its first face's first vertex (`rayTest`, `containsPoint`). Nodes are
numbered in pairs as their parent is made, front side first; faces follow the order nodes first
use them. The tree cuts faces at its planes (within 1e-4 to 1e-5 units) but lists them whole: a cut
face is in the run of a node on each side (up to 28 nodes). A side without faces is Solid in front
and Empty behind, or Solid behind too when the node has faces that look both ways. `containsPoint`,
the only reader of these, has no caller. The splitting face is nearly always among those that cut the
fewest others, from a sample of the faces.
**Converter** (`volumes`): JSON (all fields) and a glb of the mesh, one coloured primitive
per material.

### BBB: per-bone boxes (23 files)

`Bbb_Read` (src/seg2/bbb_reader.cpp) via `TrackObjManager::acquireSkeleton` when the object
description has flag 0x400: `Boxes [n] { minx miny minz maxx maxy maxz ... }`, one box per
skeleton bone in the bone's space and model units (`WorldObject::collideParts`,
`GameObject::showDebugBoxes`). Every file has as many boxes as its SDB has bones.
**Converter**: JSON and a glb of the bind-pose skeleton with a box under each bone.

### BDB: BSP tree (17 files, one per track)

`BspTree::load` (src/seg2/bsp_tree.cpp) via `TrackObjManager::acquireBdb` and
`N64Scene::loadResources`; the track's world model is drawn leaf by leaf
(`GolBspModelEntity`, `N64Model::buildNodeDisplayList`).

| Keyword | Name | Field |
|---|---|---|
| 0x27 | Nodes | the node list |
| 0x28 | Split | parent front back (negative: none) nx ny nz d; front when n.p + d >= 0 |
| 0x29 | Leaf | parent first count bound visStart visCount: commands first..first+count of the GDB, bounds index (-1 none), run of VisibleLeaves |
| 0x2A | LeafBounds | min xyz, max xyz (`Frustum_TestBox`) |
| 0x2B | VisibleLeaves | node indices (`cullFrustumVis`) |

In every file the leaves' runs cover the GDB's command list exactly once, in node order, and each
stands alone: it selects its materials (once each) and loads its vertices. Planes and boxes are in
world units (the GDB's coordinates times its Scale). Triangles were cut at the planes (they reach at
most 0.6 units over, 1.3 in SBBASIC), boxes are the leaf's exact bounds, leaf i has box i. The
visible lists are mostly a matter of distance (no pair listed is more than 185 units apart, few under
80 are missing), not quite symmetric, and in no order by distance; without the block the game walks the
tree instead (`cullFrustum`).
**Converter**: JSON (nodes, bounds, visible lists, coverage) and a glb with the GDB cut into
one mesh per leaf (`leaf<i>.mesh`, the material in effect carried over) and each leaf's box as
lines.

### Outputs

| Kind | Writes | Count |
|---|---|---|
| `models` | `models/GAMEDATA/.../<STEM>.glb` + `.json`, `index.tsv` | 636 sets: 615 meshes (340 skinned), 494 skeletons, 1,544 glTF animations, 341 textured materials (43 MB) |
| `volumes` | `volumes/GAMEDATA/.../<FILE>.glb` + `.json`, `index.tsv` | 72 files (32 BVB, 23 BBB, 17 BDB) |

Every glb passes `_glb.check` (chunks, views, accessor sizes and min/max, index and joint
ranges, increasing animation times, unit rotations).


## Levels, game data, headlines

The formats here are all token files (`docs/resources.md`, token files); each section below
gives the reader, the files, the layout as the reader takes it and what the converters write.
Keyword tables: `tools/assets/keywords/<EXT>.tsv` (every name `tentative`: the game has no
keyword strings for these formats). Readers replayed: `tools/assets/_ldb.py` (LDB),
`tools/assets/_formats.py` (the rest), both on `tools/assets/_gamedata.py`'s strict parser.
Kinds: `levels`, `gamedata`, `headlines` (`tools/assets/extract.py <kind>`).

Reader conventions that matter for every format (`src/main/gol_file_parser.cpp`):
`expectToken(t)` consumes one token and never checks it; `readInt`/`readFloat` take the next
token and keep the last value when it is of the other type; `beginArray` is `[ n ] {`. Readers
skip tokens with bare `nextToken()` calls, so several keywords are "markers" whose value the
reader never tests (named here from what follows them). The converters are stricter than the
game: a token of the wrong type fails the file.

### How the files are found

| File | Loaded by | Path |
|---|---|---|
| level list | `GameSession::create` by `gGameSettings->difficulty`; `GameSettings` (re-read, `create` 0) | `LEVELS\EASY.UDB`, `MEDIUM.UDB`, `HARD.UDB` |
| level database | `LevelTable::load` (`Ldb_Read(path, this, 0, 1)`) | `levels\<name>.LDB` (`.LDF` when `GameContext::binaryFiles` is 0: the text build); `<name>` is the UDB's 0x29, "Empty" without level data |
| level route | `Route::load` (`Scb_Read`) | `levels\<name>.scb` |
| object descriptions | `GameSession::create` → `ObjectDescDb::load(name, 0x4100)` | `LEVELS\<level>.OCB` (`GameSubContext::levelName`), `LEVELS\<page>.OCB` in state 3 (`gHeadlineDb->pageName`), `EMPTY.OCB` without a level, `CHARDEFS.OCB` when `useCharDefs` (not in the archive) |
| UI descriptions | `GameSession::create` → `loadFromDir("UI", ..., 0x200)` | `UI\IGUIDEFS.OCB` (state 5), `LEVELMAP` (4), `PAPER` (3), `CINEMA` (6), `MEMCARD` (7), else `UIDEFS` |
| UI databases | `UiLevelDb::load("UI", file)` from the state's `enter` | `UI.LDB` (FrontEndState), `MT.LDB` (LevelState), `PREGAME.LDB` (PregameState), `PAPER.LDB` (PaperState), `CINEMA.LDB` (CinemaState), `MEMCARD.LDB` (MemcardState); in game also `UiLevelDb::loadHudDb` |
| HUD database | `UiLevelDb::loadHudDb` by `gLevelHudTypes[level]` | `UI\ALIEN BRAIN DYNAMITE FLAG FIRE ZOMBIE FROG MBOX ANIMAL .LDB` (types 1..7, 9, 10) |
| headline scene | `PaperState::enter` (`WorldLevelDb::load`) | `LEVELS\<page>.LDB` (`gHeadlineDb->pageName`, the HLB's scene name) |
| ground types | `GameSession::create` → `GroundTable::load` | `LEVELS\GROUND.PGB` |
| demo | `GameSession::create` when `GameSubContext::playingDemo` | `demos\<demoName>.DMB` (`Dmb_Read` adds `.DMB`, returns quietly when missing) |
| effects | `EffectMaster::init` (directory `OBF`) | `Master.EDB`; resources from `FX\` (`loadResources`) |
| headline lists | `HeadlineDb::load` → `Headline_LoadLists` | `UI\headline.hdb` |
| headline texts | `HeadlineDb::loadPage` → `Headline_LoadPage` | `UI\HEADLINE.HLB`, `UI\GENERAL.HLB` |

`SessionRunner::begin` passes `"paperboy.udb"` to `GameSession::create`, which never uses it:
there is no such file.

### LDB: level and UI databases (118 files)

`Ldb_Read(path, section, link, a3)` (`src/seg2/ldb_reader.cpp`) reads a `LevelDb` section and
hands each new `ObjectRecord` to the section's `createObject(rec, a3)`: `LevelTable` and
`WorldLevelDb` make game objects (`GameObjectManager::makeObject`; `WorldLevelDb` then poses
them), `UiLevelDb` makes UI elements (`UiManager::buildElements`). With `link` the object
descriptions are linked afterwards (`ObjectDescDb::func_800F4D48`).

Files: `LEVELS\` 102 (29 levels including `EMPTY`, 73 headline scenes `Z*`), `UI\` 16 (6 state
databases, 9 HUD databases, `TUTOR.LDB`).

Top level, until 0x33 (any other keyword is a parse error):

| Keyword | Name | Operands | Into |
|---|---|---|---|
| 0x27 | SourceFile | string | `LevelDb::sourceFile` ("game.LDF", "UI.LDF": the text file it was built from) |
| 0x28 | LevelName | string | `levelName` ("Level1", "Menu1") |
| 0x29 | Description | string | `description` ("Sample LDF File" in every file) |
| 0x2A | Date | string | `date` ("7/28/98") |
| 0x2B | (none) | string | skipped; no file |
| 0x2C | TextureFile | string | `textureFile` ("game.TDF") |
| 0x2D | SkippedRecords | `[n] {` n × `{` 0x2E..0x31, or 0x32 string int, `}` `}` | dropped (`Ldb_SkipRecords`); no file |
| 0x91 | Colors | `[n] {` n × r g b `}` | `UiCommandRegistry` colours; no file |
| 0x66 | Commands | `[n] {` n × name, event keyword, key keyword `}` | `UiCommand`: run by name and event, the key selects the handler (`gUiCommandHandlers`) |
| 0x95 | Camera | `{` 9 floats `}` | `LevelDb` 0x1C, 0x34, 0x28 (position, direction, up; name a guess); 107 files |
| 0x33 | Objects | `[n] {` n × `{` object `}` `}` | the object list; ends the file |

An object is a run of keywords until `}` (`Ldb_ReadObject`):

| Keyword | Name | Operands | Into |
|---|---|---|---|
| 0x34 | Id | string, int | the string is skipped; the int is `ObjectRecord::id` → `GameObject::recordId`, the number SCB house keys and `ObjectDescDb::findObject` match |
| 0x35 | (none) | one token | skipped; no file |
| 0x36 | Desc | string | `desc`: the OCB description of that name, marked used |
| 0x37 / 0x38 / 0x39 | Position / UpVector / Direction | 3 floats | `setPos`, `setUp`, `setDir`; no file (0x3A is used) |
| 0x3A | Placement | 9 floats | position, direction, up (`setPos`, `setOrientation`) |
| 0x3B | Script | string | `script`: the OBB used instead of the description's (386 objects) |
| 0x3C | (none) | int | `unk4B`; 0 (three objects 6), no reader found |
| 0x3D / 0x3E | PoseAnim / PoseTime | int | `poseAnim`/`poseTime` → `ScriptedObject::setPose(anim, seconds)` (WorldLevelDb only) |
| 0x3F | Scale | float | `unk40`, default 1.0, never read (name a guess) |
| 0x40 | (none) | token, int, then 0x53 | dropped; no file |
| 0x41 | Paths | masked list of paths | `Path` (below) |
| 0x49 | Spheres | masked list: anchoring, radius, 3 floats | `Region` (`setAttached`, `setWorldPos`) |
| 0x4C | DataBlocks | masked list: name, `[size] {` ints `}` | `GroupDef` bytes |
| 0x4D | Values | masked list: int each | the object's values |
| 0x4E | (none) | int | dropped |
| 0x4F | UseFlags | int, then an int when `& 0x7000` | `useFlags`/`useSubscribers` → `GameObject::useFlags/useSubscribers` |
| 0x50 | Variant | int | `setVariantOnce` |
| 0x51 | (none) | token, int | dropped |
| 0x52 | Coin | | `setCoin(1)` (36 objects) |
| 0x56..0x5F, 0x82 | link keywords | string | properties `names[slot]` (below) |
| 0x60 | Label | string | `ObjectRecord_Props::text` |
| 0x61, 0x64, 0x65, 0x6D, 0x92, 0x93 | block keywords | block | the properties block of a type (below) |
| 0x6C | Color | 4 ints | `ObjectRecord_Props::setColor` |
| 0x77 | Hidden | int | `setHidden` |

A masked list is `[n] [mask] {` items `}`: item i is read only when bit i of the mask is clear
(`FlagMask::testFlag`); the mask is also kept in `ObjectRecord::masks[0..3]` and the
skipped entries come from the object's script (`setupPaths`/`setupValues`... in makeObject). Most
lists are fully masked (`Values [2] [-1] { }`: 4,427 of 4,449).

A path: anchoring 0x4A Relative / 0x4B Absolute (`Path::setRelative`), any 0x42 (`Path::unk1C`;
no file), closure 0x43 Closed / 0x44 Open, type 0x45 (type 0) / 0x46 Polyline / 0x47 Spline
(with a tension float) / 0x48 (type 3), then `[n] {` n × (flag int, 3 floats) `}`.

UseFlags (`GameObject::useFlags`): day bits 0x1/0x2/0x4 at a subscriber's house and 0x10/0x20(/0x40)
at the others (`House::isShownToday`, `hideNotToday`), difficulties 0x100 easy, 0x200 medium,
0x400 hard (`matchesDifficulty`), 0x1000 more than / 0x2000 fewer than `useSubscribers` subscribers
(`matchesSubscriberCount`). The default 0x777 is on 5,931 of 6,470 objects.

The properties block (`ObjectRecord_Props`, UI elements): the first block keyword decides its type
(`makeProps`): a link keyword makes type 1, 0x61 type 2, 0x64 type 3, 0x65 type 4, 0x6D type 5,
0x92 type 6, 0x93 type 7. Link slots (`UiElement::getLink`): 0x56 UiName (slot 0, the element's
own name: `gObjectNameTable`, `UiCommandRegistry::run`), 0x57 Next (1), 0x58 Select (2: entered
on select), 0x5A Child (3), 0x5B Up (4), 0x5C Down (5), 0x5E Left (6), 0x5D Right (7), 0x5F List
(8), 0x82 Link9 (9, no reader found), 0x59 Back (10). "NULL" is an unset link.

| Type | Keyword | Block | Element |
|---|---|---|---|
| 2 | 0x61 Options | `[n] {` strings `}` | `UiOptionItem` |
| 3 | 0x64 ScrollList | `{` 0x62 RowSpacing float, 0x63 RowsShown int `}` | `UiScrollList` |
| 4 | 0x65 LevelSign | `{` level code, 0x72 MapEye 3f, 0x73 MapAngle f, 0x74 MapOffset 2f, 0x90 3f, 0x9A MapScreenEye 3f `}` | level signs; `RouteMap::applyLevelPlacement` |
| 5 | 0x6D Caption | `{` 0x6E Blink: 4 ints / 0x6F Scroll: int f int f f f / 0x78 Static; 0x70 CaptionText string; (blink, scroll) 0x71 Delay float `}` | `UiCaption` |
| 6 | 0x92 TextLines | `{` 0x94 LineCount n, n strings `}` | `MenuTextScroller` (the credits, 128 lines) |
| 7 | 0x93 ClearColor | `{` 4 ints `}` | `UiBackgroundItem::render` |

The keywords inside the blocks are markers (skipped by `nextToken`). The event keywords of the
command table reuse the link values: 0x58 Select, 0x59 Back, 0x5B Up / 0x5C Down
(`UiVerticalSlider` release), 0x5D Right / 0x5E Left (`UiCommandItem::pressRight/Left`), plus
0x7A Focus, 0x7B Unfocus and 0x98 Tick. The command keys are the 41 keys of
`gUiCommandHandlers` (0x68..0xA9, named after the handlers; 0x9E LeaveFrontEnd from its
behaviour; 0x99, 0xA3, 0xA5 unnamed).

Counts: 6,470 objects (5,828 in `LEVELS\`), 352 with a type-1 block, 234 captions, 28 level
signs, 24 option items; command tables in 6 UI files (111 in `UI.LDB`).

Odd cases: `TUTOR.LDB` is never read (`gLevelHudTypes` gives the three stunt levels type 8, which
`loadHudDb` has no case for; its object is `STUTPAP`). The text-file names the headers keep
(`game.LDF`, `UI.LDF`, "7/28/98") are the same in every file. `Ldb_ReadProps` writes
`names[slot]` for a special slot of another block type (a buffer overrun); no file does it.

Keyword table: every value the reader handles has a constant (`include/ids/tokens/ldb.h`); those
with no known meaning keep placeholder names (`Unk2B`, `Unk3C`, ...). Unnamed: 0x90 and the
command keys 0x99, 0xA3, 0xA5.

Converter: `levels/GAMEDATA/<path>.LDB.json` (header, camera, commands, objects with their
paths, spheres, data blocks, values, use flags decoded and properties by element type);
`levels/overview/<level>.txt` (levels and scenes), `levels/ui/<db>.txt` (UI elements with their
class, links and texts, then the command table). The file and each object keep their keywords
in file order as `order` (keyword names; 4 top-level orders, 101 object orders, one object
of `UI.LDB` gives its Back link twice), so `_ldb.write` builds the file back from the JSON:
`order` decides the keywords, the fields their operands (0x3A Placement takes `pos`, `dir`,
`up`, which 0x37/0x39/0x38 also fill). A masked list's `mask` and `items` (null where masked)
count, its `count` is derived; so are `use.flags` (from `use.value`), `props.kind`/`type` (the
first properties keyword decides them) and `coin` (0x52 in `order`). The block markers are the
usual keywords; any other would be kept as `props.markers`.

### OCB: object descriptions (109 files)

`Ocb_Read(name, flags)` (`src/seg2/ocb_reader.cpp`): `0x35 [n] {` n × `{` fields `}` `}` into
`gObjectDescDb` (`ObjectDesc`), each with the caller's flags ORed in. Files: `LEVELS\` 101 (28
levels, 73 scenes), `UI\` 6, `EMPTY.OCB` and `EMPTY_TS.OCB` in the root (2,378 descriptions).

| Keyword | Name | Operands | Into |
|---|---|---|---|
| 0x4B | Name | string | `setName`; unset variant model names take it |
| 0x58 0x59 / 0x68 0x69 / 0x63 0x64 | Model0, Model0b / Model1, Model1b / Model2, Model2b | string | `names[variant].name[part]`: the model base name (`TRACKOBJ\<first letter>\<name>.*`; variant 1 is a subscriber's house) |
| 0x3E | Kind | keyword | `kind` (`OBJKIND_*`): 0x29→1 animal, 0x36→2 person, 0x4C→3 UI, 0x5D→4 prop, 0x73→5 structure, 0x7D→8 vehicle, 0x42→9 sky. In the files the second letter of the name follows it, 285 of the 292 times (`SAdog`, `SCmom`, `GOmail`, `SShous`, `SVcar`) |
| 0x2B | Class | keyword | `objectClass`, the class built (31 values, `OBJCLASS_*` in `include/ids/objects.h`; `makeObject`, `buildElements`) |
| 0x78 | (none) | keyword | `unk60`: 0x27→1, 0x31→2, 0x40→3, 0x46→4, 0x48→5, 0x67→6, 0x75→7, 0x79→8, 0x7F→9, 0x80→10; else a parse error |
| 0x5B | Script | string | `script`: the OBB |
| 0x5C | SoundBank | string | `soundBank` |
| 0x6C / 0x6B | Spawn / SpawnCount | string / int | `spawnName` / `spawnCount`: objects of another description made ahead (makeObject) |
| 0x60 | Points | int | `points` |
| 0x45 | Brightness | int | `brightness` → `setBrightness` |
| 0x55, 0x2F, 0x6D | Mass, BumpSpeed, SlamSpeed | int | `mass`, `bumpSpeed`, `slamSpeed` (`CollisionGrid::handleContact`) |
| 0x52, 0x53 | (none) | int | `unk7C`, `unk7D`, never read |
| 0x37 FollowsGround, 0x5A Upright, 0x50 FullSize, 0x66 HasBbb, 0x3A, 0x3B House, 0x3C NoGroundTilt | | Yes/No | flags 1, 2 (No sets it), 0x8000 (No clears it), 0x400, 0x800, 0x1000, 0x2000 |
| 0x5F PassThrough, 0x28 AlwaysActive, 0x4D Fixed, 0x61 FacePath | | Yes/No | `passThrough`, `alwaysActive` (`GAMEOBJ_ALWAYS_ACTIVE`), `movable = 0`, `facePath` |
| 0x7A | OwnModel | | `ownModel = 1`: the model is loaded for this description alone |
| 0x7B | AllResources | | clears flags 0x4000 (`StaticWorldObject::load` asks for parts 0xF, not 9) |
| 0x38, 0x4E / 0x3D, 0x44 Comment | | token / string | skipped |

0x76 Yes and 0x43 No are the values. Odd cases: 0x7B is written `0x7B Yes` in the files (567
times): the reader takes no operand and its loop ignores the Yes. 0x44 holds a free-text comment
("Trailer Trash Girl"). `EMPTY_TS.OCB` (one description "x", "TOOL X") has no reader;
`CHARDEFS.OCB` is named by the code but absent.

Keyword table: every value `Ocb_Read` handles has a constant (`include/ids/tokens/ocb.h`); the
fields stored without a known use, the classes without a maker (`Class1`, `Class16`, `Class26`) and
the 0x78 values keep placeholder names (`Unk52`, `Unk78_1`, ...).

Converter: `levels/GAMEDATA/<path>.OCB.json`, a description per entry with the resolved model
names, class (number and name), flags (with the loader's 0x4100/0x200) and the raw fields. The
Yes/No fields keep the value as written (`"upright": "No"`, `"fixed": "Yes"`: `movable` becomes 0),
and `order` lists the description's keywords in file order (108 different orders), the Yes the
reader skips after 0x7B included. `write_ocb` builds the file from `order` and the fields: a
model slot is written only where a Model keyword is in `order` (the rest are filled from the
name); `className`, `flags` and `ownModel` are derived.

### SCB: routes (29 files)

`Scb_Read` (`src/seg2/pgb_scb_reader.cpp`) fills `gRoute`'s houses:
`[0x2F PlayerMark x y z]` (dropped here; `RouteMap::readScb__8RouteMap` keeps it in `playerMarkX..Z`, where
`drawPlayerIcon__8RouteMapP10LevelTableP9N64Camera` draws the player's face; all but `EMPTY.SCB`), `0x27 [n] {` n × (`0x28 0x2B [m]` name `{`
m × (object name, number) `[0x2E x y z }]`) `}`. 0x28 House and 0x2B Keys are skipped markers;
the keys are `House::addKey(name, number)`: `House::joinObjects` attaches the object of that
description and Id number (`ObjectDescDb::findObject`). The house's first key is its mailbox
(`GOmail`), then the house model (`SShous`), then props. 0x2E Position's vector goes to `House::position`
and `RouteMap::readScb__8RouteMap` reads it into the map's houses. A house without 0x2E ends with its `}` directly (the reader's test of the token).
256 houses in 13 files (the town levels and the tutorial); the other levels have none.

Converter: `levels/GAMEDATA/LEVELS/<name>.SCB.json` (`unk2F` the player mark; houses with name,
keys and `pos`), built back by `write_scb` (the layout is fixed); the houses are listed in the
level overview.

### UDB: level lists (3 files)

`Udb_Read(path, create)` (`src/seg2/udb_reader.cpp`):
`0x47 {` route settings `}`, `0x30` int, `0x2F` int, `0x2E` int, `0x27 [n] {` n × `{` level `}` `}`.

Route settings (`gRoute`): 0x48 Mode1 / 0x49 Mode0 (`Route::mode`), 0x4A..0x4E Threshold0..4
(`Route::setThreshold`). Then `gSecondsPerSubscriber` (0x30), `gPerfectTimeBonus` (0x2F),
`gDeliveryTimeBonus` (0x2E).

| Keyword | Name | Into |
|---|---|---|
| 0x28 | Title | `LevelInfo::title` ("AlphaVille"; `_` in a few titles) |
| 0x29 | Level | `name`: `LEVELS\<name>.LDB/.OCB/.SCB` |
| 0x2A | Track | `track`: the `TRACKS\<track>\` directory and the track's description |
| 0x2B | Number | `number` (= the index) |
| 0x2C | UnlockScore | `unlockScore` (`isLevelOpen`), 0 when `GameSubContext::autoRun` |
| 0x31 | TimeLimit | `timeLimit` (`getTimeLimit`; the round's limit in `RoundClock::reset`: 600 Training, 60 AlphaVille; 1 when `autoRun`) |
| 0x2D | HouseCount | `houseCount`: the "of <n>" total `LevelSign::drawCounts` shows |
| 0x32 | StartSubscribers | `startSubscribers` |
| 0x33 | Kind | `kind` from 0x39 Town→0, 0x3A Stunt→1, 0x3C Hunt→2, 0x3B Obstacle→3, 0x3D Chase→4, 0x3E→5, 0x40→6, 0x3F Boss→7 (names from the levels' titles) |
| 0x34 | (none) | `unk28` (default 100) |
| 0x35..0x38 | BgColor1..4 | `bgColor1..4`, the four vertex colours of "BG" (`LevelState::enter`) |
| 0x41..0x43 | Grade1..3 | `grade1..3` (`calcGrade`) |
| 0x44 / 0x45 | Untimed / (none) | `untimed = 1` (the round clock neither warns nor ends) / `allowsClockStop = 1`; no file |
| 0x46 | Picks | `[n] {` bytes `}` → `picks`, one picked at random (`pickRandomEntry`) |

The three files list the same 29 levels in the same order (Training, AlphaVille, ...,
Invading Neptune, Empty) with different numbers.

Converter: `levels/GAMEDATA/LEVELS/<file>.UDB.json`, and the level index. The fields keep the
reader's names; the route and each
level keep their keyword order as `order`. `write_udb` builds the file from them: the route's
mode keyword follows `mode`; `index`, `kindName`, `allowsClockStop` and `untimed` are derived.

### PGB: ground types (1 file, `LEVELS\GROUND.PGB`)

`Pgb_Read`: `0x27 [n] {` n × `{` fields `}` `}` into `gGroundTable` (`GroundType`): 0x28 Name
string then a keyword kept as the id (`id`), 0x29 Effect (`effect`: a MASTER.EDB particle, e.g.
FXGRASS), 0x2B SpeedFactor, 0x2A TurnFactor, 0x2C SpeedKeep (floats, `DrivingMotion::update`), 0x2D Reset (`resetsPlayer = 1`; on RESET and
LAVA), 0x2E SlideThreshold, 0x2F SlideDamping (floats). 13 grounds; their ids are the keywords 0x27..0x33 in
an order of their own (GRASS 0x27 ... EDGE 0x2E, SIDEWALK 0x2F, WOOD 0x30, OIL 0x31, RAMP 0x32,
LAVA 0x33): the `ground` context of PGB.tsv names them.

Converter: `levels/GAMEDATA/LEVELS/GROUND.PGB.json`, a ground per entry with its keyword `order`;
`write_pgb` builds the file back (`resetsPlayer` and `ignored` derived from `order`).

### DMB: the demo (1 file, `DEMOS\STBASIC.DMB`)

`Dmb_Read`: `0x27 0x28 level 0x29 seed` (`DemoRecording::setHeader`: the level index and the
`srand` seed), `0x2A` event pool size, `0x2B` LastFrame (`lastFrame`; 1045 in the file, which runs 1,046 frames; no reader found), `0x2C [n] {` n × `{` entry `}` `}`.
An entry: 0x2D Hold (frames it lasts after its first; `DemoRecording::advance`), 0x2E Stick
float (twice: the axes, `PlayerInput::updateAnalog`), 0x2F Events `[m] {` m × (`0x30` code
keyword `0x31` time) `}`. The code keyword minus 0x33 is the `PlayerInput::handleEvent` event
(press even, release odd: 10/11 right, 12/13 left, 14/15 lean back, 16/17 lean forward, 18/19
accelerate, 20/21 brake, 22/23 hop, 24/25 power-up, 26/27 throw left, 28/29 throw right, 30/31
camera zoom, 32/33 pause/resume, 0 stop). The file: level 1 (STBASIC), seed 1, 285 entries,
1,046 frames, ending with event 0.

Converter: `gamedata/STBASIC.DMB.json` and `.txt` (a timeline: frame, entry, hold, stick, events).
The JSON builds the file back (`_formats.write_dmb`): fields in the JSON's order, `stick` one
`Stick` per axis, events by `eventName` (`event`, the code, is derived).

### EDB: effects (1 file, `OBF\MASTER.EDB`)

`Edb_Read`: sections `key [n] {` n × `{ 0x28 name fields }` `}`, any order: 0x27 Particles
(ParticleEffectRecord, 19), 0x37 Type1s (1), 0x3A Type2s (0), 0x3F Type4s (0), 0x42 Models (2),
0x44 PaletteCycles (7), 0x49 Trails (1). Fields per section: EDB.tsv; the particle ones go to
`ParticleSystem::setShape` (Width, Height, their Growth, Radius, Acceleration), `ParticleEffect::
emit` (Velocity, Spread, Count, Offset) and `update` (EmitPeriod, Steer); 0x35 Resource names the
texture set (`FX\<name>.TDB`), 0x43 Model a description, 0x3D Mode the keyword kept in
`EffectRecord::mode` (0x27 by default; 0x28 makes a model effect grow, `ModelEffect`). Spread is
read × 1/256 and multiplied by -256..255, so the file's value is the amplitude.

Odd cases: the Particles, PaletteCycles and Trails sections have no `expectToken({)` after `]`:
the section's `{` passes as the first record's and that record's own `{` is a token the field
loop ignores (the file has the usual braces). The model records carry `0x35 Resource`, which
the model switch ignores (`0x43 Model` is read); FXffly (type 1) carries `0x3D Mode Particles`,
which type 1 ignores. Trails read `TrailWidth` pairs of floats for 0x4D, so 0x4B must come first.

Converter: `gamedata/MASTER.EDB.json` and `.txt` (records by section, ignored tokens listed).
The JSON builds the file back (`_formats.write_edb`): sections and each record's fields in the
JSON's order, `mode` by name; the tokens the reader skips stay in place as `ignored` (keyword
names, `{"str": s}` for strings, numbers).

### HDB: headline lists (1 file, `UI\HEADLINE.HDB`)

`Headline_LoadLists` (`src/main/headline_lists.cpp`): `0x27 [n] {` n × `{ 0x28 name 0x29 m`
entries `}` `}`; the name is the level code (`GameSubContext::levelName`, from the level sign).
An entry is a kind keyword (extended, 0x101..0x107) and its operands: 0x101 Intro, 0x102 Event,
0x104 Ordered, 0x105 Random, 0x106 Random2: headline int and a condition keyword; 0x103
Conditional: condition keyword, headline int, operand int; 0x107 General: nothing. Conditions
(`HeadlineList::testCondition`): 0x3C Always (0), 0x31 Perfect, 0x32 Medal (operand: the level),
0x33 Medium, 0x34 Hard, 0x35 Boy, 0x36 Girl, 0x37/0x38 (the level's first/second coin found in the round), 0x39
FewSubscribers, 0x3A NotEasy, 0x3B LevelFlag (0x103 only). Picking (`HeadlineDb::pickNext`): from
the list's current kind onwards, the first unused entry whose condition holds; Event entries only
when a script queued their number (`queueSpecial`); Random ones one time in four; General a
random GENERAL.HLB 0..80. 28 lists (the levels but Empty), 297 entries.

### HLB: headline texts (2 files, `UI\HEADLINE.HLB` 200, `UI\GENERAL.HLB` 88)

`Headline_LoadPage`: `0x27 [n] {` n × (number int, title string, scene string) `}`; the entry
whose number is `GameSubContext::headlinePage` gives the title (`HeadlineDb::setTitle`, drawn by
`UiTitleScreen::render`) and the scene (`setPageName`: `LEVELS\<scene>.LDB/.OCB`, 73 scenes). The
title's codes are `TextRenderer::drawFormatted`'s: `%C` new line, `%P` "Paperboy"/"Papergirl",
`%N`, `%L`, `%S<colour>`, `%V<action>`. Strings are Windows-1252 (one 0x92 quote).

Unreachable: GENERAL.HLB 81..87 (`randomGeneral` is `% 81`, the sequential walk stops at 81);
HEADLINE.HLB numbers no list names: 0, 77, 96, 118, 120..125, 140, 143, 144 (reachable only by
the sequential walk of `loadPage`, which shows 0..188).

Converter: `headlines/*.json`, `headlines/HEADLINE.txt` and `GENERAL.txt` (UTF-8: number, title
with `%C` as " / " and `%P` spelled out, scene), `headlines/lists.txt` (each level's list with
the titles). The JSON builds the files back (`_formats.write_hdb`/`write_hlb`): an HDB entry by
its `kind` and `conditionName` (the condition keyword as written, also when it is not a valid
key), `headline`, `operand`; `kindValue` and `condition` are derived. An HLB entry's `title`
counts (latin-1 characters for the Windows-1252 bytes), `text` is derived.

### The level index (`levels/index.tsv`, `index.json`)

One row per level of the UDBs: index, name, title, kind, difficulties, track and its file count,
the LDB/OCB/SCB, object/description/house counts, the HUD database (`gLevelHudTypes`), the
prerequisite level (`gLevelPrerequisites`), the headline list's size and the OBB scripts its
objects use (description script or override). Then the 73 headline scenes (how many headlines
show each) and every other database with its loader. All 17 `TRACKS\` directories are used;
every level file and scene file exists; nothing in `LEVELS\` is unreferenced.


## Object behaviour scripts and cinema

Formats of the object behaviour scripts and the cinematics, from the code that reads them.
Converters: `tools/assets/scripts.py` (kind `scripts`, helper `_obb.py`) and
`tools/assets/cinema.py` (kind `cinema`, helper `_cinema.py`). Keyword tables:
`tools/assets/keywords/{OBB,CDB,CEB,WDB}.tsv`. All four are token files (`docs/resources.md`):
the tables below use the keyword names, `[n] { }` is `beginArray`.

### OBB: object behaviour scripts

**Loaded by** `Obb_Load(ObjectBehavior*, name)` (`src/seg2/obb_loader.cpp`), path
`<name>.OBB` under the `OBF` directory pushed on the directory stack:
- `GameObjectManager::getObb` (game_object_manager): one shared, reference-counted
  `ObjectBehavior` per name for the round's objects (`makeObject`), the name being the
  object record's script override (`ObjectRecord::script`, from the level's OCB) or else the
  object description's (`ObjectDesc::script`);
- `UiManager` (ui_manager, ~line 1050) for the front end's model items, same rule;
- the track object: `GameSession` makes an object description named after the track with
  script `TRACK`, so `TRACKS/<track>/OBF/TRACK.OBB` (5 files: only an `Effects` section).

Files: 251 (246 in `OBF/`, 5 `TRACK.OBB`), 21 to 25,519 bytes (`SCPBOY.OBB`, the player).
The trigger and expression code is kept per name in `gScriptCache` (script_cache): holders of
the same name share it.

**Keyword names** are the game's (`gObbKeywords`, 540 entries, `confirmed`). The binary file
holds only values, and one value means different things in different places; the table's
`context` column says which place each name belongs to, from how `Obb_Load`,
`Obb_CompileScript` and `ScriptedObject::interpret` read it:

| Context | Rows | Where |
|---|---|---|
| `` (empty) | 30 | file structure: the sections, record fields, script headers (also what the generic `tokens` dump shows) |
| `VAR` | 37 (+1 `.dup`) | variable ids (`Obb_FindKeywordName(token, "VAR_")`) |
| `op` | 184 (+4 `.dup`) | inside compiled code: `BYTE`, opcodes, argument tags, sound opcodes `S_*` |
| `AS` | 143 (+3 `.alias*`) | animation states (BehaviorStates `AnimationState`) |
| `MS` | 28 | motion states (`MotionStates`, `MotionStateFactory::create`) |
| `EV` | 102 (+8 `.alias`) | message keys: trigger `EVENT`, timer `EVENT` |

`.dup`/`.alias`/`.alias2` hold the game table's later entries for a value already named
(same name: `VAR_PBDIST`, `S_POWRGT`, `S_STUNT`, `S_PRESET`, `S_DIE`; other name: `AS_NONE`
and `AS_NONAME` = `AS_A0` (0x27), `AS_EXPLODE` = `AS_ENTER` (0x45, probably a slip for 0x46,
which has no `AS_` name), `EV_T0..T7` = `EV_Timer0..7`). `Obb_FindKeywordName` returns the first
entry, so the first is the primary name. G (0x44), R (0x46), EVENT (0x66), Time, LoopTime and
LoopCount (0x62..0x64) are in the empty context: `Obb_Load`/`Obb_CompileScript` read them as
fields, and the code uses the same values (the converter looks code up in `op`, then ``).

**Layout** (top level: sections in any order; `Obb_Load` loops until the stream ends):

| Section | Body | Fills |
|---|---|---|
| `Variables [n] {` | n × (`VAR_*` keyword, int) `}` | `ObjectBehavior` variable ids (`varIds` TokenList, `varNames` names) and initial values (`varValues`). No section: VAR_ATTITUDE = 50, VAR_SUBSCRIBING = 0 |
| `Expressions [n] {` | n × script `}` | `scriptsB`: code run by `E n` |
| `TriggerScripts [n] {` | n × script `}` | `scriptsA`: message handlers |
| `Regions [n] {` | n × `{ Name "s" Radius f Position x y z Global\|Local }` `}` | `Region` spheres (`setAttached(0/1)`) |
| `Effects [n] {` | n × `{ Name "s" }` `}` | effect names (8 chars), marked used in `gEffectDatabase` (`MASTER.EDB`) |
| `Timers [n] {` | n × `{ EVENT EV_* Name "s" Time i LoopTime i LoopCount i }` `}` | `TimedEvent`: kind, time and period (× 0x21: 33 ms ticks), repeat. `Name` is not read: the switch skips it and its string |
| `Groups [n] {` | n × `{ G i Name "s" Class "s" IDs [n] i... }` `}` | `GroupDef`: `paths` = G, the class name (objects of that description), ids |
| `Paths [n] {` | n × `{ Name "s" Global\|Local Fixed\|Spline\|Loose }` `}` | `Path::global` (Global = 1), `type` 1..3 |
| `MotionStates [n] {` | n × `MS_*` keyword `}` | the actions (`MotionStateFactory::create(kind)`) |
| `BehaviorStates [n] {` | n × `{ MotionState i AnimationState AS_* }` `}` | `BehaviorState`: action index, animation token |

0x2E, `MotionState` and `AnimationState` at the top level are skipped without a closing brace
(none occurs). Every section ends with `}` (`expectToken(6)` after the switch).

A **script** is `{ Length n items... }`; `Obb_CompileScript` reads tokens until it has written
`n` code bytes (`CompiledScript::allocCode(n)`):

| Token | Code bytes | Meaning |
|---|---|---|
| `EVENT EV_*` | none | `CompiledScript::event`: the message key the trigger handles |
| `G i` | none | `group`: the sender must be in group i (0xFF: any) |
| `R i` | none | `region`: the last region touched must be i (0xFF: any) |
| `Repeat i` | `34 i` | a trigger entry for the next i behaviour states |
| `BYTE [n] { items }` | `28 n items` | a code block of n bytes |

Items inside `BYTE`: a keyword is one byte; `B E V I T F G P R` (0x3D..0x46 but 0x41) carry one
int byte; `EVENT` carries a keyword byte; `S "text"` carries the string and its NUL. `n` counts
the bytes, so the Length check is exact: every file's Length equals the compiled size.

**Compiled code**: an expression is one block `28 len body`; a trigger is entries
`34 count 28 len body` covering consecutive behaviour states (`CompiledScript::findEntry`; in
every file the counts add up to the number of behaviour states). `ScriptedObject::handleEvent(key)`
takes the first trigger with that key whose group holds the sender and whose region matches,
then runs the entry of the current state (`findEntry(state)`), if its body is not empty.
`ScriptedObject::runCommands` runs an expression.

**The interpreter** (`ScriptedObject::interpret`, src/seg2/scripted_object.cpp; a NON_MATCHING
draft, 0x3014 of 0x3568 bytes) reads `body` as opcodes and arguments. `readArg` takes a tag and a
byte: `V i` the value of variable i (index into the Variables list, clamped), `I T F G P R n` the
signed byte. Tests (`IF` a≠0, `IFN` a=0, `IFE IFNE IFL IFLE IFG IFGE`, `IFIN`/`IFNIN` region
[of group]) set `cond`; after a test every command runs only while `cond` holds, until `ENDIF`.
`ELSE` negates `cond`, `ELSEIF a` sets it to `a` when false (an "or"). There is no nesting.
Arguments per opcode (the converter's `_obb.ARGS`; every statement of every file fits them):

| Opcodes | Arguments | Does |
|---|---|---|
| `MOV ADD SUB MUL` | a, V dest | dest = a / +a / −a / ×a |
| `INC DEC NOT` | V | |
| `B n` / `E n` (raw byte) | | enter behaviour state n / run expression n |
| `BPREV` | | back to the previous state |
| `EVENT EV_*` (raw) | | handleEvent (never used in code: `readArg` would misread the key byte) |
| `TARGET TARGETPBOY TARGETSELF UNTARGET` | | the target: sender, player, itself, none |
| `TARGETINDEX` | G/P/R x, y | member y of group x, point y of path x, centre of region x |
| `TARGETRANDOM TARGETNEAREST TARGETFARTHEST` | G/P/R x | |
| `FACE VFACE AWAY VAWAY AIM REVERSE ROTATE` | AIM speed, ROTATE degrees | turn |
| `STARTTIMER ENDTIMER` | T | queue/cancel a timer; `Time LoopTime LoopCount` T, v set its fields |
| `STARTFX ENDFX SPITFX` / `...P` | F | enable/disable/emit an effect of its own / of the player's |
| `SEND SENDCHILD` | G, n | message `EV_Send<n>` (0x5A + n) to a group (SEND: from itself) |
| `SENDNEXT SENDTARGET SENDPARENT` | n | to the next instance, the target, the parent |
| `GETSPEED GETDIFFICULTY GETSUBSCRIBERS GETQUADRANT GETFRONT GETLEFT GETPBOK GETPBDIST GETPBSIDE GRAP` | V | variable = a query |
| `TIG` | G, V | V = group G holds the sender; `RAND n, V`: V = random below n |
| `SHOOT` | x y z, px py pz, S "class" | launch an object (offsets in the file's axes: y and z swapped, z negated) |
| `DELETE DISAPPEAR APPEAR VARIATION RESET CENTRALIZE PASSTHRU PASSTHRUOFF STOP PUBERTY` | VARIATION part | itself |
| `DAMAGE DELIVERY PERFECT STUNT BIGSTUNT` | | the house in its slot |
| `ATTACK BUMP` | | messages 0x2E / 0x2C to the target |
| `JUMP TURBO POWERUP` | JUMP/TURBO a | `perform` |
| `RUMBLESTART` a, t / `RUMBLESTOP` | | controller rumble |
| `NEAR` d, `HEADLINE` h, `ADDTIME` s, `ADDHEALTH`, `ADDLIVES`, `BONUS`, `TUTORIAL` bit, `TRANS` frames, `CUSTOM` n, `BOUNCE` k | | as named |
| `FREEZE FREEZETARGET` s, rate / `UNFREEZE UNFREEZETARGET` | | |
| `S_*` (0xA1..0xE7) | | play sound slot op − 0xA1 of its sound bank (`GameObject::playSound`); `S_SKID` (0xE6) unless the player is idle; `S_QUIET`, `S_QUIET_LOOPS` stop |
| `P n`, `R n` as opcodes (raw byte) | | the strict-path action's path / the region a variant needs |

No interpreter case: `STRAFE` (0x4A), `REGION` (0x75), `ABORT` (0x90); 0x82 has a case (one
argument, nothing done) but no keyword.

**Odd cases** (in the converter's `KNOWN`, printed as written):
- `WAFROG.OBB` E4/E5: `REGION R 1; B 7`: REGION does nothing, then `R 1` runs as the region
  opcode, so the effect is "region 1, state 7".
- `HCIGOR2.OBB` E9: `TARGET G 1 SENDTARGET I 1; B 8`: `G 1` has no case (two no-op bytes), so
  this targets the sender, not group 1.
- Expressions that name a state or expression the file does not have (18 references, e.g.
  `AATRGT.OBB` has one state and expressions for B1..B6, `AVUFO.OBB`/`SCGNOM2.OBB` call E4):
  `enterBehavior` ignores a state out of range; the expressions may be unused.
- `IF` runs everything after it until `ENDIF`: `SCPBOY.OBB` E0 is `IF V0; B 4; B 2` (both
  under the test).

**Unused** keywords (no file uses them): VAR_ANGLE, VAR_ALWAYSACTIVE, VAR_PBDIST, VAR_PBOK,
VAR_PBKO, VAR_RADIUS, VAR_FACEPATH; opcodes IFNE, IFNIN, ELSEIF, MUL, NOT, STRAFE, POWERUP, ENDTIMER, STARTFX,
STARTFXP, ENDFXP, LoopTime, LoopCount, EVENT (in code), TIG, STUNT, BIGSTUNT, ABORT, ADDHEALTH,
ADDLIVES, FREEZE, UNFREEZE, UNFREEZETARGET, S_QUIET_LOOPS and 45 `S_*` sounds; 42 `AS_*`;
11 `MS_*` (MS_Circling, MS_FlexiblePath, MS_Goto, MS_Flying, MS_StrippedVel, MS_Riding,
MS_Airborn, MS_Wheelie, MS_Skidding, MS_Wobbling, MS_Crashing; of these Circling,
FlexiblePath and 0x3D..0x43 have no `MotionStateFactory` case, and the factory's 0x37,
`ReturnHomeMotion`, has no name in `gObbKeywords`: OBB.tsv calls it `MS_ReturnHome`, tentative); 22 `EV_*`. Counts: 1,308 expressions, 1,990 triggers
(510 with a group filter, 17 with a region filter), 9,029 statements. 112 group classes.

**Converter** `scripts`: `scripts/<path>.OBB.txt`, one per file, holding every token of the
file in file order with the game's names: the sections as the file has them (V/R/F/T/G/P/M/B/E
entries numbered, record fields in their order), expressions and triggers disassembled one
statement per line with the interpreter's argument counts (`IFN V4(VAR_SUBSCRIBING)`,
`B 6 (AS_IDLE)`, `SEND G1("daddy") I0(EV_Send0)`), triggers as `on EV_* [from G<n>] [in R<n>]:`
with an entry per state range (`B6-B7:`, `-` for none). Numbers keep their token type (`5` int,
`5.0` float) and the file's value: an argument byte above 127 is written as the file has it
with the signed value the interpreter reads as commentary (`ROTATE I180(read as -76)`, 36
statements). Text in parentheses and after `#` is commentary; counts, `Length` and `BYTE`
sizes are left out and computed. `scripts/index.json`: per file the sections as data, and
cross-references (events, classes, effects, motion and animation states, opcodes → files).
Fails on: a token the loader does not expect, a Length that is not the compiled size, trigger
entries that do not cover the states exactly, a statement that does not fit the argument
table, text that does not compile back to the file's bytes.

**Rebuild** (`rebuild.py scripts`; `scripts.Compiler` → `_obb.write`, the reverse of `load`,
→ `gol_bin.compile_tokens`): an `.OBB.txt` that differs from what extract writes now is
compiled back to the file's tokens; all 251 come back byte-identical. The compiler is strict
and names the line: unknown names, labels out of order, a missing or extra argument (each line
must be exactly one statement), an int where the game reads a float or the reverse, code values
outside a byte, state entries that do not continue from the previous one, an entry without
statements or `-`. Syntax: `docs/assets.md`. What the text cannot express (no file has it;
extract would report the file): a float where the game reads an int (the game would read
garbage), header items (`EVENT`/`G`/`R`) after the code or more than one block before the
entries, a `Repeat` without its block, a `Repeat` count outside 1..255.

### CDB: movie sets

**Loaded by** `GolMovieSet::load` (src/seg3/movie_set.cpp) from `CinemaState::enter`
(src/seg2/cinema_state.cpp): directory `MOVIES\<cinema>`, `PBOY.CDB` or `PGRL.CDB` by the
player's sex (`GameSettings::girl`), binary parser, extension `.cdb`. Files: 9 (`TITLES` has no
`PGRL.CDB`; attract mode plays TITLES as the boy).

| Token | Body | Reader |
|---|---|---|
| `Worlds [n] {` | n strings `}` | `readWorldNames`: `<world>.WDB` each, made by the platform and loaded by `World::load` |
| `Movie [n] {` | n × `Movie "name" { fields }` `}` | `readMovies`, `Movie::read` |

Movie fields: `Rate i` (frames per second; `Movie::advance` counts ms × rate), `Duration i`
(the length in frames; 0: the last camera end), and event lists `Camera`, `Model`,
`Placement`, `Ambient`, `Light`, each `[n] { kind "name" { fields } ... }` with `Start i` and
`Duration i` (frames; `end = start + duration`):

| Event | Fields | Class |
|---|---|---|
| `Camera` | `CameraName "s"`, `Anim i` | `MovieCameraEvent`: puts the world camera of that name (`findCamera`) on the camera stack; plays animation i of the model it follows |
| `Model` | `EntityName\|AnimEntityName\|BspEntityName "s"` or `Billboard world i`, `Anim i`, `Tracks [n] { world maf track material slot ... }`, `Position`, `Orientation` (direction, up) | `MovieModelEvent`: shows the world object by name (`findModel`/`findJointedModel`/`findBspModel`) or billboard while it runs |
| `Placement` | `Position`, `Orientation` | `MoviePlacementEvent`: only tells the listener; in the data it names scene effects (sounds, fades) |
| `Ambient` | `Color r g b`, `Flicker on off` | `MovieAmbientEvent` |
| `Light` | `Color`, `Direction x y z`, `Flicker` | `MovieLightEvent` |

The movies (index: name, frames at 30/s): TITLES: 0 CLegal 150, 1 CMidway 150, 2 hvs 300,
3 test 815, 4 TitleCin 450 (`CinemaState` starts TITLES at movie 3 unless skipping, and loops
from 4); FTONE pboy 611 / pgrl 610, FTTWO 630, FTTHREE 400, GAMEEND 680 (one movie each).
Unused in the data: `Ambient`, `Light`, `Tracks`, `Billboard`, `BspEntityName`, `Color`,
`Direction`, `Flicker`.

### WDB: world descriptions

**Loaded by** `World::load(device, name, binary, f)` (src/seg3/world.cpp) for each world of a
movie set (`GolMovieSet::loadWorlds`); `N64Scene` (src/main/n64_scene.cpp) then loads the
resources by name plus an extension. Files: 16 (11 worlds, and five 0-byte `EMITTER.WDB`:
every set lists an `emitter` world that is empty).

| Token | Body | Resource files (in the movie directory) |
|---|---|---|
| `Textures` | `[n] { names }` | `.TDB` (N64TextureSet, `.tdf`) |
| `MaterialSets` | names | `.MDB` |
| `AnimSets` | names | `.ADB` |
| `Model` | names | `.GDB` (N64Model) |
| `MaterialTable` | names | `.GDB` (GolModelMaterialTable) |
| `Skeleton` | names | `.SDB` |
| `BspTrees` | names | `.BDB` |
| `BoundingVolume` | names | `.BVB` |
| `Mafs` | names | `.MAB` (MaterialAnim) |
| `Entity`, `AnimEntity`, `BspEntity`, `BoundedEntity` | `[n] { kind ["name"] { fields } ... }` | `World_Object`s |
| `Billboard` | `[n] { Billboard { fields } }` | `World_Billboard` |
| `Camera` | `[n] { Camera ["name"] { fields } }` | `World_Camera` |
| `AmbientLight`, `DirectionalLight` | `{ Color r g b [Direction x y z] }` | `World_Light` |

Object fields: `Model i dist` (Entity: model, LOD distance, < 0 unlimited), `AnimModel model
skeleton animset dist`, `Skeleton skeleton animset dist` (AnimEntity without a model: camera
dummies), `BspModel model tree dist`, `BoundingVolume i`, `Position x y z`, `Orientation
dir up`, `MaterialTable table slot`, `Anim "name"|i`, `Scale f`, `Tracks [n] {maf track frame
slot}`, `ScrollSpeed s t` (texture scroll), `EnvMapped` (flags 4), 0x42 (flags 2, unnamed: no reader of the flag
found). Camera fields: `AnimEntity target node` (the anim entity it follows), `Anim`,
`Position`, `LookAt x y z`, `Orientation` (up negated), `Near` (1), `Far` (100), `Fov` (65).
Billboard: `MaterialTable frameTable frame`, `Position`, `Axis`, `Material "s"`, `Width`,
`Height`, `Radius`, `Tracks maf track`. Used in the data: the name lists but bsp trees,
bounding volumes, mafs and material tables; `Entity`, `AnimEntity`, `Camera`, `Position`,
`Orientation`, `AnimModel`, `Skeleton`, `Model`, `Near`, `Far`, `Fov`.

### CEB: cinema scenes

**Loaded by** `CinemaScene::load` (src/seg3/cinema_scene.cpp) from `CinemaState::enter`, scene
name `PBOY`/`PGRL`, `.ceb`. Files: 9. The scene is the movie set's listener: each movie event
start/stop calls `on<Class>Start/Stop`, which runs every effect of the matching list whose name
is the event's.

| Token | Body | Reader |
|---|---|---|
| `EmbSets`, `StringTables`, `Fonts`, `ImageSets`, `SoundBanks` | `[n] { names }` | `.EMB`+`.MAB`, `.SRF`, fonts, `.IDB` (GolImageDatabase), sound banks `.PTR`/`.WBK`/`.BFX` (MusSoundBank::load) |
| `Sound` | `Sound "n" { Effect bank fx, Priority, Volume, Pitch, Pan, Loop }` | CinemaSound |
| `PositionalSound` | sound fields + `MinDistance`, `MaxDistance`, `Position`, `FollowObject`, `Joint`, attach | CinemaPositionalSound |
| `Particles` | `Emitter set "fx"`, `Position`, `Orientation`, `FollowObject`, `Joint`, attach | CinemaParticles |
| `ColorRamp` | `Constants`, `StartValues` (3 ints), `Rate` (3 floats), attach | CinemaColorRamp |
| `Fade` | `Duration ms`, `Direction In\|Out`, `Material "s"`, `Color r g b`, attach | CinemaFade |
| `Text` | `StringEntry table i`, `String "s"`, `Font "s"`, screen fields | CinemaText |
| `Image` | `Image "s"` (a tiled image's name), screen fields | CinemaImage |
| `OnEventStart` .. `OnLightStop` (0x50..0x5B) | `[n] { token "event" { kind On\|Off "element" } }` | `readEffects`: the effect switches the element of that kind and name on or off |

Screen fields: `X`, `Y` (screen fractions), `CenterX`, `CenterY`, `Width`, `Height`,
`VelocityX/Y`, `GrowX/Y` (per second), `Color`. Attach (`CinemaElement::parseModel`):
`AttachJointed|AttachModel|AttachBsp "name"`. Used in the data: sound banks, image sets,
`Sound`, `Fade`, `Image`, and only `OnPlacementStart`/`OnPlacementStop` effects (every cinema
effect hangs on a placement event).

### Converter `cinema`

`cinema/<path>.json` per CDB/CEB/WDB (what the reader keeps; a CDB's model and camera events
resolved to the world object and its files; `refs`: the archive path of every named file),
`cinema/GAMEDATA/MOVIES/<m>/<SET>.timeline.txt` (per movie: events by start frame and time,
world objects and files, the effects each start/stop triggers, with their sound bank and
effect number), `cinema/index.json` (per cinema directory: sets, scenes, worlds, missing and
unreferenced files). Every name resolves: nothing is missing. Unreferenced in `MOVIES/`
(besides BMPs, which the TDB/IDB files name): each sound bank's `.MBK` and `.SBK` (12 files).
Fails on: a keyword the reader would reject (parseError) or ignore, an int where the reader
takes a float or the reverse (the game would keep a stale value), a sound element without a
bank, an effect whose element does not exist, a world/camera/model name that does not resolve.

The CDB and CEB JSON (`movie_set`, `scene`) builds the files back (`_cinema.write_cdb`/
`write_ceb`): each block and record has only the fields its file gives, in the file's order
(a CEB's `effects` holds its effect blocks by kind, in place); a field that takes several
values after one keyword (`bank`+`effect`, `emb_set`+`emitter`, `string_table`+`string_entry`,
`kind`+`model`/`billboard`) is written at the first. Derived and ignored: an event's `end`,
`world_camera`, `world_object`, a movie's `frames` (the length, else the cameras' last end),
the document's `file`, `scene` path and `refs`. The WDB JSON (`world`, `_cinema.write_wdb`) works the
same way: only the blocks and fields its file has, in order; the defaults of the others are the ones
above. An object's levels of detail are `lods`, with the distance as written (< 0: unlimited).


## Audio

Files: WBK (22), PTR (22), BIN (57), BFX (21), SBK (8), MBK (8), SMB (14), SRB (253), SPB (1).
The first six are Software Creations' libmus data (big-endian, raw N64 structures); SMB, SPB and
SRB are token files (`GolBinParser`); SBK and MBK are CR LF text lists. The game links
libmus 3.14 (with three dated changes reverted, built `SUPPORT_NAUDIO`; `lib/libmus/README.md`).

Converters (`tools/assets/`): `audio` (samples), `songs` (BIN -> MIDI, SoundFont), `sfx` (BFX,
SMB, SPB, SRB); helpers `_vadpcm.py` (banks, decoder, AIFC/WAV), `_libmus.py` (headers, channel
interpreter, MIDI, SoundFont, the name lists). Keyword tables: `keywords/SMB.tsv`, `SPB.tsv`,
`SRB.tsv`.

### The layers

| Layer | Code (src/main unless noted) | Files |
|---|---|---|
| libmus driver | `MusAudioDriver::init`: `genmidi.ptr` into RAM, `genmidi.wbk` left in ROM (`getRomAddress__7RomFile`), `MusInitialize` (output 0x7080 = 28800 Hz, up to 20 channels) | `AUDIO/GENMIDI.PTR/.WBK` |
| music | `GameMusic::open` loads the list `GAMEMSC` (`MusMusicBank::load`, `readSongNames`); `GameMusic::playSong(n)` -> `MusMusicBank::createSong(n)` -> `MusSong::load("<name n>.bin")`, `MusStartSong`; `MusicPlayer::play(n, loop)` is the game's entry | `AUDIO/AUDION64/GAMEMSC.MBK`, `*.BIN` |
| effect banks | `MusSoundBank::load(name)`: `<name>.ptr` (RAM), `<name>.bfx` (RAM; `MusFxBankInitialize`, `MusFxBankSetPtrBank`), `<name>.wbk` (ROM) | `AUDIO/AUDION64/<set>.*`, `MOVIES/<m>/<bank>.*` |
| sound sets | `SfxSet::load(name, slot)`: the bank from `GAMEDATA\AUDIO\AUDION64`, the effect names from `GAMEDATA\AUDIO\<name>.SMB` (`SfxSet_ReadSmb`); `SfxSetTable` holds three; `SoundFrontEnd::start` loads "General", then `gLevelSoundSetsA/B[level]` or "ui" | `AUDIO/*.SMB` |
| named sounds | `SfxRegistry_ReadSpb("game")` (`SoundFrontEnd::start` -> `SfxPlayer::loadSounds`): `SfxSound` entries in `gSfxRegistry` | `AUDIO/GAME.SPB` |
| object sound banks | `SfxBank_ReadSrb(name)` via `SfxBankList::get` (`SfxHandle::open`, `GameObject::openSounds`: the object description's sound name at +0x10, else its own name) | `AUDIO/*.SRB` |
| cinema | `CinemaScene::loadSoundBanks`: a `MusSoundBank` per name in the `.CEB` list (`boss1`, `intro`, `hvsintro`, `title`, `end`, ...), played by `CinemaSound` (effect index) | `MOVIES/<m>/<bank>.PTR/.BFX/.WBK` |

A game sound id (0xA1..0x106) is what scripts (`ScriptedObject`: OBB keywords 0xA1..0x106) and
code (`GameObject::playSound(id)`) play: the object's SRB maps `id - 0xA1` to an SPB sound name,
the SPB sound picks one of its variants in turn (`SfxBank::find`, `gSfxVariantCounter`), the
variant names an effect of a loaded set (`set << 16 | index`), and `SfxPlayer::play` starts that
effect of that set's bank on a `MusSoundSource`.

### WBK: wave bank ("N64 WaveTables")

- Loaded by `MusAudioDriver::init` (GENMIDI) and `MusSoundBank::load` (`<name>.wbk`); the game
  passes its ROM address to `MusPtrBankInitialize(ptr, wbk)`, so sample offsets are from the
  file start.
- Layout: 16 bytes `N64 WaveTables ` + NUL, then the samples' VADPCM data (9-byte frames, 16
  samples each), each starting on a 16-byte boundary (zero padding), in sample order, ending
  with the last sample (no tail). No other header: the PTR describes everything.
- 22 files: GENMIDI (952,188 bytes, 159 samples), 14 sound sets in AUDION64, 7 movie banks.
- Converter `audio`: per sample `<NNN>[_<name>].aifc` (the VADPCM bytes unchanged, SDK AIFC with
  `VADPCMCODES`/`VADPCMLOOPS`) and `.wav` (decoded; `smpl` chunk with root key and loop);
  `index.tsv`, `banks.tsv`. All 697 samples decode; every looped sample's stored loop state
  equals the decoded frame holding the loop start (167 loops): the decoder is exact.

### PTR: pointer bank ("N64 PtrTablesV2")

- Loaded into RAM with its WBK (above); `__MusIntRemapPtrBank` (lib/libmus/src/player.c) turns
  the offsets into pointers.
- Layout (`ptr_bank_t`, big-endian, offsets from the file start):

| Offset | Field |
|---|---|
| 0x00 | `N64 PtrTablesV2` + NUL |
| 0x10 | flags (0; bit 31 set once remapped) |
| 0x14 | wbk_name[12] (empty, "currently unused") |
| 0x20 | count |
| 0x24 | offset of `basenote` u8[count] (0, except 4 GENMIDI samples: 250, 4, 1, 255) |
| 0x28 | offset of `detune` (4 bytes per sample; byte 0 = signed cents, the rest 0; libmus rewrites it as the float detune/100 + (s8)(basenote - 48)) |
| 0x2C | offset of `wave_list` u32[count]: offset of each sample's `ALWaveTable` |
| 0x30.. | per sample: `ALWaveTable` (base in the WBK, len, type 0 = ADPCM, flags 0, loop offset or 0, book offset), its `ALADPCMBook` (order, npredictors, s16 book[npred][order][8]: order 2 and 4 predictors in all 697) and `ALADPCMloop` (start, end, count 0xFFFFFFFF = forever, s16 state[16]) |
| end | wave_list, basenote, detune arrays |

- Rate: libmus has no per-sample rate. Note n of a sample plays at 28800 * 2^((n + basenote - 48
  + detune/100) / 12) Hz (`__MusIntSetPitch`). Every effect plays its sample at note 19
  (GENERAL effect 231 at 20): 5394 Hz (5715 Hz). That is low, but the effects' note lengths
  (ticks at 96 per second) match the samples' durations at that rate (median ratio 0.97 over
  GENERAL), so it is what the game plays. GENMIDI samples have detunes of -40..+52 cents and four
  have other base notes; at c4 (note 48) most play at about 28800 Hz (19980..36307 Hz). The converter writes each file at that rate (effect
  banks: the effect's note; GENMIDI: c4) with the `smpl` root key = that note + 12.
- Names: every effect plays one sample, effect i -> sample i, in all 21 BFX banks (checked by
  the converter), so the effect names name the samples (below). GENMIDI's 159 samples have no
  names; 43 are played by no song.
- Same data: 35 sample payloads occur at 79 places (`same_data_as` column), e.g. UFOHUM1 in ALIEN/MISC/TRAILER/END, DOGBARK3 in GENERAL/INTRO/TITLE.

### BIN: song (`song_t`)

- Loaded by `MusSong::load(name)` (`<name>.bin`, name cut to 8, from `GAMEDATA\AUDIO\AUDION64`,
  `GameMusic::playSong`), started by `MusSong::play` (`MusStartSong`), tempo by
  `MusSong::setTempo` (`MusHandleSetTempo`, from `MusicPlayer::applyTempo`).
- Layout: as libmus 3.14 (`_libmus.py` docstring): version 0x215 (all 57), channel count (4..14),
  wave count, data/volume/pitch-bend lists, envelope, drum and wave tables (wave -> GENMIDI
  sample), master track. Channel data: commands 0x80..0xAC (`player_commands.c` jumptable) and
  notes.
- Song numbers: index in `GAMEMSC.MBK` (57 names, 8 characters kept). All 57 BIN files are in
  the list. Songs 0..27 are per level (`STTutor`, `STBasic`, ... `FTThree`; level songs come
  from the level's data, `UiManager::updateIntro` -> `LevelInfo::pickRandomEntry`); literal
  numbers in code: 0x1C MainUI, 0x1D Tally, 0x1E Credits (`UiCmd_PlayMainUiMusic`, `UiCmd_PlayTallyMusic`, `UiCmd_PlayCreditsMusic`), 0x1F
  APBTheme and 0x35 HvsIntro (`CinemaState::update`), 0x20..0x23 Boss1/Boss2/Boss3/End
  (`CinemaState::playEndingMusic`), 0x24 Map, 0x2A Fill05 (`GameSession::update`), 0x25 News
  (`LevelSign::select`), 0x32 LoseLev, 0x33 WinLev, 0x37 WinBoss9 (`Player::playSound`, events
  S_ENDBAD/S_ENDGOOD), 0x38 News2 (`UiTitleScreen::advance`); computed: 0x26 + random % 11 =
  Fill01..Fill11 (`GameSession::startLevel`), and a debug command (0x29 in
  `GameSession::update`) stepping through songs 0..8. No literal or computed caller: Fill12,
  321, WinBoss (a 9-channel arrangement of WinBoss9's 593-tick tune, which `Player::playSound`
  plays), and the level songs 9..27
  (from level data).
- Converter `songs`: `<NAME>.mid` (format 1, one pass, loopStart/loopEnd where all channels share
  a loop period; programs = GENMIDI sample numbers; envelope, vibrato, portamento and pan sweep in
  controllers, `Fdistort` as fine tuning), `<NAME>.song.txt` (the file as text), `GENMIDI.sf2` (every
  sample at its root key, looped as the bank says; no ADSR), `index.tsv`, `waves.tsv`. 57/57 convert.
  Left out: one note of FTTwo above libmus' pitch limit (silent in the game).
- File order (the original converter's, all 57): header (0x38 bytes), data, volume and bend lists,
  wave table (padded to 4 bytes), envelopes, the volume streams, the bend streams, the master track, the
  channels, nothing between them. Streams write a run of 3 or more ticks as value | 0x80 and count - 2.
  A channel is an optional intro, then one endless `Ffor 255` ... `Fnext`, or `Fstop`; no other loop,
  `Fgoto` or drum map is used. Channels may start their loops at different ticks, with one period.
- Rebuilt from the text 57/57, and from the MIDI to the same music (`_song.py`, `docs/assets.md`).

### BFX: effect bank (`fx_header_t`)

- Loaded by `MusSoundBank::load` (`MusFxBankInitialize`, `MusFxBankSetPtrBank` with the
  same-named PTR, `MusFxBankNumberOfEffects`); `MusSoundVoice::start` plays effect n
  (`MusFxBankSetSingle`, `MusPtrBankSetSingle`, `MusStartEffect2`, then frequency offset from
  `gSemitoneTable[pitch * 1024]`, volume, pan).
- Layout: +00 number_of_components, +04 number_of_effects (equal in all 21), +08 num_waves,
  +0C flags (0), +10 ptr_addr (0), +14 wave_table offset, +18 `fx_t effects[]` = {fxdata offset,
  priority (100 in all 538)}, then the streams and the u16 wave table (identity, except GRAVE:
  30 entries, 0..14 twice).
- Every effect stream has one shape: `Fwave i`, `Fdefa 1 127 1 127 1 127 16` (envelope: speed 1,
  init 127, attack 1, peak 127, decay 1, sustain 127, release 16), `Fpan 127`, `Fvolume 127`,
  one note (19; GENERAL 231: 20) with its length in ticks, `Fstop`. Looping is the game's
  (`SfxVoice::update` restarts a set's loop effect), not libmus'.
- 21 files: 14 sound sets (AUDION64) and 7 movie banks.
- Converter `sfx`: `<dir>/<BANK>.json` per bank: per effect name, loop flag (SMB), priority,
  wave/sample, envelope, pan, volume, note, ticks, seconds; `index.tsv` one row per effect. No
  per-effect MIDI: each effect is one note of one sample, so the sample's WAV (at the effect's
  rate) is the effect.
- Rebuilt from the JSON (`sfx.write_bfx`), 21/21 identical: the streams follow the table in
  order, then the wave table on an even offset (a padding byte holds the effect count's low byte).
  Only the one effect shape is written. Names and loop flags are the SMB's.

### SMB: a sound set's effect names (token file)

- Read by `SfxSet_ReadSmb(name, slot)` (smb_reader.cpp), from `SfxSet::load` with the current
  directory `GAMEDATA\AUDIO`. 14 files, one per set; every set is used (General, ui, and the 12
  level sets of `gLevelSoundSetsA/B`).
- Grammar: `EffectNames [ n ] { (Effect "NAME" (OneShot | Loop)) * n }`. Entry i names effect i
  of the set's BFX (counts equal in all 14); the name is cut at '.' to 8 (`Name8_Copy`); `Loop`
  (0x2A) sets `SfxSet::loops[i]`, which `SfxVoice::assign` copies to `SfxVoice::loop`
  (restarted when it ends); 0x29 is 0 (any other token too).
- Keywords: 4/4 named (`keywords/SMB.tsv`, tentative). 50 loop effects (GENERAL 23: engines,
  ground rumbles, sirens; UI: RDIOKNB4, VOLTEST).
- Converter `sfx`: `smb/<NAME>.json` (the set's bank, `effects[]` with index, name as written,
  loop) and the set's row in `sets.json`. Rebuilt from the JSON (`sfx.write_smb`; the reader
  requires `OneShot` or `Loop` as the flag): 14/14 identical.

### SPB: the named sounds (token file)

- Read by `SfxRegistry_ReadSpb("game")` (spb_reader.cpp; `SfxRegistry::loadTable`,
  `SfxPlayer::loadSounds`, `SoundFrontEnd::start`), after the sets are loaded. One file.
- Grammar: `SoundTable [ n ] { (Sound "NAME" [ m ] { { variant } * m }) * n }`; a variant is a
  run of `Effect "NAME"` (0x29), `AtPlayer` (0x2A), `Ignored <IgnoredA|IgnoredB|IgnoredC>`
  (0x2B and the token after it, skipped), and `Volume <int>` (0x2F, percent, last). Other tokens
  in a variant are ignored (the reader's switch). An empty sound name continues the previous
  sound. Each variant whose effect is in a loaded set becomes an `SfxSound` (`SfxRegistry::add`:
  a second sound of a name becomes a variant of the first): effect = set << 16 | index, volume
  = (u8)volume / 100, flag = AtPlayer.
- `AtPlayer`: `SfxVoice::update` places the source at `gPlayer`'s position instead of the
  sounding object's (125 variants: UI, the paperboy's own sounds, bosses).
- `Ignored` (0x2B) is read and dropped; its value is 0x2C (116 variants), 0x2D (14: CARHIT,
  PBOYGRND, THROWHI, SCREAM1-4, FLOWRPT2/4, WINDOW2-4, TRCKIDLE, MCHLTNG3) or 0x2E (2: BEAR1,
  BEAR5). Meaning unknown (a priority or a distance class would fit).
- 452 sound blocks, 301 distinct names. 7 variants name effects that are in no set (KITTY1,
  MRSSHIT, FISHLINE, WTCHHIT, CNSTWKR1, MLKBTTL3, MLKBTTL2): the game drops them.
- Keywords: 9/9 named (`keywords/SPB.tsv`, tentative).
- Every variant has one token order, `Effect "NAME" [Ignored <value>] [AtPlayer] Volume <int>`;
  146 of the 452 blocks have an empty name. No name is longer than 8 or has a '.'.
- Converter `sfx`: `GAME.SPB.json` (sounds in file order: `written` as in the file, `name` the
  sound it adds to, each variant's effect, ignored value, at_player, volume, and the sets
  holding its effect, `set:index`). Rebuilt from the JSON (`sfx.write_spb`, variants in the
  order above, which the reader requires): 1/1 identical.

### SRB: an object's sound bank (token file)

- Read by `SfxBank_ReadSrb(name, bank)` (srb_reader.cpp) from `GAMEDATA\AUDIO\<name>.SRB` if
  it exists (`SfxBankList::get`/`load`, from `SfxHandle::open`: `GameObject::openSounds` passes
  the object description's sound name, else the description's own name). 253 files (object
  names: `AADOG`, `SCPBOY`, `UI`, ...).
- Grammar: `SoundBank [ n ] { (<id keyword> "sound") * n }`. The keyword is 0x29 + id; the
  entries fill the bank from the last index down. The sound name is looked up in the registry
  (`SfxRegistry::findInSet`, the bank name unused; case-insensitive). The cheats `SCREAM` and
  `THUNK` (`gCheatCodes`) replace the sounds of ids 0 and 1 with "SCREAM" / "METALBIG".
- Ids: `GameObject::playSound(id)` plays bank id `id - 0xA1`; the OBB interpreter plays ids
  0xA1..0x106 (`ScriptedObject`, keyword = id). `gObbKeywords` names 0xA1..0xE7 (`S_Hit1` ..
  `S_LGJUMP`, plus `S_QUIET`/`S_QUIET_LOOPS` 0x9F/0xA0 which stop sounds), so SRB keyword
  0x29 + k is the game's own name of id 0xA1 + k: 71 names `confirmed`. Ids 0xE8..0x106 (SRB
  0x70..0x8E) have no name in the table; they are the UI's and the paperboy's (code plays them
  with literals: 0xEA..0xFF, 0x104 in ui_*, menu_*, route_map, tutorial; `UI.SRB` holds most):
  named `Sound_<id>` placeholders (31, tentative). Most used: S_Hit2 (207 files), S_Hit1 (204),
  S_Occ (44), S_Warn (41).
- 781 entries; 13 name no SPB sound (UI: ctrlrmap, dlvrperc, english, german, highscor,
  scortaly, wmlvlsel; SCPBOY/SCPGIRL: pbdie; ZAMNKY: zaorgno; ...): those ids play nothing.
- Keywords: 103/103 values used named (1 header + 102 ids; 71 confirmed).
- Entry order varies (18 files are not sorted by id: UI, SCPBOY, SCPGIRL, the bosses, ...).
- Converter `sfx`: `srb/<NAME>.json` (entries in file order with id, game id, keyword, sound,
  its variants resolved) and `srb.tsv` (one row per entry: effects as `name@set:index`).
  Rebuilt from the JSON's `id` and `sound` (`sfx.write_srb`): 253/253 identical.

### MBK: text list

- `AUDIO/AUDION64/GAMEMSC.MBK` is the song list (`MusMusicBank::readSongNames`: `atoi` of the
  first line, then one line per song, `GolStream::read` line reads, 8 characters kept): 57
  songs.
- The seven `MOVIES/<m>/<bank>.MBK` have the same shape but list the movie bank's effect names
  (upper case, one per effect, count = the BFX's). No code reads them (`MusMusicBank::load` is
  only called with `GAMEMSC`): the converters use them as the movie effects' names.

### SBK: text list (unread)

- A blank line, a count, then `name.pcm` lines: the source sample files of a bank. No code
  reads `.sbk` (no such string; `files.py` lists `MusSoundBank (.sbk)` as the reader, which is
  wrong).
- Movie banks (7): one name per sample, the same as the MBK names (different case) except
  TITLE.SBK sample 2 `jnkyrdbk.PCM` (MBK `JNKYRDG1`; the data is JNKYRDG1's, identical to
  TRAILER 11 and INTRO 8) and END.SBK, which lists 8 of END's 10 (PGRLTAKE, TAKETHAT missing).
  The `audio` kind uses the SBK spelling where it agrees with the MBK.
- `AUDIO/AUDION64/GAME.SBK` lists 23 names (bbfire, bbhit, ..., robot1, ufo1, dish, sos2) that
  match no effect or sample name of any bank and no bank has a GAME.PTR: a leftover, unused.

### Movie banks

| Movie dir | Bank (CEB names) | Effects | Names |
|---|---|---|---|
| TITLES | INTRO, HVSINTRO, TITLE | 14, 7, 4 | MBK; SBK spelling |
| FTONE | BOSS1 | 17 | MBK; SBK |
| FTTWO | BOSS2 | 19 | MBK; SBK |
| FTTHREE | BOSS3 | 11 | MBK; SBK |
| GAMEEND | END | 10 | MBK; SBK for 8 |

The movie banks are distinct from the AUDION64 sets of the same name (MOVIES/FTONE/BOSS1 has 17
samples, AUDION64/BOSS1 13).

### Sound sets per level

`gLevelSoundSetsA/B` (`char[28][8]`, main `.data`, read from the us ROM by `sfx`; `sets.json`):
level k loads General, A[k], B[k] (B[26], B[27] empty). The level index is
`GameSubContext::levelIndex`; songs 0..27 of GAMEMSC.MBK line up with it by name (STTutor ..
FTThree), which `sets.json` shows (the song column is a reading, not code evidence).
