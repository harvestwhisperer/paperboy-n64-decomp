# Levels, game data and headlines (assets pass 1, worker L)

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

## How the files are found

| File | Loaded by | Path |
|---|---|---|
| level list | `GameSession::create` by `gGameSettings->difficulty`; `GameSettings` (re-read, `create` 0) | `LEVELS\EASY.UDB`, `MEDIUM.UDB`, `HARD.UDB` |
| level database | `LevelTable::load` (`Ldb_Read(path, this, 0, 1)`) | `levels\<name>.LDB` (`.LDF` when `GameContext::unk10` is 0: the text build); `<name>` is the UDB's 0x29, "Empty" without level data |
| level route | `Route::load` (`Scb_Read`) | `levels\<name>.scb` |
| object descriptions | `GameSession::create` → `ObjectDescDb::load(name, 0x4100)` | `LEVELS\<level>.OCB` (`GameSubContext::unk17C`), `LEVELS\<page>.OCB` in state 3 (`gHeadlineDb->unkC4`), `EMPTY.OCB` without a level, `CHARDEFS.OCB` when `unk124` (not in the archive) |
| UI descriptions | `GameSession::create` → `loadFromDir("UI", ..., 0x200)` | `UI\IGUIDEFS.OCB` (state 5), `LEVELMAP` (4), `PAPER` (3), `CINEMA` (6), `MEMCARD` (7), else `UIDEFS` |
| UI databases | `UiLevelDb::load("UI", file)` from the state's `enter` | `UI.LDB` (FrontEndState), `MT.LDB` (LevelState), `PREGAME.LDB` (PregameState), `PAPER.LDB` (PaperState), `CINEMA.LDB` (CinemaState), `MEMCARD.LDB` (MemcardState); in game also `UiLevelDb::loadHazard` |
| hazard UI database | `UiLevelDb::loadHazard` by `gLevelHazards[level]` | `UI\ALIEN BRAIN DYNAMITE FLAG FIRE ZOMBIE FROG MBOX ANIMAL .LDB` (types 1..7, 9, 10) |
| headline scene | `PaperState::enter` (`WorldLevelDb::load`) | `LEVELS\<page>.LDB` (`gHeadlineDb->unkC4`, the HLB's scene name) |
| ground types | `GameSession::create` → `GroundTable::load` | `LEVELS\GROUND.PGB` |
| demo | `GameSession::create` when `GameSubContext::unk168` | `demos\<unk16C>.DMB` (`Dmb_Read` adds `.DMB`, returns quietly when missing) |
| effects | `EffectMaster::init` (directory `OBF`) | `Master.EDB`; resources from `FX\` (`loadResources`) |
| headline lists | `HeadlineDb::load` → `Headline_LoadLists` | `UI\headline.hdb` |
| headline texts | `HeadlineDb::loadPage` → `Headline_LoadPage` | `UI\HEADLINE.HLB`, `UI\GENERAL.HLB` |

`SessionRunner::begin` passes `"paperboy.udb"` to `GameSession::create`, which never uses it:
there is no such file.

## LDB: level and UI databases (118 files)

`Ldb_Read(path, section, link, a3)` (`src/seg2/ldb_reader.cpp`) reads a `LevelDb` section and
hands each new `ObjectRecord` to the section's `createObject(rec, a3)`: `LevelTable` and
`WorldLevelDb` make game objects (`GameObjectManager::makeObject`; `WorldLevelDb` then poses
them), `UiLevelDb` makes UI elements (`UiManager::buildElements`). With `link` the object
descriptions are linked afterwards (`ObjectDescDb::func_800F4D48`).

Files: `LEVELS\` 102 (29 levels including `EMPTY`, 73 headline scenes `Z*`), `UI\` 16 (6 state
databases, 9 hazard databases, `TUTOR.LDB`).

Top level, until 0x33 (any other keyword is a parse error):

| Keyword | Name | Operands | Into |
|---|---|---|---|
| 0x27 | SourceFile | string | `LevelDb::unk4` ("game.LDF", "UI.LDF": the text file it was built from) |
| 0x28 | LevelName | string | `unk8` ("Level1", "Menu1") |
| 0x29 | Description | string | `unkC` ("Sample LDF File" in every file) |
| 0x2A | Date | string | `unk10` ("7/28/98") |
| 0x2B | (none) | string | skipped; no file |
| 0x2C | TextureFile | string | `unk14` ("game.TDF") |
| 0x2D | SkippedRecords | `[n] {` n × `{` 0x2E..0x31, or 0x32 string int, `}` `}` | dropped (`Ldb_SkipRecords`); no file |
| 0x91 | Colors | `[n] {` n × r g b `}` | `UiCommandRegistry` colours; no file |
| 0x66 | Commands | `[n] {` n × name, event keyword, key keyword `}` | `UiCommand`: run by name and event, the key selects the handler (`gUiCommandHandlers`) |
| 0x95 | Camera | `{` 9 floats `}` | `LevelDb` 0x1C, 0x34, 0x28 (position, direction, up; name a guess); 107 files |
| 0x33 | Objects | `[n] {` n × `{` object `}` `}` | the object list; ends the file |

An object is a run of keywords until `}` (`Ldb_ReadObject`):

| Keyword | Name | Operands | Into |
|---|---|---|---|
| 0x34 | Id | string, int | the string is skipped; the int is `ObjectRecord::unk9` → `GameObject::unk64`, the number SCB house keys and `ObjectDescDb::findObject` match |
| 0x35 | (none) | one token | skipped; no file |
| 0x36 | Desc | string | `desc`: the OCB description of that name, marked used |
| 0x37 / 0x38 / 0x39 | Position / UpVector / Direction | 3 floats | `setPos`, `setUp`, `setDir`; no file (0x3A is used) |
| 0x3A | Placement | 9 floats | position, direction, up (`setPos`, `setOrientation`) |
| 0x3B | Script | string | `unk4E`: the OBB used instead of the description's (386 objects) |
| 0x3C | (none) | int | `unk4B`; 0 (three objects 6), no reader found |
| 0x3D / 0x3E | PoseAnim / PoseTime | int | `unk4C`/`unk4D` → `ScriptedObject::setPose(anim, seconds)` (WorldLevelDb only) |
| 0x3F | Scale | float | `unk40`, default 1.0, never read (name a guess) |
| 0x40 | (none) | token, int, then 0x53 | dropped; no file |
| 0x41 | Paths | masked list of paths | `Path` (below) |
| 0x49 | Spheres | masked list: anchoring, radius, 3 floats | `Region` (`setAttached`, `setWorldPos`) |
| 0x4C | DataBlocks | masked list: name, `[size] {` ints `}` | `GroupDef` bytes |
| 0x4D | Values | masked list: int each | the object's values |
| 0x4E | (none) | int | dropped |
| 0x4F | UseFlags | int, then an int when `& 0x7000` | `unk48`/`unk4A` → `GameObject::unkCC/unkCE` |
| 0x50 | Variant | int | `setVariantOnce` |
| 0x51 | (none) | token, int | dropped |
| 0x52 | Coin | | `setCoin(1)` (36 objects) |
| 0x56..0x5F, 0x82 | link keywords | string | properties `names[slot]` (below) |
| 0x60 | Label | string | `ObjectRecord_Props::text` |
| 0x61, 0x64, 0x65, 0x6D, 0x92, 0x93 | block keywords | block | the properties block of a type (below) |
| 0x6C | Color | 4 ints | `ObjectRecord_Props::setColor` |
| 0x77 | Hidden | int | `setHidden` |

A masked list is `[n] [mask] {` items `}`: item i is read only when bit i of the mask is clear
(`LdbMask`, `LevelRecord::testFlag`); the mask is also kept in `ObjectRecord::unk70[0..3]` and the
skipped entries come from the object's script (`setupPaths`/`setupValues`... in makeObject). Most
lists are fully masked (`Values [2] [-1] { }`: 4,427 of 4,449).

A path: anchoring 0x4A Relative / 0x4B Absolute (`Path::setRelative`), any 0x42 (`Path::unk1C`;
no file), closure 0x43 Closed / 0x44 Open, type 0x45 (type 0) / 0x46 Polyline / 0x47 Spline
(with a tension float) / 0x48 (type 3), then `[n] {` n × (flag int, 3 floats) `}`.

UseFlags (`GameObject::unkCC`): day bits 0x1/0x2/0x4 at a subscriber's house and 0x10/0x20(/0x40)
at the others (`House::isShownToday`, `hideNotToday`), difficulties 0x100 easy, 0x200 medium,
0x400 hard (`matchesDifficulty`), 0x1000 more than / 0x2000 fewer than `unk4A` subscribers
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
| 7 | 0x93 ClearColor | `{` 4 ints `}` | `Unk_800B5968::render` |

The keywords inside the blocks are markers (skipped by `nextToken`). The event keywords of the
command table reuse the link values: 0x58 Select, 0x59 Back, 0x5B Up / 0x5C Down
(`UiVerticalSlider` release), 0x5D Right / 0x5E Left (`UiCommandItem::pressRight/Left`), plus
0x7A Focus, 0x7B Unfocus and 0x98 Tick. The command keys are the 41 keys of
`gUiCommandHandlers` (0x68..0xA9, named after the handlers; 0x9E LeaveFrontEnd from its
behaviour; 0x99, 0xA3, 0xA5 unnamed).

Counts: 6,470 objects (5,828 in `LEVELS\`), 352 with a type-1 block, 234 captions, 28 level
signs, 24 option items; command tables in 6 UI files (111 in `UI.LDB`).

Odd cases: `TUTOR.LDB` is never read (`gLevelHazards` gives the three stunt levels type 8, which
`loadHazard` has no case for; its object is `STUTPAP`). The text-file names the headers keep
(`game.LDF`, `UI.LDF`, "7/28/98") are the same in every file. `Ldb_ReadProps` writes
`names[slot]` for a special slot of another block type (a buffer overrun); no file does it.

Keyword table: 98 of the 103 values the files use are named (unnamed: 0x3C, 0x90 and the
command keys 0x99, 0xA3, 0xA5), plus 8 named that the reader knows but no file uses.

Converter: `levels/GAMEDATA/<path>.LDB.json` (header, camera, commands, objects with their
paths, spheres, data blocks, values, use flags decoded and properties by element type);
`levels/overview/<level>.txt` (levels and scenes), `levels/ui/<db>.txt` (UI elements with their
class, links and texts, then the command table).

## OCB: object descriptions (109 files)

`Ocb_Read(name, flags)` (`src/seg2/ocb_reader.cpp`): `0x35 [n] {` n × `{` fields `}` `}` into
`gObjectDescDb` (`ObjectDesc`), each with the caller's flags ORed in. Files: `LEVELS\` 101 (28
levels, 73 scenes), `UI\` 6, `EMPTY.OCB` and `EMPTY_TS.OCB` in the root (2,378 descriptions).

| Keyword | Name | Operands | Into |
|---|---|---|---|
| 0x4B | Name | string | `setName`; unset variant model names take it |
| 0x58 0x59 / 0x68 0x69 / 0x63 0x64 | Model0, Model0b / Model1, Model1b / Model2, Model2b | string | `names[variant][part]`: the model base name (`TRACKOBJ\<first letter>\<name>.*`; variant 1 is a subscriber's house) |
| 0x3E | Kind | keyword | `kind`: 0x29→1, 0x36→2, 0x4C→3, 0x5D→4, 0x73→5, 0x7D→8, 0x42→9 (9: `GameObjectManager::unk4E0`, `pulsing_object`) |
| 0x2B | Class | keyword | `unk64`, the class built (31 values; `makeObject`, `buildElements`; OCB.tsv) |
| 0x78 | (none) | keyword | `unk60`: 0x27→1, 0x31→2, 0x40→3, 0x46→4, 0x48→5, 0x67→6, 0x75→7, 0x79→8, 0x7F→9, 0x80→10; else a parse error |
| 0x5B | Script | string | `unk8`: the OBB |
| 0x5C | SoundBank | string | `unk10` |
| 0x6C / 0x6B | Spawn / SpawnCount | string / int | `unk9E` / `unk94`: objects of another description made ahead (makeObject) |
| 0x60 | Points | int | `points` |
| 0x45 | Brightness | int | `unk9A` → `setBrightness` |
| 0x52, 0x53, 0x55, 0x6D, 0x2F | (none) | int | `unk7C`, `unk7D`, `unk70`, `unk78`, `unk74` |
| 0x37 FollowsGround, 0x5A Upright, 0x50 FullSize, 0x66 HasBbb, 0x3A, 0x3B House, 0x3C NoGroundTilt | | Yes/No | flags 1, 2 (No sets it), 0x8000 (No clears it), 0x400, 0x800, 0x1000, 0x2000 |
| 0x5F PassThrough, 0x28, 0x4D, 0x61 | | Yes/No | `unk84`, `unk88` (`GAMEOBJ_SOUND_8`), `unk80 = 0`, `unk8C` |
| 0x7A | (none) | | `unk20 = 1` |
| 0x7B | AllResources | | clears flags 0x4000 (`StaticWorldObject::load` asks for parts 0xF, not 9) |
| 0x38, 0x4E / 0x3D, 0x44 Comment | | token / string | skipped |

0x76 Yes and 0x43 No are the values. Odd cases: 0x7B is written `0x7B Yes` in the files (567
times): the reader takes no operand and its loop ignores the Yes. 0x44 holds a free-text comment
("Trailer Trash Girl"). `EMPTY_TS.OCB` (one description "x", "TOOL X") has no reader;
`CHARDEFS.OCB` is named by the code but absent.

Keyword table: 50 of the 72 values in the files are named; the unnamed are the fields stored
without a known use and the Kind and 0x78 values.

Converter: `levels/GAMEDATA/<path>.OCB.json`, a description per entry with the resolved model
names, class (number and name), flags (with the loader's 0x4100/0x200) and the raw fields.

## SCB: routes (29 files)

`Scb_Read` (`src/seg2/pgb_scb_reader.cpp`) fills `gRoute`'s houses:
`[0x2F x y z]` (read, dropped; all but `EMPTY.SCB`), `0x27 [n] {` n × (`0x28 0x2B [m]` name `{`
m × (object name, number) `[0x2E x y z }]`) `}`. 0x28 House and 0x2B Keys are skipped markers;
the keys are `House::addKey(name, number)`: `House::joinObjects` attaches the object of that
description and Id number (`ObjectDescDb::findObject`). The house's first key is its mailbox
(`GOmail`), then the house model (`SShous`), then props. 0x2E's vector goes to `House::unk14` (no
reader found). A house without 0x2E ends with its `}` directly (the reader's test of the token).
256 houses in 13 files (the town levels and the tutorial); the other levels have none.

Converter: `levels/GAMEDATA/LEVELS/<name>.SCB.json`; the houses are listed in the level overview.

## UDB: level lists (3 files)

`Udb_Read(path, create)` (`src/seg2/udb_reader.cpp`):
`0x47 {` route settings `}`, `0x30` int, `0x2F` int, `0x2E` int, `0x27 [n] {` n × `{` level `}` `}`.

Route settings (`gRoute`): 0x48 Mode1 / 0x49 Mode0 (`Route::mode`), 0x4A..0x4E Threshold0..4
(`Route::setThreshold`). Then `gSecondsPerSubscriber` (0x30), `gPerfectTimeBonus` (0x2F),
`gDeliveryTimeBonus` (0x2E).

| Keyword | Name | Into |
|---|---|---|
| 0x28 | Title | `LevelInfo::unk0` ("AlphaVille"; `_` in a few titles) |
| 0x29 | Level | `name`: `LEVELS\<name>.LDB/.OCB/.SCB` |
| 0x2A | Track | `unkC`: the `TRACKS\<track>\` directory and the track's description |
| 0x2B | Number | `unk14` (= the index) |
| 0x2C | UnlockScore | `unk18` (`isLevelOpen`), 0 when `GameSubContext::unk10` |
| 0x31 | (none) | `unk1C` (`func_800CDE04`; 1 when `unk10`) |
| 0x2D | (none) | `unk2C` |
| 0x32 | StartSubscribers | `unk20` |
| 0x33 | Kind | `unk24` from 0x39 Town→0, 0x3A Stunt→1, 0x3C Hunt→2, 0x3B Obstacle→3, 0x3D Chase→4, 0x3E→5, 0x40→6, 0x3F Boss→7 (names from the levels' titles) |
| 0x34 | (none) | `unk28` (default 100) |
| 0x35..0x38 | BgColor1..4 | `unk44..unk50`, the four vertex colours of "BG" (`LevelState::enter`) |
| 0x41..0x43 | Grade1..3 | `unk30..unk38` (`calcGrade`) |
| 0x44 / 0x45 | (none) | `unk58 = 1` / `unk54 = 1`; no file |
| 0x46 | Picks | `[n] {` bytes `}` → `unk40`, one picked at random (`pickRandomEntry`) |

The three files list the same 29 levels in the same order (Training, AlphaVille, ...,
Invading Neptune, Empty) with different numbers.

Converter: `levels/GAMEDATA/LEVELS/<file>.UDB.json`, and the level index.

## PGB: ground types (1 file, `LEVELS\GROUND.PGB`)

`Pgb_Read`: `0x27 [n] {` n × `{` fields `}` `}` into `gGroundTable` (`GroundType`): 0x28 Name
string then a keyword kept as the id (`unk0`), 0x29 Effect (`name2`: a MASTER.EDB particle, e.g.
FXGRASS), 0x2B/0x2A/0x2C floats (`unk4`, `unk8`, `unkC`), 0x2D Reset (`unk20 = 1`; on RESET and
LAVA), 0x2E/0x2F floats (`unk24`, `unk28`). 13 grounds; their ids are the keywords 0x27..0x33 in
an order of their own (GRASS 0x27 ... EDGE 0x2E, SIDEWALK 0x2F, WOOD 0x30, OIL 0x31, RAMP 0x32,
LAVA 0x33): the `ground` context of PGB.tsv names them.

## DMB: the demo (1 file, `DEMOS\STBASIC.DMB`)

`Dmb_Read`: `0x27 0x28 level 0x29 seed` (`DemoRecording::setHeader`: the level index and the
`srand` seed), `0x2A` event pool size, `0x2B` int (`unk0`), `0x2C [n] {` n × `{` entry `}` `}`.
An entry: 0x2D Hold (frames it lasts after its first; `DemoRecording::advance`), 0x2E Stick
float (twice: the axes, `PlayerInput::updateAnalog`), 0x2F Events `[m] {` m × (`0x30` code
keyword `0x31` time) `}`. The code keyword minus 0x33 is the `PlayerInput::handleEvent` event
(press even, release odd: 10/11 right, 12/13 left, 14/15 lean back, 16/17 lean forward, 18/19
accelerate, 20/21 brake, 22/23 hop, 24/25 power-up, 26/27 throw left, 28/29 throw right, 30/31
camera zoom, 32/33 pause/resume, 0 stop). The file: level 1 (STBASIC), seed 1, 285 entries,
1,046 frames, ending with event 0.

Converter: `gamedata/STBASIC.DMB.json` and `.txt` (a timeline: frame, entry, hold, stick, events).

## EDB: effects (1 file, `OBF\MASTER.EDB`)

`Edb_Read`: sections `key [n] {` n × `{ 0x28 name fields }` `}`, any order: 0x27 Particles
(ParticleEffectRecord, 19), 0x37 Type1s (1), 0x3A Type2s (0), 0x3F Type4s (0), 0x42 Models (2),
0x44 PaletteCycles (7), 0x49 Trails (1). Fields per section: EDB.tsv; the particle ones go to
`ParticleSystem::setShape` (Width, Height, their Growth, Radius, Acceleration), `ParticleEffect::
emit` (Velocity, Spread, Count, Offset) and `update` (EmitPeriod, Steer); 0x35 Resource names the
texture set (`FX\<name>.TDB`), 0x43 Model a description, 0x3D Mode the keyword kept in
`EffectRecord::unk0` (0x27 by default; 0x28 makes a model effect grow, `ModelEffect`). Spread is
read × 1/256 and multiplied by -256..255, so the file's value is the amplitude.

Odd cases: the Particles, PaletteCycles and Trails sections have no `expectToken({)` after `]`:
the section's `{` passes as the first record's and that record's own `{` is a token the field
loop ignores (the file has the usual braces). The model records carry `0x35 Resource`, which
the model switch ignores (`0x43 Model` is read); FXffly (type 1) carries `0x3D Mode Particles`,
which type 1 ignores. Trails read `TrailWidth` pairs of floats for 0x4D, so 0x4B must come first.

Converter: `gamedata/MASTER.EDB.json` and `.txt` (records by section, ignored tokens listed).

## HDB: headline lists (1 file, `UI\HEADLINE.HDB`)

`Headline_LoadLists` (`src/main/headline_lists.cpp`): `0x27 [n] {` n × `{ 0x28 name 0x29 m`
entries `}` `}`; the name is the level code (`GameSubContext::unk17C`, from the level sign).
An entry is a kind keyword (extended, 0x101..0x107) and its operands: 0x101 Intro, 0x102 Event,
0x104 Ordered, 0x105 Random, 0x106 Random2: headline int and a condition keyword; 0x103
Conditional: condition keyword, headline int, operand int; 0x107 General: nothing. Conditions
(`HeadlineList::testCondition`): 0x3C Always (0), 0x31 Perfect, 0x32 Medal (operand: the level),
0x33 Medium, 0x34 Hard, 0x35 Boy, 0x36 Girl, 0x37/0x38 (RoundSummary `unk8`/`unkC`), 0x39
FewSubscribers, 0x3A NotEasy, 0x3B LevelFlag (0x103 only). Picking (`HeadlineDb::pickNext`): from
the list's current kind onwards, the first unused entry whose condition holds; Event entries only
when a script queued their number (`queueSpecial`); Random ones one time in four; General a
random GENERAL.HLB 0..80. 28 lists (the levels but Empty), 297 entries.

## HLB: headline texts (2 files, `UI\HEADLINE.HLB` 200, `UI\GENERAL.HLB` 88)

`Headline_LoadPage`: `0x27 [n] {` n × (number int, title string, scene string) `}`; the entry
whose number is `GameSubContext::unk158` gives the title (`HeadlineDb::setTitle`, drawn by
`UiTitleScreen::render`) and the scene (`setPageName`: `LEVELS\<scene>.LDB/.OCB`, 73 scenes). The
title's codes are `TextRenderer::drawFormatted`'s: `%C` new line, `%P` "Paperboy"/"Papergirl",
`%N`, `%L`, `%S<colour>`, `%V<action>`. Strings are Windows-1252 (one 0x92 quote).

Unreachable: GENERAL.HLB 81..87 (`randomGeneral` is `% 81`, the sequential walk stops at 81);
HEADLINE.HLB numbers no list names: 0, 77, 96, 118, 120..125, 140, 143, 144 (reachable only by
the sequential walk of `loadPage`, which shows 0..188).

Converter: `headlines/*.json`, `headlines/HEADLINE.txt` and `GENERAL.txt` (UTF-8: number, title
with `%C` as " / " and `%P` spelled out, scene), `headlines/lists.txt` (each level's list with
the titles).

## The level index (`levels/index.tsv`, `index.json`)

One row per level of the UDBs: index, name, title, kind, difficulties, track and its file count,
the LDB/OCB/SCB, object/description/house counts, the hazard UI database (`gLevelHazards`), the
prerequisite level (`gLevelPrerequisites`), the headline list's size and the OBB scripts its
objects use (description script or override). Then the 73 headline scenes (how many headlines
show each) and every other database with its loader. All 17 `TRACKS\` directories are used;
every level file and scene file exists; nothing in `LEVELS\` is unreferenced.

## Proposals (not made)

Code (atlas renames, all tentative):
- `LevelInfo` fields: `unk0` title, `unkC` track, `unk14` number, `unk18` unlockScore (and
  `func_800CDE24` → `getUnlockScore`), `unk20` startSubscribers (already has accessors),
  `unk24` kind, `unk30..unk38` grade thresholds, `unk40`/`unk3C` picks/pickCount, `unk44..unk50`
  bgColors.
- `ObjectRecord`: `unk9` id (and `func_800F1AC0` → `setId`), `unk4E` script (`func_800F1AA4` →
  `setScript`), `unk4C`/`unk4D` poseAnim/poseTime, `unk48`/`unk4A` useFlags/useSubscribers
  (`GameObject::unkCC/unkCE` likewise), `unk70[4]` masks of paths/spheres/blocks/values.
- `ObjectDesc`: `unk8` script, `unk10` soundBank, `unk64` class, `unk9E`/`unk94` spawn name/count,
  `unk9A` brightness, `unk84` passThrough; `func_800F49F4` → `setScript`.
- `LevelDb`: `unk4..unk14` sourceFile, levelName, description, date, textureFile (setters
  `func_800CAE0C..func_800CACDC`).
- `UI_LINK_BACK` (slot 2) is the screen entered on select (`handleAction` 0); the back link is
  slot 10. Proposed `UI_LINK_SELECT` = 2, `UI_LINK_BACK` = 10, and the other slots
  (4 up, 5 down, 6 left, 7 right, 8 list).
- `ObjectRecord_Props3` `unk54`/`unk58` rowSpacing/rowsShown; `Props4` `unk6C` level, `unk7C`
  (setStartPos) mapEye, `unk88` mapAngle + mapOffset, `unkA4` mapScreenEye; `Props6` `unk54`
  lineCount; `Props7` is the clear colour.
- `GroundType::unk0` id, `name2` effect.
- `DemoRecording::unk28/unk2C` level/seed, `DemoFrame::unkC` hold, `unk10` stick; `DemoEvent`
  `unk0/unk4` code/time.
- `gLevelHazards` is the per-level HUD database type (type 9 MBOX on the town levels, 4 FLAG on
  the obstacle courses, 8 on the stunt levels): `gLevelHudTypes`, `getHazard` → `getHudType`.
- The four unnamed UI command handlers: `func_800D97E4` (leaves the front end), `func_800D9770`
  (result 0x2F), `func_800D9870` (`GameSettings::unk1E`, beside `UiCmd_SetThrowAngle`),
  `func_800D966C` (`GameSubContext::unk5C8 = 1`).

Shared files:
- `tools/assets/files.py` FORMATS: HDB is read by `Headline_LoadLists` and HLB by
  `Headline_LoadPage` (the table now says "HeadlineDb (headline.hdb)" / "HeadlineDb lists").
- `docs/assets.md`: add the kinds `levels`, `gamedata`, `headlines`.

## Open questions

- The OCB `Kind` values (1..9) and `0x78` values: used by the track-object code (asm); not named.
- What reads `House::unk14` (the SCB vector), `LevelDb` 0x1C/0x28/0x34 (the LDB camera), the
  `GroundType` floats and the UDB's `unk1C`, `unk28`, `unk2C`.
- Link slot 9 (0x82): which element follows it.
