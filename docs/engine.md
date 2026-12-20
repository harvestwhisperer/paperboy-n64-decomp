# How the game works: a starting guide

For someone who wants to change the game or its code. It explains how the engine fits together,
what the asset files are, and how to make a first edit. Details live elsewhere: every format in
`resources.md`, every converter in `assets.md`, the ROM in `rom_layout.md`, the compiler in
`compiler.md`. Addresses and sizes are `us`.

Class and function names are mostly this project's, inferred from behaviour (status `tentative` in
`atlas/symbols.csv`). The names in scripts (`EV_Bump`, `VAR_SPEED`, `SHOOT`) are the game's own.

## The idea in one page

The engine is C++ with the marks of a PC engine: 8.3 file names with backslashes, little-endian
data compiled from text files, virtual classes throughout. `Gol*` classes are the portable base,
`N64*` the platform's versions of them, `Mus*` the audio on top of Software Creations' libmus.

Most of what happens in a level is data:

- **A level** (`.LDB`) places objects on **a track** (the ground model and its collision).
- **An object description** (`.OCB`) gives each object its model, its C++ class and its script.
- **A script** (`.OBB`) says how it behaves: states, and what to do when something happens.

The C++ supplies what the data names: object classes, motions (`MS_Driving`), script commands
(`SHOOT`), effects. So the place to make a change is usually:

| To change | Edit |
|---|---|
| time limits, level order, unlock scores, grades | `LEVELS/EASY.UDB`, `MEDIUM.UDB`, `HARD.UDB` |
| what stands where in a level | `LEVELS/<level>.LDB` |
| an object's model, class, mass, points | `LEVELS/<level>.OCB` |
| how an object behaves | `OBF/<script>.OBB` |
| how the bike handles | `OBF/SCPBOY.OBB` (variables), `LEVELS/GROUND.PGB` (grounds), then `src/seg2/driving_motion.cpp` |
| menus and the HUD | `UI/*.LDB`, then `src/seg2/ui_*.cpp`, `src/seg3/ui_*.cpp` |
| models, textures, animations | `TRACKOBJ/<letter>/`, `TRACKS/<track>/` |
| sounds and music | `AUDIO/` |
| something no data can say | `src/` |

## Your first edit

Set up the build as `README.md` says, until `make split VERSION=us && make VERSION=us` prints `OK`.
Then give AlphaVille 30 more seconds:

```
make assets                                  # convert the game's files into assets/extract/
$EDITOR assets/extract/levels/GAMEDATA/LEVELS/EASY.UDB.json     # AlphaVille: "timeLimit": 60 -> 90
python3 tools/assets/rebuild.py levels       # build the edited file back into assets/jam/
make VERSION=us                              # pack it into build/us/paperboy.us.z64
```

`make` ends with `MISMATCH ... diff 0x072CA4B-0x072CA4C (1 bytes)` and an error. That is expected:
the last step compares with the original ROM, and the ROM is already written. In the game the clock
now starts at 2:00 instead of 1:30 (on easy, each of the six subscribers adds 5 seconds).

**Your edits can be overwritten.** Nothing under `assets/` is in git, so keep copies:

- `make split` and `make all-versions` extract the original files over `assets/jam/`.
- `make assets` rewrites `assets/extract/` from `assets/jam/`: run `rebuild.py` first, or lose the edit.

### Which build to use

`master` is the matching build: it exists to reproduce the original ROM, so it only copes with edits
that keep every size. Larger changes need the shiftable build, on the branch `dev` (`docs/shiftable.md`
there): `make SHIFTABLE=1 VERSION=us`.

| Edit | Matching build (`master`) | Shiftable build (`dev`) |
|---|---|---|
| asset, same file size | works | works |
| asset, size changed | **stale checksum**: the archive's end is a number in the code | works |
| code, same size | **stale checksum** | works |
| code or data that grows | **broken, with no error**: segments have fixed addresses, so `main`'s `.bss` runs into `seg2` | works, within the RAM limit below |

The console checks the checksum of the first 1 MiB after the boot code (nearly all the code)
and refuses to start a ROM whose header does not agree; some emulators let it pass. Only the shiftable
build recomputes it.

When you work on the decompilation itself, the rule is the opposite: both versions must match after
every change. Read `CLAUDE.md` (the rules) and `atlas/README.md` (names) first.

## Memory and boot

The code is three segments. Only `main` is there at boot; it loads the others (`rom_layout.md`).

| Segment | Source | What | Loaded |
|---|---|---|---|
| `main` | `src/main/` | platform, files, rendering, audio, input, saves; the libraries | at boot |
| `seg2` | `src/seg2/` | the game: states, objects, scripts, player, camera, collision, UI | once, by `GameContext::mainLoop` |
| `seg3` | `src/seg3/` | cinemas, menu widgets, the round results | for every state but a level |

During a level, seg3's 123 KB become an extra heap (`gSeg3HeapId`) that holds scripted objects, the
player and object descriptions. **So code that runs in a level must not call seg3**, and a new game
state says which it wants with `usesSeg3` (`src/seg2/game_state.cpp`).

`mainproc` (`src/main/boot.cpp`) gives the rest of the 4 MiB, 2.7 MB, to `gHeapPool`, and
`Game_InitHeaps` (`src/main/game_main.cpp`) divides it. The Expansion Pak is not used.

| Heap | KB | For |
|---|---|---|
| game | 1,560 | everything else: models, textures, objects |
| frame buffers | 300 | two, 320×240, 16-bit |
| display lists | 242 | two |
| music | 224 | the libmus driver |
| files | 160 | streams and archive tables |
| z-buffer | 150 | |
| sound banks | 112 | emptied at every state change |
| songs | 34 | |

`new` takes memory from the heap on top of a stack (`Heap_PushId`, `Heap_PopId`; normally the game
heap) and **returns NULL when it is full**. Most callers do not check. RAM is the real limit on changes:
in tests on `dev` the code could grow by 36 KB, and at 48 KB the game stopped drawing after a level.

Asserts (`__assert`) and `Error_Halt` stop the CPU at a `break`, so a frozen game is often one of these. The
message goes to `sErrorText`, but most calls pass empty strings: the return address tells you more.

## States and the frame

`mainLoop` calls `Game_RunState` (`src/seg2/game_state_machine.cpp`) until the game ends. Each call runs one
state from start to finish:

| State | Class | What | Its UI database |
|---|---|---|---|
| 1 | `FrontEndState` | menus | `UI.LDB` |
| 3 | `PaperState` | the newspaper headline | `PAPER.LDB` |
| 4 | `PreGameState` | the neighbourhood map before a level | `PREGAME.LDB` |
| 5 | `LevelState` | a level | `MT.LDB` |
| 6 | `CinemaState` | a cinema | `CINEMA.LDB` |
| 7 | `MemCardState` | the Controller Pak check at boot | `MEMCARD.LDB` |

To change state, set `GameSubContext::setNextState(n)` and `stateDone = 1`.

Two objects do the work. `GameSubContext` (`gGameSubContext`, `include/types/game.h`) lives for the whole
game: level index, lives, health, progress, flags. `GameSession` (`gGameSession`) is **made and destroyed
with every state**: `GameSession::create` builds all the subsystems and loads the level, and `destroy`
frees them. Read `create` (`src/seg2/game_session.cpp`) to see what exists and in what order.

Nearly every subsystem is a singleton with a global pointer that its constructor sets: `gPlayer`,
`gGameObjectManager`, `gLevelTable`, `gRoundClock`, `gUiManager`... Outside a level some are NULL
(`gPlayer`).

One frame (`GameSession::runFrame` and `update`, `src/seg2/game_session_frame.cpp`):

1. `N64App::updateFrame` measures the time since the last frame and polls the controllers.
2. `InputRouter::processEvents` hands button events to the handlers: player, two cameras, menu.
3. The state's own `update`, then the result code of the UI (`UiManager::updateResult`): a large
   `switch` that starts levels, sets options and leaves menus.
4. Effects, UI, round clock.
5. `GameObjectManager::update`: every object's `advance`.
6. Camera, sound, collision housekeeping.
7. `TrackObjManager::drawWorld`: backdrop, track, objects, UI; then the buffers swap.

**Time is in milliseconds** and the step varies (at most 100 ms; a fixed 40 ms in demos). Scale motion by
it: `dt * 0.001f` is seconds. Parameters called `steps` or `frames` are usually this value too. Pausing
holds the round clock, and with it step 5 and the collision.

## Objects

### From a file to an object

```
LDB record ──► ObjectRecord ──► GameObjectManager::makeObject ──► GameObject (class from the OCB)
 (place, id)    + ObjectDesc                                        ├─ WorldObject ─► TrackObj: model, textures,
                  (from the OCB, by name)                           │                 skeleton, animations
                                                                    ├─ ObjectBehavior: the script (OBB)
                                                                    └─ OdbFile: animation states, child objects
```

`makeObject` (`src/seg2/game_object_manager.cpp`) is the function to read. It makes the class that
`ObjectDesc::objectClass` names, loads model, script and parts, makes the child objects, and adds the
result to the manager's list. Files are shared by name and counted: every `SADOG.GDB` is one model in memory.

### The classes

```
GolWorldEntity ─ MessageEntity ─ DispatchEntity ─ GameObject ─ ScriptedObject ─┬─ Player
                                                                              ├─ VehicleObject, CharacterObject, HouseObject,
                                                                              │  Newspaper, Collectable, CollideObject, ...
                                                                              ├─ CameraDriver ─ ChaseCamera, FreeCamera
                                                                              └─ UiElement ─ the menu widgets
```

- `GameObject`: position, flags (`GAMEOBJ_*`), collision link, effects, sounds, children. It is what
  the game moves; the model it shows is a `WorldObject`, a separate object.
- `ScriptedObject`: adds the script, its variables and timers, a motion and a target. Nearly everything
  in a level is one, the player, the cameras and the menu items included.

The class numbers are `OBJCLASS_*` in `include/ids/objects.h`.

`GameObjectManager::update` **wakes** objects near the camera (`EV_Active`) and puts the others to sleep
(`EV_NotActive`). A sleeping object does nothing at all. The flag `GAMEOBJ_ALWAYS_ACTIVE`
(OCB `AlwaysActive`) is for objects that must run anywhere.

### Scripts

A script is a state machine (`ScriptedObject`, `src/seg2/scripted_object.cpp`). A **behaviour state** pairs a
**motion** (how it moves) with an **animation**. **Triggers** say what to do on an event, for each state.
This is the traffic cone, shortened (`make assets` writes all 251 to `assets/extract/scripts/`):

```
Expressions
  E0:
    TARGET                    # whoever sent the event becomes the target
    VAWAY                     # face away from it
    B 1 (AS_HIT1)             # go to state B1
Groups
  G0: G 0, Name "papers", Class "GOpapr"
BehaviorStates
  B0 M0(MS_Stationary) AS_IDLE
  B1 M1(MS_Animation) AS_HIT1
  B2 M0(MS_Stationary) AS_BEENHIT1
TriggerScripts
  on EV_Bump from G0("papers"):    # hit by a newspaper
    B0:
      E 0
      DAMAGE
  on EV_AnimOver:                  # the hit animation ended
    B1:
      B 2 (AS_BEENHIT1)
```

- `handleEvent` takes the **first** trigger for the event whose group and region match, then runs the code
  of the current state. Put specific triggers (`from G0`) before general ones.
- After an `IF`, every command depends on it until `ENDIF`. Tests do not nest.
- Values written in the code are signed bytes: -128 to 127. Variables are ints, but C++ reads them through
  `getVar`, which cuts them to a signed byte as well.
- Common events: `EV_Created`, `EV_InitBehavior` (a state was entered), `EV_AnimOver`, `EV_Near`,
  `EV_EnterRegion`, `EV_Bump`/`EV_Hit`/`EV_Slam`/`EV_Smash` (collisions, by force), `EV_Timer0`..

Commands: the table in `resources.md`, "OBB"; the code is `ScriptedObject::interpret`. Text syntax: `assets.md`.

**Motions** are C++ (`MotionState` and its 20 subclasses, `src/seg2/*_motion.cpp`). `begin` runs when the state
is entered and `update(dt)` every frame. `rotating_motion.cpp` is the shortest to learn from,
`driving_motion.cpp` is the bike.

**Messages** (`DispatchMessage`: two objects and an event) carry events between objects: the collision code
and `SEND` send them, `onMessage` receives them and calls `handleEvent`.

### The player

`Player` is a `ScriptedObject` like the others, and its script is the largest (`SCPBOY.OBB`). Input goes
through both: `PlayerInput` maps a button to a method (`pressAccelerate`), which sets a held flag and
usually raises a script event (`EV_Stand`). The script may change state; `DrivingMotion` reads the held
flags and moves the bike. Special actions the script needs from C++ are `CUSTOM n` → `Player::custom`.

### Collision

- **Against the world**: `gWorldCollision` casts rays at the track's collision mesh (`COLLIDE.BVB`), which is
  separate from the model you see: change both. The hit gives a material, whose ground type (`GROUND.PGB`)
  gives grip and speed.
- **Between objects**: `CollisionGrid`, 32 bands of 64 units along y, each sorted by x. **An object that leaves
  y = -1024..1024 is removed from the world, and one so long that it spans three bands stops colliding
  with other objects.** Spheres are tested first, then boxes, then a box per bone when the object has a
  `.BBB`. `handleContact` picks the event from the speed against `BumpSpeed`/`SlamSpeed`.

The world is **z up**; an object faces along x at rest.

## Drawing

`N64RenderContext` (`gGameContextPtr->app->renderDevice`) turns draw calls into a display list for the F3DEX2
microcode. Each frame goes to the scheduler (`nnsched`) as one task, with at most two
in flight, so there are two display lists, switched by `frame`. Model matrices come from one ring of 640
that the two frames share.

- `drawModel(entity)` tests the view frustum, then `N64Model::buildDisplayList` walks the model's command list:
  load vertices, draw faces, change material, select bone.
- The track is drawn by `drawSortedModel`: its BSP tree (`.BDB`) lists which parts are visible from where.
- `emitMaterial` turns an `.MDB` material into blender, combiner and texture state.
- Objects more than 128 units in front of the camera are not drawn; they fade out from 124.

To draw something of your own in a level, start from an existing effect (`src/seg2/*_effect.cpp`) or from a
game object. Drawing must happen between `beginScene` and `endScene`, both in `drawWorld`.

## UI

Screens are `.LDB` files too: their objects are `UiElement`s, linked to each other by name (next, up, down,
left, right, select, back). `UiManager::showScreen("TOP")` shows a screen by its first element's name.
An element acts in two ways:

- a **command**: the file's command table ties an element's event to one of the 41 functions in
  `gUiCommandHandlers` (`src/seg2/ui_commands.cpp`);
- a **result code**: the action tables in `ui_manager.cpp` (`gFrontEndActions`...) tie an element to a
  number, which `GameSession::update` acts on.

## Sound

A sound takes several steps from a script to the speaker, and each is a file:

```
S_BUNDLE in a script ─► the object's .SRB ─► a named sound in GAME.SPB ─► an effect of a loaded set (.SMB, .BFX) ─► a sample (.PTR/.WBK)
```

A level loads three sets: "General" and the two that `gLevelSoundSetsA`/`B` name
(`src/main/sound_front_end.cpp`). **An effect of any other set is silent there**. Songs are `.BIN` files played
by `MusicPlayer::play(n, loop)`; the numbers are in `include/ids/songs.h`.

## Asset files

All data is one archive at the end of the ROM, `game.jam`, with 4,056 files under `GAMEDATA\`. The code opens
them by path: `GolStream` adds the current directory, which `gDirectoryStack->push("OBF")` and `pop` change.

27 of the 36 file types are **token files**: a text format (keywords, numbers, strings, braces) compiled to
bytes. Each has a reader that loops over keywords (`Ocb_Read`, `GolTextureSet::load`), so the reader is the best
documentation of a format. Readers check little: an unknown keyword usually stops the game at an assert, and a
value of the wrong type is read as garbage. The converters are strict, so let them find mistakes.

A model is a **set** of files with one name. The dog, `SAdog`:

| File | Holds |
|---|---|
| `TRACKOBJ/S/SADOG.GDB` | the mesh |
| `.SDB`, `.ADB` | skeleton, animations |
| `.ODB` | which animation is which state (`AS_IDLE`); child objects |
| `.MDB`, `.TDB`, `*.BMP` | materials, textures, images. The dog has none: its model names a material, and the game looks that name up in every set already loaded (and asserts when no set has it) |
| `.BBB`, `.BVB` | a box per bone, a collision mesh (few objects have them) |
| `OBF/SADOG.OBB` | the script |
| `AUDIO/*.SRB` | the sounds |

The second letter of an object's name is its kind: `A` animal, `C` person, `O` prop, `S` structure, `V` vehicle.

A level, AlphaVille (`STBASIC`):

| File | Holds |
|---|---|
| `LEVELS/EASY.UDB` (and `MEDIUM`, `HARD`) | its entry: title, track, time, kind, grades |
| `LEVELS/STBASIC.LDB` | 187 placed objects |
| `LEVELS/STBASIC.OCB` | the descriptions of those objects |
| `LEVELS/STBASIC.SCB` | the houses of the route: which mailbox and props belong to which |
| `TRACKS/STBASIC/` | the ground model, its BSP, collision mesh, map images |

Several levels can share a track (`STALIEN`, `SBALIEN`). `assets/extract/levels/overview/<level>.txt` sums up a level:
start there.

### Converting and rebuilding

`make assets` writes everything in editable forms; `rebuild.py` builds back what you changed.

| You want to edit | Kind | Form |
|---|---|---|
| levels, object descriptions, menus | `levels` | JSON |
| scripts | `scripts` | `.OBB.txt` |
| models, animations | `models` | `.glb` (Blender) or JSON |
| textures | `textures`, `materials` | PNG (same size and palette depth), JSON |
| collision | `volumes` | `.glb` or JSON |
| songs, samples | `songs`, `audio` | `.mid` or text, `.wav` |
| effects | `gamedata` | `MASTER.EDB.json` |
| any token file | `tokens` | a plain text dump |

Read the kind's section in `assets.md` before editing; each has limits. In the JSON files a record's
`order` lists the keywords that get written, so **a field you add must also be named in `order`**.

Things the converters cannot check:

- A new file needs a line in `config/jam/layout.tsv` (`file`, name, a block number nothing else uses).
- An image that several directories share is stored once. Edit every copy to change them all.
- A level's `.OCB` must describe every object its `.LDB` places. `ObjectDescDb::find` falls back to
  the last slot of its table, which is usually empty, so a missing one is a NULL pointer, not a message.

## Changing code

- **Find your way** by the class: `include/types/<class>.h` says what it is and
  what its fields mean, `src/*/<class>.cpp` has the code, and `research/decomp/<seg>_<file>.md` the notes from decompiling
  it. `tools/atlas/atlas.py show NAME` finds any symbol.
- **The compiler is from 1998** (gcc 2.8.1, C++ before the standard): no STL, exceptions or RTTI. Declare every
  function before calling it; the build refuses calls to undeclared ones.
- **Types.** `s32` is `long`. `SIZE_ASSERT` guards class layouts: in the matching build never change one; on
  `dev`, update the assert when you add a field.
- **Headers hold the types** (`include/types/`) and named constants (`include/ids/`). `include/ids/tokens/*.h` is
  generated from `tools/assets/keywords/*.tsv`.
- **Version differences** are `#if defined(VERSION_PAL)`.
- `game_bugs.md` lists bugs of the original that the code keeps.

Where to add things:

| New | Where |
|---|---|
| a script command | a case in `ScriptedObject::interpret`; its name in `gObbKeywords` and `tools/assets/keywords/OBB.tsv`; its argument count in `tools/assets/_obb.py` (`ARGS`). `STRAFE`, `REGION` and `ABORT` have names and numbers but no code |
| a motion | a `MotionState` subclass and a case in `MotionStateFactory::create`, with an `MS_*` keyword as above |
| an object class | a `ScriptedObject` subclass, a `make...` function and a case in `GameObjectManager::makeObject`, an `OBJCLASS_*` number and its keyword in `Ocb_Read` |
| an effect | a record in `MASTER.EDB`; a new type needs a case in `EffectMaster::create` |
| a menu command | a function in `gUiCommandHandlers` |

### Testing

Use any N64 emulator. On `dev`, `make boot-test` plays the first level in mupen64plus and compares
screenshots with the original's. Emulators forgive errors (alignment, checksums) that a console does not.

## A reading order

1. `src/seg2/game_state_machine.cpp`, `game_session.cpp`: what exists and when.
2. `src/seg2/game_session_frame.cpp`: the frame.
3. `src/seg2/game_object_manager.cpp`: how objects are made, updated and drawn.
4. `src/seg2/scripted_object.cpp`, next to a few `.OBB.txt` scripts.
5. `src/seg2/track_obj.cpp`, `track_obj_manager.cpp`: how files become models.
6. `src/main/n64_render_context.cpp`, `n64_model.cpp`: how models become pixels.
