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
| `models` | `GAMEDATA/.../<STEM>.glb` + `.json` per model set: mesh (skinned where the GDB has bone commands), skeleton, animations named `<AS_state>/<name>`, ODB parts as nodes, textured materials; the JSON has all the files hold; `index.tsv` | 636 sets |
| `volumes` | `GAMEDATA/.../<FILE>.json` + debug `.glb` per BVB (collision), BBB (bone boxes), BDB (BSP leaves) | 72 files |
| `levels` | `<path>.json` for LDB/OCB/SCB/UDB/PGB; `index.tsv`/`index.json` (the 29 levels with their files, scripts, headlines); `overview/<level>.txt`; `ui/<db>.txt` (screens) | 260 files, 29 levels |
| `gamedata` | `STBASIC.DMB.json/.txt` (the demo's timeline), `MASTER.EDB.json/.txt` (effects) | 2 files |
| `headlines` | `HEADLINE.txt`, `GENERAL.txt` (UTF-8, `%`-codes explained), `lists.txt`, JSON | 288 headlines, 28 lists |
| `scripts` | `GAMEDATA/.../<file>.OBB.txt`: object behaviour scripts with the game's own names, lossless (they rebuild); `index.json` (objects, states, events, cross-references) | 251 scripts, 9,029 statements |
| `cinema` | `MOVIES/<m>/<file>.json` (movie sets, scenes, worlds, references resolved), `<SET>.timeline.txt`; `index.json` | 34 files |
| `audio` | `<dir>/<BANK>/NNN_<name>.aifc` (VADPCM, codebook, loop) + `.wav` (`smpl` loop, root key), `bank.json` (the bank's samples in order); `index.tsv`, `banks.tsv` | 22 banks, 697 samples |
| `songs` | `<NAME>.mid` (format 1), `<NAME>.song.txt` (the file as text), `GENMIDI.sf2`; `index.tsv` (song number, where the code starts it), `waves.tsv` | 57 songs |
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
forms never overwrite anything (after a change to the converters run `make assets` again: their old
output would count as edited); one file edited in two forms (say its `.txt` and its
JSON) with different results is an error. `make assets-check` is the round-trip gate: it
converts each rebuilding kind into a temporary directory, builds every file, and fails unless
each comes back byte-identical.

| Kind | Built from | Rules | Round trip |
|---|---|---|---|
| `tokens` | `tokens/GAMEDATA/.../<file>.txt` | the text form as written (value types, structs and repeats are in the text) | 3,444/3,444 |
| `materials` | `materials/GAMEDATA/.../<file>.json` (TDB, MDB, IDB) | each entry's `name` and `keywords` in order; TDB `color_key`/`param`, IDB `color_key`/`color` give those keywords' numbers; MDB keywords carry their arguments (alpha function and blend factors by name); flags, shading, blend, resolved textures and images are derived and ignored | 527/527 |
| `textures` | `textures/GAMEDATA/.../<NAME>.png` | the BMP's size and depth stay; an indexed PNG (indices within the depth) or an RGB(A) PNG using only palette colours; alpha is ignored (colour keys come from the TDB/IDB/FDB) | 473/473 |
| `sfx` | `sfx/smb/<NAME>.json`, `sfx/GAME.SPB.json`, `sfx/srb/<NAME>.json` | list order is file order. SMB: `effects[]` `name`, `loop` (`index` derived). SPB: `sounds[]` `written` (the name as written, `""` continues the previous sound) and `variants[]` `effect`, `ignored` (an SPB keyword name, `kNN`, or null), `at_player`, `volume` (an integer), written in that order; `name`, `in_sets`, `variants_without_set` derived. SRB: `entries[]` `id` (keyword 0x29 + id), `sound`; `entry`, `game_id`, `keyword`, `in_spb`, `variants` derived. Names are kept as written (the game cuts them to 8). BFX (`sfx/<dir>/<BANK>.json`): `wave_table` and `effects[]` `priority`, `wave` (index in `wave_table`), `envelope`, `pan`, `volume`, `note` (0..95), `ticks`; the rest derived. `sets.json` and the TSVs are readings | 289/289 (14 SMB, 1 SPB, 253 SRB, 21 BFX) |
| `cinema` | `cinema/GAMEDATA/MOVIES/<m>/<file>.json` (CDB, CEB, WDB) | only `movie_set` (CDB) / `scene` (CEB) / `world` (WDB) counts: blocks and fields are written in the JSON's order and only those present (the reader keeps the file's); JSON ints and floats must match the field's type; derived and ignored: an event's `end`, `world_camera`, `world_object`, a movie's `frames`, `file`, the scene path, `refs`; the timelines and `index.json` are for reading | 34/34 (9 CDB, 9 CEB, 16 WDB) |
| `models` | `models/GAMEDATA/.../<STEM>.json` (GDB, SDB, ADB, ODB) or `<STEM>.glb` (these, and a track's BDB) | the JSON is exact; the .glb is read back by node name and only the files whose part of it changed are built ("Editing models" below) | 2,026/2,026 from the JSON; each of the 636 .glb reads back as the same model, also after Blender |
| `volumes` | `volumes/GAMEDATA/.../<FILE>.json` (BVB, BBB, BDB) or `<FILE>.glb` (BVB) | BVB `materials[].name`, `vertices`, `faces`, `nodes`, `nodeForm`; BBB `boxes[]` `min`, `max` (one per bone); BDB `nodes`, `bounds`, `visibleLeaves`. A BVB whose vertices or faces changed gets new nodes ("Editing collision" below). The .glb files of BBB and BDB are for viewing | 72/72 (32 BVB, 23 BBB, 17 BDB) |
| `songs` | `songs/<NAME>.song.txt` or `<NAME>.mid` (BIN) | "Editing songs" below | 57/57 from the text; each .mid builds a song that plays the same |
| `audio` | `audio/<dir>/<BANK>/bank.json` and its samples' `.aifc`/`.wav` (PTR + WBK) | "Editing samples" below | 44/44 |
| `gamedata` | `gamedata/STBASIC.DMB.json`, `MASTER.EDB.json` | fields in the JSON's order; DMB events by `eventName` (`event` derived), stick one token per axis, `frames` last; EDB sections and record fields in order, `mode` by name, `ignored` runs written in place (keyword names, `{"str": s}`, numbers); the `.txt` forms are for reading | 2/2 |
| `headlines` | `headlines/HEADLINE.HDB.json`, `HEADLINE.HLB.json`, `GENERAL.HLB.json` | HDB entries by `kind` and `conditionName` (names), `headline`, `operand`; `kindValue`, `condition` derived; HLB `number`, `title` (latin-1 characters for the Windows-1252 bytes), `page`; `text` derived; the `.txt` forms are for reading | 3/3 |
| `levels` | `levels/GAMEDATA/.../<file>.json` (LDB, OCB, SCB, UDB, PGB) | each record's `order` (keyword names in file order, repeats and skipped keywords included) says which keywords are written, its fields give their operands; derived, ignored: OCB `className`, `flags`, `ownModel`, model slots no Model keyword names; LDB `count`, `use.flags`, `props.kind`/`type`, `coin`; UDB `index`, `kindName`, `allowsClockStop`, `untimed`; PGB `resetsPlayer`, `ignored`; index/overview/ui outputs | 260/260 |
| `scripts` | `scripts/GAMEDATA/.../<file>.OBB.txt` | the text as written (syntax below): every token in file order, record fields in their order, `5` an int and `5.0` a float; section counts, `Length` and `BYTE` sizes are computed; `( ... )` and `#` are commentary; one statement per line, checked against the interpreter's argument counts | 251/251 |

Converters that write JSON build their files as plain tokens (`_gamedata.Writer`), compiled the
way the original tools did (`gol_bin.compile_tokens`: i32 and f32 values, `EXT` keywords from
0x100, a run of 4+ same-type tokens as one `REPEAT`). That reproduces every file without struct
definitions (1,476); the other eight formats use structs, whose rules are recovered too
(`docs/resources.md`, "The original compiler").

Not rebuilt: `GENMIDI.sf2` (edit the bank's samples, kind `audio`), the text lists (`.MBK`,
`.SBK`: edit them in `assets/jam/`) and the `fonts` kind's outputs (edit the images and FDB).

### Editing models

`<STEM>.json` holds the four files: `model` (GDB: `materials`, `scale`, `vertices` as `x y z s t r g b
a`, `faces`, `commands`), `skeleton` (SDB), `animations` (ADB: per animation its fields and, per bone,
`rot` `[[frame, [x, y, z, w]], ...]` and `pos` `[[frame, [x, y, z]], ...]`), `odb` (ODB). `modelData`,
`animationData` (but `negativeBytes`), `state`, `files` and `notes` are derived. Frame counts, speed,
velocity, bounds and animation states are edited here.

`<STEM>.glb` (`tools/assets/_import_glb.py`) takes geometry, poses and keys from a 3D program:
- Keep the node names (`<STEM>.model`, the bones, `<STEM>.odb` and its records) and the animation
  names; the `.001` Blender adds to a name is ignored. Parts that differ from the original by
  rounding only keep the original numbers, so a moved vertex rewrites the GDB and nothing else.
- Meshes: triangles, anywhere in the scene but below `<STEM>.odb`; positions round to whole model
  units, each vertex follows its strongest joint, vertex colours and one UV set are used, materials
  go by name and must be in an MDB. A changed mesh is batched anew: not the exporter's commands,
  but the same triangles, and about the same size (over all the models 2% more vertices, 10% fewer
  commands).
- Bones can be added (last in the skeleton), not removed. Animations can be changed, not added:
  add one to the JSON (and its state to `odb`) first. A changed track's keys go to whole frames;
  one that was resampled (Blender's default) is thinned to the keys it needs.
- The 17 track models with a BSP (`.BDB`): the planes stay, changed triangles are cut at them and
  go to the leaves they lie in, and only those leaves are drawn anew (`_bsp.world_model`). Their
  boxes are refitted, and the visible-leaf lists gain every leaf the edit may have brought into
  view, up to the farthest pair the original lists have. The collision mesh is a separate file
  (`COLLIDE.BVB`); the model's scale cannot change.
- One file edited in the JSON and in the .glb is an error.

Blender (checked with 5.3, `tools/assets/blender_check.py`): import and export with the default
options work. To edit animations, set the scene to 30 frames a second before importing, so that
the keys fall on frames. What Blender loses, and what the importer makes of it:
- Vertex colours pass through 8-bit sRGB. A colour within that rounding of the old one at the same
  vertex keeps the old; a new one can be a step or two off.
- The alpha of vertices with an opaque material, and the colours of some materials in a mesh that
  has both opaque and blended ones, are not exported. They come back from the original for the
  triangles that were there; new triangles get white, or alpha 255.
- Bones are rebuilt from head, tail and roll: one moved by less than 1/200 of the skeleton's
  longest offset, or turned by less than half a degree, counts as unmoved.
- Without a skin (cameras, rigid sets) an animated bone's own pose is not exported; edit it in the
  JSON.

### Editing collision

A `.BVB` is a triangle mesh, a material per face, with a BSP tree of the faces' planes. Edit the
vertices, faces and materials in `<FILE>.BVB.glb` or `<FILE>.BVB.json`; `rebuild.py` then builds the tree
(`_bsp.collision_tree`) and puts the faces in its order. In the JSON leave `nodes` as they are: nodes
that were edited too are written as given. A face is solid from the side it is seen
counterclockwise; a two-sided wall is two faces. Vertices within 0.002 units of an old one are that
one. New trees are about the size of the originals and answer the game's ray test as well
(`research/assets/pass4.md`).

### Editing songs

`<NAME>.song.txt` is the file itself: the wave table (song wave: GENMIDI sample), the envelopes, and
for the master track and each channel its volume and bend streams (`97x2859`: 2,859 ticks of 97) and
its commands, one a line, named as in `lib/libmus/src/player_commands.c`. `note 36 vel 95 len 23`: a
libmus note (MIDI key less 12, before `Ftrans`), `rest` for 96; `vel 95!` makes the velocity the
default and turns velocities off until `Fvelon`; `len` is missing under `Flength`. `# 480` is the tick.

`<NAME>.mid` is what a sequencer edits (`_song.from_midi`); `GENMIDI.sf2` plays it. Any MIDI file can
replace a song, under its name:
- Every track with notes is a libmus channel, and more where its notes overlap; at most 15.
- Program (and bank, CC 0) is the GENMIDI sample: bank n / 128, program n mod 128.
- Used: velocity, volume (CC 7, times CC 11), pan (10), reverb (91), pitch bend and its range, fine
  tuning (RPN 1), tempo (whole beats a minute). Times round to 48 ticks a beat. Aftertouch and the
  sustain pedal are reported and ignored.
- The markers `loopStart` and `loopEnd` give the loop; without them the song plays once.
- Controllers for what MIDI has none for, undefined ones that players ignore: 20 the envelope (its
  number in the .song.txt), 21/22/23 vibrato delay, speed (0: off) and depth, 24 vibrato downwards,
  25/26 pan sweep (the speed's high 7 bits and low bit), 5 portamento (ticks). Without CC 20 a sample gets
  the envelope the song plays it with most.
- The envelopes themselves come from the song being replaced: edit them in the .song.txt, rebuild,
  then the MIDI.
- Notes above a sample's highest pitch are silent in the game; `rebuild.py` counts them.
- A file that only was saved again by another program does not count as edited.

### Editing samples

`bank.json` lists a bank's samples in order: `file` (the stem of the sample's files), `basenote`,
`detune` (cents, -128..127); `rate` is derived, the rate its WAV must have.
- An edited `.aifc` (VADPCM, as `vadpcm_enc` makes) is used as it is. An edited `.wav` (mono,
  16-bit, at `rate`) is encoded with the sample's codebook or a new one, whichever is closer, and
  the signal-to-noise ratio is printed. Both edited is an error. The loop is the file's own.
- A new entry with a new `file` adds a sample. Effects and songs use samples by number, so add
  at the end; a new effect also needs an entry in the BFX JSON and in the set's SMB.

### Images

Images are encoded in archive order with the recovered LZSS encoder (`tools/assets/_lzss.py`),
which replays the original tool's block buffer (`config/jam/bmp_buffer.tsv`); an edited image
compresses validly whatever that buffer holds. When an edited file shares its data block with
other entries (the same image in several directories), `ljam.py pack` stores it separately
and says so; edit every copy to change them all.

### Level databases

The level databases' JSON (`levels`) keeps values as the files write them: ints and floats as
JSON `1` and `1.0`, the OCB's Yes/No fields as `"Yes"`/`"No"`, keyword values as the reader
maps them (OCB `kind`, `class`, `unk60`, UDB `kind`; `"0x.. (ignored)"` for one the reader
drops). To add a field, add its keyword to the record's `order` where it should go; a field
no keyword of `order` takes, or a keyword whose field is missing, fails the file. Writers:
`_ldb.write`, `_formats.write_ocb/scb/udb/pgb` (formats: `docs/resources.md`).

### Script text (`.OBB.txt`)

```
Variables  # V<i> id = initial value
  V0 VAR_SPEED = 15
  V1 VAR_GENERIC = 0
Timers
  T0: EVENT EV_Timer0, Name "beam", Time 30 (0.99 s), LoopTime 0, LoopCount 0
Groups
  G0: G 0, Name "paperboy", Class "SCpboy"
MotionStates
  M0 MS_Stationary
BehaviorStates
  B0 M0(MS_Stationary) AS_IDLE
  B1 M0(MS_Stationary) AS_SHOOT
  B2 M0(MS_Stationary) AS_HIT1
Expressions
  E0:
    GETPBOK V1(VAR_GENERIC)
    IF V1(VAR_GENERIC)
      SHOOT I50 I0 I0 I2 I4 I0 S"AOray"
    ELSE
      B 0 (AS_IDLE)
  E1: -
TriggerScripts
  on EV_Near from G0("paperboy"):
    B0:
      E 0
    B1-B2: -
```

- Section names start at column 0; every other line is indented (how much does not matter).
  Sections come in the file's order; the game reads them in any order.
- `#` starts a comment; text in parentheses is commentary the compiler skips (names, seconds):
  `V5(VAR_GENERIC)` is `V5`.
- Entries are labelled in order from 0 (`V0`, `R0`, `F0`, `T0`, `G0`, `P0`, `M0`, `B0`, `E0`),
  and references are by number (`V5`, `G1`, `B 6`, `E 7`), so inserting an entry means
  renumbering the references after it.
- Record lines (Regions, Effects, Timers, Groups, Paths) are `<label>: field, field, ...` in
  any order and repeatable, as the loader takes them: `Name "s"`, `Class "s"`, `Radius f`,
  `Position x y z`, `Global`/`Local`, `Fixed`/`Spline`/`Loose`, `EVENT EV_*`, `Time n`,
  `LoopTime n`, `LoopCount n` (times in 33 ms ticks), `G n`, `IDs [n, ...]`. Another keyword
  is a field the loader ignores (no value).
- Numbers are integers where the game reads an int and floats with a point where it reads a
  float (`Radius 5.0`); the other kind is an error, since the game would read garbage.
- A script is a head line, `E<i>:` or `on EV_* [from G<n>] [in R<n>]:` (`G`/`R` 0..255, 255 is
  any), then its statements, one per line: an opcode and its arguments. An argument is a tag
  glued to a number (`V5` a variable by index, `I-14` a number, `T0`, `F1`, `G1`, `P0`, `R2`)
  or `S"text"`; `B n`, `E n`, `V VAR_*` and `EVENT EV_*` as statements take their value after
  a space. Code values are bytes (-128..255; the interpreter reads I/T/F/G/P/R signed, so
  `ROTATE I180` turns -76). `-` after the colon is an empty block.
- A trigger script's code is per behaviour state: `B<a>-B<b>:` (or `B<a>:`) entries cover
  consecutive states from B0, each with its statements or `-`.
- Strings are Latin-1, with the escapes `\"`, `\\` and `\xHH`.
- Section counts, `Length` and the code block sizes are computed. Errors name the line.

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
