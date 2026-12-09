# Scripts and cinema: OBB, CDB, CEB, WDB (assets pass 1, worker S)

Formats of the object behaviour scripts and the cinematics, from the code that reads them.
Converters: `tools/assets/scripts.py` (kind `scripts`, helper `_obb.py`) and
`tools/assets/cinema.py` (kind `cinema`, helper `_cinema.py`). Keyword tables:
`tools/assets/keywords/{OBB,CDB,CEB,WDB}.tsv`. All four are token files (`docs/resources.md`):
the tables below use the keyword names, `[n] { }` is `beginArray`.

## OBB: object behaviour scripts

**Loaded by** `Obb_Load(ObjectBehavior*, name)` (`src/seg2/obb_loader.cpp`), path
`<name>.OBB` under the `OBF` directory pushed on the directory stack:
- `GameObjectManager::getObb` (game_object_manager): one shared, reference-counted
  `ObjectBehavior` per name for the round's objects (`makeObject`), the name being the
  object record's script override (`ObjectRecord::unk4E`, from the level's OCB) or else the
  object description's (`ObjectDesc::unk8`);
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
| `Variables [n] {` | n × (`VAR_*` keyword, int) `}` | `ObjectBehavior` variable ids (`unk18` TokenList, `unk20` names) and initial values (`unk1C`). No section: VAR_ATTITUDE = 50, VAR_SUBSCRIBING = 0 |
| `Expressions [n] {` | n × script `}` | `scriptsB`: code run by `E n` |
| `TriggerScripts [n] {` | n × script `}` | `scriptsA`: message handlers |
| `Regions [n] {` | n × `{ Name "s" Radius f Position x y z Global\|Local }` `}` | `Region` spheres (`setAttached(0/1)`) |
| `Effects [n] {` | n × `{ Name "s" }` `}` | effect names (8 chars), marked used in `gEffectDatabase` (`MASTER.EDB`) |
| `Timers [n] {` | n × `{ EVENT EV_* Name "s" Time i LoopTime i LoopCount i }` `}` | `TimedEvent`: kind, time and period (× 0x21: 33 ms ticks), repeat. `Name` is not read: the switch skips it and its string |
| `Groups [n] {` | n × `{ G i Name "s" Class "s" IDs [n] i... }` `}` | `GroupDef`: `unk10` = G, the class name (objects of that description), ids |
| `Paths [n] {` | n × `{ Name "s" Global\|Local Fixed\|Spline\|Loose }` `}` | `Path::unk10` (Global = 1), `type` 1..3 |
| `MotionStates [n] {` | n × `MS_*` keyword `}` | the actions (`MotionStateFactory::create(kind)`) |
| `BehaviorStates [n] {` | n × `{ MotionState i AnimationState AS_* }` `}` | `BehaviorState`: action index, animation token |

0x2E, `MotionState` and `AnimationState` at the top level are skipped without a closing brace
(none occurs). Every section ends with `}` (`expectToken(6)` after the switch).

A **script** is `{ Length n items... }`; `Obb_CompileScript` reads tokens until it has written
`n` code bytes (`CompiledScript::allocCode(n)`):

| Token | Code bytes | Meaning |
|---|---|---|
| `EVENT EV_*` | none | `CompiledScript::unk0`: the message key the trigger handles |
| `G i` | none | `unk4`: the sender must be in group i (0xFF: any) |
| `R i` | none | `unk5`: the last region touched must be i (0xFF: any) |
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
`ReturnHomeMotion`, has no `MS_` name); 22 `EV_*`. Counts: 1,308 expressions, 1,990 triggers
(510 with a group filter, 17 with a region filter), 9,029 statements. 112 group classes.

**Converter** `scripts`: `scripts/<path>.OBB.txt`, one per file: each section as the game reads
it (V/T/G/P/R/F/M/B/E numbered), expressions and triggers disassembled with the game's names
(`IFN V4(VAR_SUBSCRIBING)`, `B 6 (AS_IDLE)`, `SEND G1("daddy") I0(EV_Send0)`), triggers per
state range. `scripts/index.json`: per file the sections as data, and cross-references
(events, classes, effects, motion and animation states, opcodes → files). Fails on: a token
the loader does not expect, a Length that is not the compiled size, trigger entries that do not
cover the states exactly, a statement that does not fit the argument table.

## CDB: movie sets

**Loaded by** `GolMovieSet::load` (src/seg3/movie_set.cpp) from `CinemaState::enter`
(src/seg2/cinema_state.cpp): directory `MOVIES\<cinema>`, `PBOY.CDB` or `PGRL.CDB` by the
player's sex (`GameSettings::unk18`), binary parser, extension `.cdb`. Files: 9 (`TITLES` has no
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

## WDB: world descriptions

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
slot}`, `Spin yaw pitch`, `Rotated` (flags 4), 0x42 (flags 2, unnamed: no reader of the flag
found). Camera fields: `AnimEntity target node` (the anim entity it follows), `Anim`,
`Position`, `LookAt x y z`, `Orientation` (up negated), `Near` (1), `Far` (100), `Fov` (65).
Billboard: `MaterialTable frameTable frame`, `Position`, `Axis`, `Material "s"`, `Width`,
`Height`, `Radius`, `Tracks maf track`. Used in the data: the name lists but bsp trees,
bounding volumes, mafs and material tables; `Entity`, `AnimEntity`, `Camera`, `Position`,
`Orientation`, `AnimModel`, `Skeleton`, `Model`, `Near`, `Far`, `Fov`.

## CEB: cinema scenes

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

## Converter `cinema`

`cinema/<path>.json` per CDB/CEB/WDB (what the reader keeps; a CDB's model and camera events
resolved to the world object and its files; `refs`: the archive path of every named file),
`cinema/GAMEDATA/MOVIES/<m>/<SET>.timeline.txt` (per movie: events by start frame and time,
world objects and files, the effects each start/stop triggers, with their sound bank and
effect number), `cinema/index.json` (per cinema directory: sets, scenes, worlds, missing and
unreferenced files). Every name resolves: nothing is missing. Unreferenced in `MOVIES/`
(besides BMPs, which the TDB/IDB files name): each sound bank's `.MBK` and `.SBK` (12 files).
Fails on: a keyword the reader would reject (parseError) or ignore, a sound element without a
bank, an effect whose element does not exist, a world/camera/model name that does not resolve.

## Proposals

Code (src/include/atlas; not made):
- `ObjectBehavior` (include/types/object_behavior.h): `unk8` → `behaviors`, `count8` →
  `behaviorCount`, `unk14`/`count14` → `regions`/`regionCount`, `unk10` → `paths`, `unkC` →
  `groups`, `unk18` → `varIds` (TokenList), `unk1C` → `varValues`, `unk20` → `varNames`
  (`const char**`), `unk28` → `timers`, `unk2C` → `motionStates`, `unk50`/`unk54` →
  `effectCount`/`effectNames`.
- `CompiledScript` (include/types/compiled_script.h): `unk0` → `event`, `unk4` → `group`,
  `unk5` → `region`.
- `Path::unk10` → `global` (Global = 1, Local = 0); `GroupDef::unk10` → `index` (the group's `G`).
- `ScriptedObject::unk10C` → `variantRegion`, `unk10D` → `pathIndex` (set by the `R`/`P` opcodes).
- `OdbFile` (odb_reader): section 0x2C's table (`unk8`) holds `AS_*` tokens per animation
  (`ACBOSS.ODB`: AS_IDLE, AS_SHOOT, ... match its OBB's states); `enterBehavior` looks the
  state's token up in it. Worker G's ODB.tsv can take the names from OBB.tsv's `AS` context.
- `World_Object::flags` 2 (token 0x42): its reader (`GolModelEntity::func_8002491C`/`2C`) has
  no caller: unnamed.
- `interpret`: `readArg` returns an uninitialised value for a tag it does not know; the `EVENT`
  opcode would hit it (no data uses it).
- The `gObbKeywords` entry `AS_EXPLODE` (0x45) duplicates `AS_ENTER`: a slip in the game's table.

Shared files:
- `docs/resources.md`: the sections above can replace "Per-format notes" for OBB/CDB/CEB/WDB;
  the keyword table paragraph should say that OBB's contexts are `` (file), VAR, op, AS, MS, EV.
- `docs/assets.md`: add the kinds `scripts` (251 files + index.json) and `cinema` (34 files,
  9 timelines, index.json).
- `tools/assets/files.py` (if it labels formats/readers): OBB → `Obb_Load`; CDB →
  `GolMovieSet::load`; CEB → `CinemaScene::load`; WDB → `World::load`.

## Open questions
- Who loads `EMITTER.WDB`'s world for anything (it is empty in all five cinemas)?
- The `.SBK`/`.MBK` beside each cinema's sound bank: read by the audio code under another name?
  (worker A).
- `ELSEIF` is an "or" in the interpreter; no file uses it, so the data cannot tell what the
  authors meant by it.
- The interpreter is a NON_MATCHING draft: the argument table fits all 9,029 statements, which
  supports it, but its cases should be rechecked when it matches.
