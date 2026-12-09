# Assets

`make split` extracts the LJAM archive's files to `assets/jam/GAMEDATA/...` (their bytes as the
game loads them; `tools/assets/ljam.py`), and the build packs `game.jam` back from that tree and
`config/jam/layout.tsv`, so an edited file goes into the ROM. `make assets`
(`tools/assets/extract.py [KIND ...]`) writes the converted forms to `assets/extract/<kind>/`.
Everything under `assets/` is generated and never committed. Formats: `docs/resources.md`.

| Kind | Writes | Count |
|---|---|---|
| `files` | `index.tsv`: every entry with offset, size, shared block, extension, format, reader | 4,056 entries |
| `tokens` | `GAMEDATA/.../<file>.txt`: every token file in the lossless text form | 3,444 files |
| `textures` | `GAMEDATA/.../<NAME>.png`: every BMP as an indexed PNG, the users' colour key as `tRNS`; `index.tsv` | 473 images |
| `materials` | `GAMEDATA/.../<file>.json`: texture sets, material databases, the image database, textures resolved to the PNGs; `index.tsv` | 263 TDB, 263 MDB, 1 IDB |
| `fonts` | `GAME.FDB/` (the debug font cut into glyphs), `text/{main,title,paper}.json` + sheet PNG (the text drawer's fonts, character maps from code `.data`) | 4 fonts |
| `models` | `GAMEDATA/.../<STEM>.glb` + `.json` per model set: mesh (skinned where the GDB has bone commands), skeleton, animations named `<AS_state>/<name>`, ODB parts as nodes, textured materials; `index.tsv` | 636 sets |
| `volumes` | `GAMEDATA/.../<FILE>.json` + debug `.glb` per BVB (collision), BBB (bone boxes), BDB (BSP leaves) | 72 files |
| `levels` | `<path>.json` for LDB/OCB/SCB/UDB/PGB; `index.tsv`/`index.json` (the 29 levels with their files, scripts, headlines); `overview/<level>.txt`; `ui/<db>.txt` (screens) | 260 files, 29 levels |
| `gamedata` | `STBASIC.DMB.json/.txt` (the demo's timeline), `MASTER.EDB.json/.txt` (effects) | 2 files |
| `headlines` | `HEADLINE.txt`, `GENERAL.txt` (UTF-8, `%`-codes explained), `lists.txt`, JSON | 288 headlines, 28 lists |
| `scripts` | `GAMEDATA/.../<file>.OBB.txt`: object behaviour scripts with the game's own names; `index.json` (objects, states, events, cross-references) | 251 scripts, 9,029 statements |
| `cinema` | `MOVIES/<m>/<file>.json` (movie sets, scenes, worlds, references resolved), `<SET>.timeline.txt`; `index.json` | 34 files |
| `audio` | `<dir>/<BANK>/NNN_<name>.aifc` (VADPCM, codebook, loop) + `.wav` (`smpl` loop, root key); `index.tsv`, `banks.tsv` | 22 banks, 697 samples |
| `songs` | `<NAME>.mid` (format 1), `GENMIDI.sf2`; `index.tsv` (song number, where the code starts it), `waves.tsv` | 57 songs |
| `sfx` | `<dir>/<BANK>.json` (effect banks), `sets.json` (sets per level), `smb/<NAME>.json` (sets' effect names), `GAME.SPB.json`, `srb/<NAME>.json`, `srb.tsv` | 21 banks, 538 effects, 14 sets, 301 sounds, 253 object banks |

Every kind fails loudly: `extract.py` exits 1 and lists each file it could not convert (none
now). The whole run takes about a minute and writes about 130 MB.

Estimates and conventions the outputs rely on (details in `docs/resources.md`):
- Models keep the game's z-up numbers under a root node turned to glTF's y up; quaternions are
  written conjugated (the engine's matrices are row-vector). Handedness is assumed, not shown
  by a rendered frame.
- A material name found in several loaded sets resolves to the model's own MDB first, then the
  same directory, then `TRACKOBJ/S`'s shared sets: the game's real order is load order.
- libmus has no per-sample rate: samples carry the rate they play at as the game plays them
  (effects at note 19 of a 28,800 Hz output, about 5.4 kHz).
- Sample names come from the sound set lists (SMB, MBK, SBK) where they line up.

## Rebuilding from the converted forms

`tools/assets/rebuild.py [KIND ...]` builds the files whose converted form was edited and writes
them into `assets/jam/`; `make` then packs them into the ROM. A converted file counts as edited
when it differs from what `extract.py` would write from the archive's current file, so untouched
or stale forms never overwrite anything; one file edited in two forms (say its `.txt` and its
JSON) with different results is an error. `make assets-check` is the round-trip gate: it
converts each rebuilding kind into a temporary directory, builds every file, and fails unless
each comes back byte-identical.

| Kind | Built from | Rules | Round trip |
|---|---|---|---|
| `tokens` | `tokens/GAMEDATA/.../<file>.txt` | the text form as written (value types, structs and repeats are in the text) | 3,444/3,444 |
| `materials` | `materials/GAMEDATA/.../<file>.json` (TDB, MDB, IDB) | each entry's `name` and `keywords` in order; TDB `color_key`/`param`, IDB `color_key`/`color` give those keywords' numbers; MDB keywords carry their arguments (alpha function and blend factors by name); flags, shading, blend, resolved textures and images are derived and ignored | 527/527 |
| `textures` | `textures/GAMEDATA/.../<NAME>.png` | the BMP's size and depth stay; an indexed PNG (indices within the depth) or an RGB(A) PNG using only palette colours; alpha is ignored (colour keys come from the TDB/IDB/FDB) | 473/473 |
| `sfx` | `sfx/smb/<NAME>.json`, `sfx/GAME.SPB.json`, `sfx/srb/<NAME>.json` | list order is file order. SMB: `effects[]` `name`, `loop` (`index` derived). SPB: `sounds[]` `written` (the name as written, `""` continues the previous sound) and `variants[]` `effect`, `ignored` (an SPB keyword name, `kNN`, or null), `at_player`, `volume` (an integer), written in that order; `name`, `in_sets`, `variants_without_set` derived. SRB: `entries[]` `id` (keyword 0x29 + id), `sound`; `entry`, `game_id`, `keyword`, `in_spb`, `variants` derived. Names are kept as written (the game cuts them to 8). The effect banks (BFX JSON, `sets.json`, the TSVs) are readings and are not rebuilt | 268/268 (14 SMB, 1 SPB, 253 SRB) |
| `cinema` | `cinema/GAMEDATA/MOVIES/<m>/<file>.json` (CDB, CEB) | only `movie_set` (CDB) / `scene` (CEB) counts: blocks and fields are written in the JSON's order and only those present (the reader keeps the file's); JSON ints and floats must match the field's type; derived and ignored: an event's `end`, `world_camera`, `world_object`, a movie's `frames`, `file`, the scene path, `refs`; the timelines and `index.json` are for reading. WDB is not rebuilt (11 of 16 need struct rules; the other 5 are empty) | 18/18 (9 CDB, 9 CEB) |
| `gamedata` | `gamedata/STBASIC.DMB.json`, `MASTER.EDB.json` | fields in the JSON's order; DMB events by `eventName` (`event` derived), stick one token per axis, `frames` last; EDB sections and record fields in order, `mode` by name, `ignored` runs written in place (keyword names, `{"str": s}`, numbers); the `.txt` forms are for reading | 2/2 |
| `headlines` | `headlines/HEADLINE.HDB.json`, `HEADLINE.HLB.json`, `GENERAL.HLB.json` | HDB entries by `kind` and `conditionName` (names), `headline`, `operand`; `kindValue`, `condition` derived; HLB `number`, `title` (latin-1 characters for the Windows-1252 bytes), `page`; `text` derived; the `.txt` forms are for reading | 3/3 |
| `levels` | `levels/GAMEDATA/.../<file>.json` (LDB, OCB, SCB, UDB, PGB) | each record's `order` (keyword names in file order, repeats and skipped keywords included) says which keywords are written, its fields give their operands; derived, ignored: OCB `className`, `flags`, `unk20`, model slots no Model keyword names; LDB `count`, `use.flags`, `props.kind`/`type`, `coin`; UDB `index`, `kindName`, `unk54`, `unk58`; PGB `unk20`, `ignored`; index/overview/ui outputs | 260/260 |

Converters that write JSON build their files as plain tokens (`_gamedata.Writer`), compiled the
way the original tools did (`gol_bin.compile_tokens`: i32 and f32 values, `EXT` keywords from
0x100, a run of 4+ same-type tokens as one `REPEAT`). That reproduces every file without struct
definitions (1,476). The material exporter's structs are recovered too (a keyword with a fixed
count of numbers, defined just before the token that precedes its first use: MDB
`Ambient`/`Diffuse`, TDB `ColorKey`); the model formats' structs (GDB, ADB, SDB, BVB, BDB, 11
WDB) are not yet.

Images are encoded in archive order with the recovered LZSS encoder (`tools/assets/_lzss.py`),
which replays the original tool's block buffer (`config/jam/bmp_buffer.tsv`); an edited image
compresses validly whatever that buffer holds. When an edited file shares its data block with
other entries (the same image in several directories), `ljam.py pack` stores it separately
and says so; edit every copy to change them all.

The level databases' JSON (`levels`) keeps values as the files write them: ints and floats as
JSON `1` and `1.0`, the OCB's Yes/No fields as `"Yes"`/`"No"`, keyword values as the reader
maps them (OCB `kind`, `class`, `unk60`, UDB `kind`; `"0x.. (ignored)"` for one the reader
drops). To add a field, add its keyword to the record's `order` where it should go; a field
no keyword of `order` takes, or a keyword whose field is missing, fails the file. Writers:
`_ldb.write`, `_formats.write_ocb/scb/udb/pgb` (formats: `docs/resources.md`).

A single token file can also be built by hand: `tools/assets/gol_bin.py build X.GDB.txt
assets/jam/GAMEDATA/.../X.GDB`.

## Archive contents

| Directory | Files | What |
|---|---|---|
| `UI/` | 813 | front-end screens (`.LDB`), their models (`.GDB/.MDB/.TDB/.SDB/.ADB/.ODB` sets), headlines (`.HDB/.HLB`) |
| `TRACKOBJ/<letter>/` | 1,301 | object models by first letter, with skeletons, animations and attachment points |
| `TRACKS/<track>/` | 365 | each level's ground model, materials, textures, BSP (`.BDB`), bounds (`.BVB`), scripts |
| `LEVELS/` | 236 | level databases (`.LDB`), object placements (`.OCB`), routes (`.SCB`), level lists (`.UDB`), ground types (`.PGB`) |
| `OBF/` | 247 | object behaviour scripts (`.OBB`), the effect database `MASTER.EDB` |
| `MOVIES/<movie>/` | 468 | cinematics (`.CDB/.CEB/.WDB/.IDB`), their models and sound banks |
| `AUDIO/` | 371 | libmus banks (`.PTR/.WBK`), songs and effects (`AUDION64/*.BIN/.BFX`), sound tables (`.SMB/.SRB/.SPB`) |
| `FONTS/` | 171 | font glyph images and models |
| `FX/` | 78 | effect textures and models |
| `DEMOS/` | 1 | the attract-mode demo (`STBASIC.DMB`) |
