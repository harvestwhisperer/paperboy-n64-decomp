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
`GolFileParser::init`, which clears them). The longest string in the archive is 59 bytes. Encoders used the compact forms freely: a vertex list is a struct of
`q0 q0 q0 q12 q12 u8 u8 u8 u8` repeated, so the same field can be any numeric token.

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
The generic dump uses the rows with an empty context. Names come from the reader's code
(`tentative`) unless the game has them (`confirmed`): only OBB does, `gObbKeywords` (540 names,
`src/seg2/obb_loader.cpp`).

## Per-format notes

To be filled by the per-format research (`research/assets/`).
