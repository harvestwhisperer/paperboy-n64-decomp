# TU review, batch 3 (main 462D0–4ECE0, seg2 881A0–9C470)

38 coarse TUs reviewed; every one got at least a look at its asm. Cuts proposed: 9 proven, 2 likely.
Addresses are us vram unless marked "rom".

## Patterns used as evidence

- **Short class-body methods sit at the end of an object.** Runs of tiny methods (0x8–0x30
  getters and setters, often identical to code in many other TUs) come after the object's other
  code. Some of them are called only by the object's first functions: level_table (`setStartSubscribers__9LevelInfol` is
  called only by the first function `load__10LevelTablePCc`), track_obj (`setBounded__8TrackObjP16GolBoundedEntity`..`setTextures__8TrackObjP13N64TextureSet` are
  called only by `load__8TrackObjP10ObjectDesclll`), and sound_front_end (`reset__11MusicPlayer`..`__11MusicPlayer` are called by
  `start__13SoundFrontEnd` and `shutdown__13SoundFrontEnd`). So a run like this closes an object and never opens one, and
  it ties the object's start to its end.
- **A singleton's Destroy/Get pair ends its object.** Many objects end with
  `Destroy(this, flag)` (clears or deletes through a private `.data` pointer, then `__builtin_delete`)
  and a 2–6-instruction getter or setter on the same pointer: sound_front_end (`gMusicPlayer`),
  sfx_set_table (`gSfxSetTable`), sfx_player (`gSfxPlayer`), sfx_registry (`gSfxRegistry`), session_runner
  (`gSessionRunner`), directory_stack (`gDirectoryStack`), message_dispatcher (`gMessageDispatcher`), object_name_table (both halves), world_level_db
  (left half, `gWorldLevelDb`) and camera_rig (`gCameraRig`).
- **Chunk-file loaders live one per object.** These functions use the gol_bin_parser/tu_43DD0 chunk reader
  and the gol_file_parser value reader (`readInt__13GolFileParser`, `expectToken__13GolFileParserl`, `_._13GolFileParser`).
  headline_lists, headline_page, spb_reader, edb_reader, ocb_reader and udb_reader are pad-delimited TUs that each hold
  exactly one such loader, and odb_reader holds one loader plus a 0x8 trailer. That backs the cuts in
  the three two-loader TUs (smb_reader, bbb_reader, pgb_scb_reader).
- **Each game-state class lives in its own object** (seg2 885D0 family: Init with `*.LDB`/`*.LDF`
  strings, Update, 0x8/0x1C virtuals, a dtor and a ctor that reference an 8-slot vtable). See pregame_state
  and front_end_state. This backs the cinema_state cut.

---

## main

### src/main/save_file_system
Purpose: two small classes. Class A has vtable `_vt.14SaveFileSystem`, a ctor `__14SaveFileSystem` that zeroes the
status (+0) and the flag (+4), four type-id virtuals that return 6, and a run of status
setters/getters on +0/+4 (`clearFlag__14SaveFileSystem`..`reset__14SaveFileSystem`). It is the base of pak_file_system's pak
manager. Class B has vtable `_vt.12SaveGameFile`: a ROM stream with a heap buffer (`openOnPak__12SaveGameFileP13PakFileSystemPCclll` open,
`close__12SaveGameFile` close, dtor `_._12SaveGameFile` → `_._7RomFile`), derived from rom_file's stream base.
- **Cut before `close__12SaveGameFile`, proven.** Verdict `open+` (`_vt.14SaveFileSystem` left, `_vt.12SaveGameFile` right, in
  order). Classes: each vtable holds only its own side. The setter run that ends A works on A's layout
  (status +0, flag +4, vtable +8), while B keeps its vtable at +0x28. No calls cross. Different
  hierarchies: A is the base of pak_file_system's pak manager, B derives from the ROM stream.
- Rejected `getFreeBlocks__14SaveFileSystemPl` and `_._14SaveFileSystem` (`open`): both inside vtable `_vt.14SaveFileSystem`.
  Rejected `getState__14SaveFileSystem` and `setMode19__14SaveFileSystem` (`open+`): inside A's trailing setter run.

### src/main/gol_string_table
Purpose: a file-opening class (vtable `_vt.14GolStringTable`; `load__14GolStringTablePCc` builds a stream through
`__7RomFile`/`_._7RomFile`) and its stream subclass (vtable `D_800049F0`, dtor `func_80045F18` at
the end).
- Rejected `setHeapId__14GolStringTablel` (`open`): `findIndirect__14GolStringTablePPUs` on the right is the only caller of
  `find__14GolStringTablePUs` on the left. `gGolStringTableHeapId` is shared by `load__14GolStringTablePCc`, `init__14GolStringTable` and
  `setHeapId__14GolStringTablel`. One object.

### src/main/gol_file_parser
Purpose: the typed value reader. `readFloat__13GolFileParser`, `readInt__13GolFileParser` and `expectToken__13GolFileParserl` read
fixed-point values (scales 1/4096, 1/32, 1/127) through jump tables. Fan-in is very wide. It has
vtable `_vt.13GolFileParser`, whose dtor `close__13GolFileParser` sits in about 20 derived vtables, plus ".txt" and
sprintf file-name helpers.
- Rejected `getFloat__13GolFileParser`, `getPath__13GolFileParser` and `expectOpenBracket__13GolFileParser` (`open`): all inside the trailing
  class-body run (`getInt__13GolFileParser`..`readToken__13GolFileParserl`). `expectCloseBrace__13GolFileParser`..`readToken__13GolFileParserl` are called only
  by `expectToken__13GolFileParserl`. One object.

### src/main/n64_controller_system
Purpose: the controller / Controller Pak / rumble service thread (osContQuery, osPfs*, osMotor*,
message-queue request wrappers), with vtables `_vt.19N64ControllerSystem` and `_vt.16ControllerDevice`.
- Rejected `func_800489D0` and `func_80048A00` (`open`): both are slots of vtable `_vt.16ControllerDevice`, in
  the trailing virtual run. One object.

### src/main/rom_file
Purpose: three stream classes.
- A, `haltReads__7RomFile`..`__7RomFile`: the ROM stream base, read by PI DMA (osPiStartDma,
  osInvalDCache, a message queue). Vtable `_vt.7RomFile`; its methods sit in about 30 derived vtables.
  Ctor `__7RomFile` and dtor `_._7RomFile` are called from many TUs. Private `.data` is
  `gRomFileHalted`..`gRomFileDmaMQ`.
- B, `openPakFile__11PakSaveFileP13PakFileSystemPCcl`..`_._11PakSaveFile`: a Controller Pak file stream. Vtable `_vt.11PakSaveFile`, ctor
  `__11PakSaveFile`. It calls n64_controller_system's pak requests and derives from save_file_system's class B.
- C, `getPak__10PakManagerl`..`_._7PakSlot`: a multiple-inheritance class. Vtable `_vt.10PakManager` plus
  `_vt.7PakSlot`, which overrides pak_file_system's pak-manager vtable. Ctor `__10PakManager`, dtor
  `_._10PakManager`.

Cuts:
- **Cut before `openPakFile__11PakSaveFileP13PakFileSystemPCcl`, proven.** Verdict `open+` (`_vt.7RomFile` left, `_vt.11PakSaveFile` right).
  Each vtable holds only its own side's functions; inherited slots don't count. All `.data` belongs
  to A. Backends differ: A uses PI DMA, B uses Controller Pak requests. Derived stream classes live
  in their own objects elsewhere (save_file_system's class B, gol_string_table).
- **Cut before `getPak__10PakManagerl`, likely.** Verdict `open+` (`_vt.11PakSaveFile` left,
  `_vt.10PakManager`/`_vt.7PakSlot` right). The classes and vtables are separate and no calls cross. But both
  sides lean on n64_controller_system/tu_4A000 pak code, so the semantic evidence is only a change of class.
- Rejected `_._7RomFile` (`open`): it splits A's ctor/dtor from A's vtable methods.
  Rejected `sync__11PakSaveFile` and `rawClose__11PakSaveFile` (`open+`): inside B.
  Rejected `detachAll__10PakManager` and `isPlugged__10PakManagerl` (`open+`): inside C.
  Rejected `getGameCode__10PakManager` and `_._7PakSlot` (`open`): C's trailing run and its own vtable slot.

### src/main/pak_file_system
Purpose: left, `deleteFile__13PakFileSystemPCc`..`__13PakFileSystem`, is the Controller Pak manager (vtable
`_vt.13PakFileSystem`, switch tables on pak status, n64_controller_system requests). Its ctor/dtor
`__13PakFileSystem`/`_._13PakFileSystem` call save_file_system's class A. Right, `prepare__16GolKeywordParser`..`_._16GolKeywordParser`, is
a sorted name table (qsort, toupper, strnicmp) derived from the gol_file_parser reader (vtable `_vt.16GolKeywordParser`,
ctor `__16GolKeywordParser` → `__13GolFileParser`), used by obb_loader.
- **Cut before `prepare__16GolKeywordParser`, proven.** Verdict `open+` (jump tables and `_vt.13PakFileSystem` left,
  `_vt.16GolKeywordParser` right, in order). The vtables are disjoint. The trailing run
  `getManager`..`hasManager` ends the left object. No calls cross. Callers differ (rom_file
  vs obb_loader), and so do the bases (save_file_system's A vs the gol_file_parser reader).
- Rejected `getManager` (`open+`): it would open the right object with a class-body run.
  Rejected `isReady__16GolKeywordParser` and `_._16GolKeywordParser` (`open`): the right object's trailing run and virtual.

### src/main/level_slot_flags
Purpose: helpers for a 32-entry flag array (count bit31/bit30 flags, clear). All four are used by
level_record.
- Rejected `countUsed__14LevelSlotFlags` (`open`): same struct and same single client. One object.

### src/main/heap
Purpose: the heap allocator. Free-list blocks have packed headers: 25-bit size, flag bits, and a
6-bit heap id at bit 26. The callers are in heap_pool.
- Rejected `func_8004A770` (`open`): it is not a function start (see Outside scope).
  Rejected `init__4Heap` (`open`): same heap struct (+0..+0x14) as the rest, and called by
  `bind__4HeapPUcUlUlUl`. One object.

### src/main/heap_pool_global
Purpose: the global heap instance (static ctor `_GLOBAL_.I.gHeapPool` initialises `gHeapPool`), the
heap stack (`gHeapIdStack`/`gHeapIdStackTop`) and operator new/delete (`__builtin_new`/`__builtin_delete`).
- Rejected `Heap_PopId` (`open`): the ctor-list function and new/delete share `gHeapPool`
  (evidence kind d). One object.

### src/main/sound_front_end
Purpose: the sound-system front end. Categories "General", "ui" and "game"; bank data under
"GAMEDATA". It drives sfx_player and sfx_voice. Its singleton is `gMusicPlayer`
(`_._11MusicPlayer`/`__11MusicPlayer`).
- Rejected `resume__13SoundFrontEnd`, `attachListener__13SoundFrontEnd`, `_._13SoundFrontEnd` and `applyTempo__11MusicPlayer` (`open+`) and
  `__11MusicPlayer` (`open`). The trailing helpers `reset__11MusicPlayer`..`__11MusicPlayer` are called only by
  `start__13SoundFrontEnd` and `shutdown__13SoundFrontEnd` at the start (evidence kind b), so start and end are one object.

### src/main/sfx_set
Purpose: an audio bank-file object. It loads `GAMEDATA\AUDIO\AUDION64` files through game_component, and
its methods are called only by sfx_set_table's wrappers, one caller each.
- Rejected `allocateNames__6SfxSetUl`, `unload__6SfxSet`, `load__6SfxSetPCcUc` and `__6SfxSet` (`open`). One class,
  no sections. The sfx_set_table wrappers pair methods across every candidate (`loadSet__11SfxSetTablePCc` →
  `load__6SfxSetPCcUc` + `__6SfxSet`; `unloadAll__11SfxSetTable` → `unload__6SfxSet` + `_._6SfxSet`).

### src/main/sfx_set_table
Purpose: a singleton wrapper (`gSfxSetTable`) over sfx_set's bank object.
- Rejected `freeAllNames__11SfxSetTable`, `findEffect__11SfxSetTablePCc` and `_._11SfxSetTable` (`open`): every function forwards to
  sfx_set, and `_._11SfxSetTable`/`__11SfxSetTable` are the trailing singleton pair. One object.

### src/main/sfx_player
Purpose: the sound player/channel manager singleton (`gSfxPlayer`) over sfx_voice's voices.
`shutdown__9SfxPlayer` destroys and `startup__9SfxPlayer` creates the same sub-objects.
- Rejected `pauseAll__9SfxPlayer`, `isSoundPlaying__9SfxPlayerP10GameObjectP5Vec3flP8SfxSound` and `stopAll__9SfxPlayer` (`open`): `update__9SfxPlayerl` on the right
  is the only caller of `updateListener__9SfxPlayer` on the left.
  Rejected `attachListener__9SfxPlayer` (`open`): the destroy (left) and create (right) functions mirror each other
  on one class.
  Rejected `__9SfxPlayer` (`open`): the trailing singleton pair. One object.

### src/main/sfx_handle
Purpose: a sound-effect id table. It maps an id to an entry (`setEntry__7SfxBanklUsP8SfxSound` sets, `find__7SfxBankUs`
looks up) with round-robin counter `gSfxVariantCounter`; front ends are called from seg3 game_object. There is
also a small bank-entry class at the end (`allocate__7SfxBankl` ctor, `release__7SfxBank` dtor).
- Rejected `open__9SfxHandlePCcP5Vec3f` and `setEntry__7SfxBanklUsP8SfxSound` (`open`): `find__7SfxBankUs` (right) is called only by
  `setVolume__9SfxHandleP10GameObjectlf`..`play__9SfxHandleP10GameObjectl` (left) and uses the struct that `__9SfxHandle`/`setEntry__7SfxBanklUsP8SfxSound`
  build.
  Rejected `func_8004D6B0` (`open`): it is not a function start (see Outside scope).
  Rejected `__7SfxBank` (`open`): a 0x1C tail. A boundary before `allocate__7SfxBankl` would be
  plausible, but that start is misaligned (`no`). One object.

### src/main/sfx_registry
Purpose: a named sound-bank list singleton (`gSfxRegistry`) with linked-list lookup by name.
- Rejected `find__11SfxRegistryPCc` (`open`): it is a twin of `findInSet__11SfxRegistryPCcT1` (same list walk, argument in
  `$a1` instead of `$a2`).
  Rejected `__11SfxRegistry` (`open`): the trailing singleton pair. One object.

### src/main/smb_reader
Purpose: two audio chunk-file loaders. `SfxSet_ReadSmb` loads "SMB" into sfx_set_table's singleton
`gSfxSetTable`; it is called from sfx_set. `SfxBank_ReadSrb` loads "SRB" plus `GAMEDATA\AUDIO`,
"SCREAM" and "METALBIG" into sfx_registry's singleton `gSfxRegistry` and sfx_handle; it is called from
sfx_bank_list.
- **Cut before `SfxBank_ReadSrb`, proven.** Verdict `open+` ("SMB" left, "SRB".. right). The two sides
  feed different consumers and are reached from different callers. One loader per object is the norm
  (see Patterns; spb_reader next door holds a single loader). The functions are not copies of each other.

## seg2

### src/seg2/session_runner
Purpose: the user database. `begin__13SessionRunnerP14GameSubContext` loads "GameData\paperboy.udb"; the singleton is
`gSessionRunner`. All five functions are called from game_state_machine.
- Rejected `run__13SessionRunner` (`open`): same class, same caller.
  Rejected `_._13SessionRunner` (`open`): the trailing singleton pair. One object.

### src/seg2/cinema_state
Purpose: two game-state classes. The cinema/movie state has vtable `_vt.11CinemaState` ("MOVIES",
`PBOY.CDB`, `CINEMA.LDB`, the "FTONE".."GAMEEND" sequence) and private `.data`
`gCinemaMovieIndex`/`gCinemaSkip`. The main-level state has vtable `_vt.10LevelState` (`MT.LDB`, "LV1", "BG"); pal
adds a virtual, `func_pal_800C1794`, at its end.
- **Cut before `enter__10LevelState`, proven.** Verdict `open+` (strings, then `_vt.11CinemaState` left;
  `D_800B1C90` and `_vt.10LevelState` right). Each vtable holds only its own side. The left's private
  `.data` is used only on the left (`CinemaState_GetMovieIndex` is the last user). No calls cross. Each state
  class is its own object in pregame_state and front_end_state.
- Rejected `update__10LevelStatel` (`open+`): inside the `_vt.10LevelState` class.

### src/seg2/pregame_state
Purpose: the pregame state ("UI", `PREGAME.LDB`, "NEIG"), vtable `_vt.12PreGameState`.
- Rejected `draw__12PreGameState` and `_._12PreGameState` (`open+`): both are slots of `_vt.12PreGameState`. One object.

### src/seg2/front_end_state
Purpose: the front-end UI state (`UI.LDB`, "LIC0", "TOP", "GMWM", "CRED"), vtable `_vt.13FrontEndState`.
- Rejected `update__13FrontEndStatel` (`open+`): a slot of `_vt.13FrontEndState`. One object.

### src/seg2/bbb_reader
Purpose: two chunk-file loaders. `Bbb_Read` loads "BBB" and is called from track_obj_manager.
`Dmb_Read` loads ".DMB" into demo_recording's container (`gDemoRecording`) and is called from game_session.
- **Cut before `Dmb_Read`, proven.** Verdict `open+` ("BBB" left, ".DMB" right). Consumers and
  callers differ, and loaders are one per object (see Patterns).

### src/seg2/ldb_reader
Purpose: a chunk-data parser on the gol_file_parser reader (large switch tables). The entry point is
`Ldb_Read`, called from level_table, world_level_db and ui_level_db; `Ldb_ReadObject` dispatches to the
section parsers.
- Rejected `Ldb_ReadPropsColor` and `Ldb_ReadObject` (`open+`): `Ldb_ReadProps`..`Ldb_ReadDataBlocks` are called
  only by `Ldb_ReadObject` (evidence kind b).
  Rejected `Ldb_ReadColors` (`open`): it shares `gUiCommandRegistry` with `Ldb_ReadCommand`/`Ldb_Read` and
  uses the same reader calls. One object.

### src/seg2/odb_reader
Purpose: the "ODB" chunk loader.
- Rejected `func_800C6F70` (`open`): a 0x8 trailer. One object.

### src/seg2/pgb_scb_reader
Purpose: two chunk loaders. `Pgb_Read` is called from, and fills, seg3 ground_table.
`Scb_Read` is called from, and fills, seg3 house_events.
- **Cut before `Scb_Read`, likely.** Verdict `open`: only the left function has `.rodata` (a jump
  table), so sections say nothing. The two loaders serve different consumers, and this TU sits between
  the single-loader objects odb_reader and udb_reader.

### src/seg2/track_obj
Purpose: track-object construction. `load__8TrackObjP10ObjectDesclll`/`unload__8TrackObjP10ObjectDescll` dispatch to track_obj_manager's creators.
There are also vector/sqrt helpers used by seg3 objects.
- Rejected `unload__8TrackObjP10ObjectDescll`, `update__8TrackObjl`, `getExtents__8TrackObjP5Vec3f`, `getPos__8TrackObjP5Vec3f`, `getSkeletonPos__8TrackObjP5Vec3f`,
  `setTrail__8TrackObjP5Trail`, `setBillboard__8TrackObjP12GolBillboard` and `setBspEntity__8TrackObjP17GolBspModelEntity` (`open`). `load__8TrackObjP10ObjectDesclll` (first) is the only
  caller of the trailing helpers `setBounded__8TrackObjP16GolBoundedEntity`..`setTextures__8TrackObjP13N64TextureSet`, so the whole span is one object.

### src/seg2/track_obj_manager
Purpose: the track loader ("TrackObj", `GAMEDATA\TRACKS\*.WDF`) and the per-type track-object
creators.
- Rejected `getHouseTable__15TrackObjManagerl` and `func_800CAB70` (`open`): the trailing class-body run. One object.

### src/seg2/dispatch_entity
Purpose: left, `_._14DispatchEntity`/`__14DispatchEntity`, is the dtor/ctor of a class with vtable `_vt.14DispatchEntity`.
Its virtuals are in seg3 gol_world_entity and its callers in game_object. Right,
`clearStrings__7LevelDb`..`__7LevelDb`, is a six-string record class (vtable `D_800B47B0` at +0x44; six
string setters, a free function, dtor `_._7LevelDb`, ctor `__7LevelDb`), used by ldb_reader,
level_table, world_level_db and ui_level_db.
- **Cut before `clearStrings__7LevelDb`, proven.** Verdict `open+` (`_vt.14DispatchEntity` left, `D_800B47B0` right).
  The classes and vtables are separate (each ctor/dtor stores only its own). No calls cross, and the
  caller sets are disjoint (seg3 vs seg2).
- Rejected `func_800CAC90` and `setLevelName__7LevelDbPCc` (`open+`): inside the string record class.
  `clearStrings__7LevelDb`, `_._7LevelDb` and `__7LevelDb` share one caller set.

### src/seg2/level_record
Purpose: a settings/map object. It has a flag set at +0xB8 (level_slot_flags helpers) and five "NONE" name
slots ("Map: On"). Ctor is `__11LevelRecord`, then come the bit set/test accessors.
- Rejected `__11LevelRecord` (`open`): it builds the +0xB8 flag set that `countSubscribers__11LevelRecord`..`countUsed__11LevelRecord`
  read.
  Rejected `setFlag__8FlagMaskll` and `testFlag__8FlagMaskl` (`open`): the trailing class-body accessors. One object.

### src/seg2/demo_recording
Purpose: the DMB scene-data container (singleton `gDemoRecording`), filled by bbb_reader's ".DMB" loader.
- Rejected `recordFrame__13DemoRecording`, `isFinished__13DemoRecording` and `rewind__13DemoRecording` (`open`): `freeEvents__13DemoRecordingP9DemoEventl` and
  `allocEvents__13DemoRecordingl` are called from both sides (`release__13DemoRecording` and `addEvent__13DemoRecordingll` on the left;
  `addEvent__9DemoFramell` and `release__9DemoFrame` on the right).
  Rejected `func_800CB360` and `func_800CB690` (`open`): not function starts (see Outside scope).
  Rejected `release__9DemoFrame` (`open`): it calls `freeEvents__13DemoRecordingP9DemoEventl`.
  Rejected `__9DemoFrame` (`open`): the trailing run. One object.

### src/seg2/directory_stack
Purpose: GameData path/string helpers (base path `gGolStreamCurrentDir`) and singleton `gDirectoryStack`.
- Rejected `__14DirectoryStack` (`open`): the trailing singleton pair. One object.

### src/seg2/message_dispatcher
Purpose: an event/handler registry singleton (`gMessageDispatcher`). It has two arrays of 12-byte linked
nodes (+4, +0xC). `send__17MessageDispatcherG15DispatchMessagel` dispatches through them and `release__17MessageDispatcher` frees them.
- Rejected `subscribeSlot__17MessageDispatcherP14DispatchEntityll` and `allocate__17MessageDispatcherll` (`open`). They use the same struct as
  `send__17MessageDispatcherG15DispatchMessagel`/`subscribeType__17MessageDispatcherP14DispatchEntityll`/`release__17MessageDispatcher`. `gMessageDispatcherNextSlot` (used by `registerObject__17MessageDispatcherP14DispatchEntityl`) and
  `gMessageDispatcher` (the tail pair) share one 0x10 `.data` block, so they are one object.

### src/seg2/object_name_table
Purpose: left, `add__15ObjectNameTablePCcP10GameObject`..`__15ObjectNameTable`, is a string class (vec_new, memcpy) plus a
string-table singleton (`gObjectNameTable`/`gObjectNameTableAlt`, 200 entries; `find__15ObjectNameTablePCc` is used everywhere).
Right, `indexOf__6IdListl`..`__6IdList`, is another singleton (`gIdList`) holding a 3-slot array at
+0x3C.
- **Cut before `indexOf__6IdListl`, proven.** Verdict `open+` (`D_800B47F0` and the
  `gObjectNameTable` `.data` block left, the `gIdList` block right). Private `.data` is disjoint, and
  `gIdList` starts a new 0x10 block although `gObjectNameTableAlt` needs only 4 bytes. Each side ends in its
  own singleton pair (`_._15ObjectNameTable`/`__15ObjectNameTable` and `_._6IdList`/`__6IdList`). No calls
  cross.
- Rejected `findByHash__15ObjectNameTablel` (`open`): it calls `findPairByHash__15ObjectNameTablel`, a left-only helper also called by
  `find__15ObjectNameTablePCc`.
  Rejected `grow__15ObjectNameTable` and `_._15ObjectNameTable` (`open`): inside the string class and its table; no
  positive evidence.
  Rejected `_._6IdList` (`open+`): it would split the right singleton's dtor/ctor from its methods.

### src/seg2/level_table
Purpose: the level loader (`levels\`, `*.LDB`/`*.LDF`) and level state. It holds seg2's only
static-ctor entry, `LevelTable_InitFarClips`.
- Rejected `addStuntScore__10LevelTablel`, `func_800CDC60`, `getDeliveryScore__10LevelTable`, `func_800CDD10`, `getScore__10LevelTable`,
  `pickRandomEntry__9LevelInfo`, `setStartSubscribers__9LevelInfol`, `setTitle__9LevelInfoPCc` and `__9LevelInfo` (`open`). All are in the
  trailing run, whose members `setStartSubscribers__9LevelInfol`, `getUnlockScore__9LevelInfo`, `_._9LevelInfo` and `__9LevelInfo`
  are called only from `load__10LevelTablePCc`, `isLevelOpen__10LevelTableUc`, `unload__10LevelTable` and `addLevel__10LevelTable`. One
  object.

### src/seg2/long_name_table
Purpose: a named-object registry (": Duplicate name encountered") and the base class with vtable
`_vt.13LongNameTable` (`clear__13LongNameTable`/`init__13LongNameTableUl` sit in five derived vtables).
- Rejected `hash__13LongNameTablePCc` (`open`): an unreferenced tail. One object.

### src/seg2/world_level_db
Purpose: left, `createObject__12WorldLevelDbP12ObjectRecordl`..`getInstance__12WorldLevelDb`, is a subclass of dispatch_entity's string record (vtable
`_vt.12WorldLevelDb`; `_._12WorldLevelDb`/`__12WorldLevelDb` wrap `_._7LevelDb`/`__7LevelDb`) with singleton
`gWorldLevelDb`, used by paper_state. Right, `reset__10RoundClock`..`__10TimedEvent`, is level runtime: an
osGetTime timer, and object passes over level_table's level data `gLevelTable`.
- **Cut before `reset__10RoundClock`, proven.** Verdict `open+` (`_vt.12WorldLevelDb` and the `gWorldLevelDb` `.data`
  block left; `D_800B4980`.. and `gRoundClock`.. right). Private `.data` is disjoint. The left ends
  with its singleton getter `getInstance__12WorldLevelDb`. The right's helpers (`freeEvent__10RoundClockP10TimedEvent`,
  `onRoundEnd__10RoundClock`..`endSlowTime__10RoundClock`) are called only from the right. No calls cross.
- Rejected `getInstance__12WorldLevelDb` (`open+`): it is the left singleton's getter on `gWorldLevelDb`.

### src/seg2/camera_driver
Purpose: the game-object base class. Its 78-slot vtable `_vt.12CameraDriver` (mostly trivial default
virtuals) is inherited by chase_camera and free_camera. Ctor/dtor are `__12CameraDriver`/`_._12CameraDriver`.
There are also cos/sin orientation helpers.
- Rejected `getFarPoint__12CameraDriverP5Vec3f` (`open+`): sections agree with a cut, but the semantics are silent.
  `followTarget__12CameraDriverl` and `setViewAngle__12CameraDriverf` are both used by chase_camera, next to the base vtable. Weak
  alternative only.
  Rejected `yawMinusOff__12CameraDriver` (`open+`) and `getCamera__12CameraDriver` (`open`): inside the trailing default-virtual
  run. One object.

### src/seg2/chase_camera
Purpose: a large derived game-object class (vtable `_vt.11ChaseCamera`) with update and physics
(`updateView__11ChaseCameral` is 0xC18 bytes; sqrtf, cosf).
- Rejected `getZoomPreset__11ChaseCamera` (`open`): inside the trailing class-body run. One object.

### src/seg2/camera_rig
Purpose: a sin-driven update (`setup__9CameraRig`, 14 float constants) and a singleton (`gCameraRig`)
wrapping camera_driver base methods. Both are called from game_session.
- Rejected `project__9CameraRigP5Vec3fT1` and `setDriver__9CameraRiglP12CameraDriver` (`open`): same callers on both sides, no section
  evidence. One object.

---

## cuts
```
src/main/save_file_system	close__12SaveGameFile	proven	open+; vtable _vt.14SaveFileSystem class (status setters run ends it) vs ROM-stream subclass _vt.12SaveGameFile
src/main/rom_file	openPakFile__11PakSaveFileP13PakFileSystemPCcl	proven	open+; PI-DMA stream base (vtable _vt.7RomFile, all .data) vs Controller Pak stream _vt.11PakSaveFile
src/main/rom_file	getPak__10PakManagerl	likely	open+; separate class _vt.10PakManager/_vt.7PakSlot (MI over pak_file_system pak manager), no cross calls
src/main/pak_file_system	prepare__16GolKeywordParser	proven	open+; pak manager _vt.13PakFileSystem + trailing run vs sorted name table _vt.16GolKeywordParser (reader subclass)
src/main/smb_reader	SfxBank_ReadSrb	proven	open+; SMB loader vs SRB loader, different consumers; loaders are one per object
src/seg2/cinema_state	enter__10LevelState	proven	open+; cinema state _vt.11CinemaState (+private .data) vs main-level state _vt.10LevelState; one state class per object
src/seg2/bbb_reader	Dmb_Read	proven	open+; BBB loader vs .DMB loader (demo_recording consumer); loaders are one per object
src/seg2/pgb_scb_reader	Scb_Read	likely	open; loader for ground_table vs loader for house_events; loaders are one per object
src/seg2/dispatch_entity	clearStrings__7LevelDb	proven	open+; ctor/dtor of class _vt.14DispatchEntity (seg3 methods) vs six-string record class D_800B47B0
src/seg2/object_name_table	indexOf__6IdListl	proven	open+; string class + table singleton gObjectNameTable vs singleton gIdList, disjoint .data blocks
src/seg2/world_level_db	reset__10RoundClock	proven	open+; string-record subclass _vt.12WorldLevelDb + singleton gWorldLevelDb vs level runtime (D_801274D0..)
```

## purpose
```
src/main/save_file_system	two classes: status base (vtable _vt.14SaveFileSystem) and buffered ROM-stream subclass (_vt.12SaveGameFile)
src/main/gol_string_table	file-opening class (vtable _vt.14GolStringTable) with a stream subclass (D_800049F0)
src/main/gol_file_parser	typed value reader (fixed-point reads, jump tables; vtable _vt.13GolFileParser) and .txt name helpers
src/main/n64_controller_system	controller / Controller Pak / rumble service thread with message-queue request wrappers
src/main/rom_file	PI-DMA ROM stream base (_vt.7RomFile), Controller Pak stream (_vt.11PakSaveFile), MI pak class (_vt.10PakManager)
src/main/pak_file_system	Controller Pak manager (_vt.13PakFileSystem) and sorted name table on the reader (_vt.16GolKeywordParser)
src/main/level_slot_flags	32-entry flag array helpers for level_record
src/main/heap	heap allocator (free-list blocks with packed size/flag/id headers)
src/main/heap_pool_global	global heap instance (static ctor), heap stack, operator new/delete
src/main/sound_front_end	sound-system front end (categories General/ui/game), singleton gMusicPlayer
src/main/sfx_set	audio bank-file object (GAMEDATA\AUDIO\AUDION64), used only via sfx_set_table
src/main/sfx_set_table	singleton wrapper (gSfxSetTable) over sfx_set's bank object
src/main/sfx_player	sound player/channel manager singleton (gSfxPlayer) over sfx_voice
src/main/sfx_handle	sound-effect id table (id lookup, round-robin counter) and small bank-entry class
src/main/sfx_registry	named sound-bank list singleton (gSfxRegistry), lookup by name
src/main/smb_reader	SMB and SRB audio chunk-file loaders
src/seg2/session_runner	user database singleton (GameData\paperboy.udb)
src/seg2/cinema_state	cinema/movie game state (_vt.11CinemaState) and main-level game state (_vt.10LevelState)
src/seg2/pregame_state	pregame game state (PREGAME.LDB), vtable _vt.12PreGameState
src/seg2/front_end_state	front-end UI game state (UI.LDB, LIC0/TOP/GMWM/CRED), vtable _vt.13FrontEndState
src/seg2/bbb_reader	BBB and .DMB chunk-file loaders
src/seg2/ldb_reader	reader-driven chunk-data parser (switch tables), entry Ldb_Read
src/seg2/odb_reader	ODB chunk-file loader
src/seg2/pgb_scb_reader	two chunk loaders for seg3 ground_table and house_events
src/seg2/track_obj	track-object construction dispatch and vector/sqrt helpers
src/seg2/track_obj_manager	track loader (TrackObj, GAMEDATA\TRACKS\*.WDF) and track-object creators
src/seg2/dispatch_entity	ctor/dtor of class _vt.14DispatchEntity (methods in seg3 gol_world_entity) and six-string record class D_800B47B0
src/seg2/level_record	settings/map object with flag set (+0xB8) and bit accessors
src/seg2/demo_recording	DMB scene-data container singleton (gDemoRecording)
src/seg2/directory_stack	GameData path/string helpers, singleton gDirectoryStack
src/seg2/message_dispatcher	event/handler registry singleton (gMessageDispatcher)
src/seg2/object_name_table	string class + string-table singleton, and a second singleton (gIdList)
src/seg2/level_table	level loader (levels\*.LDB/.LDF) and level state; seg2 static ctor
src/seg2/long_name_table	named-object registry (duplicate-name check) and base class _vt.13LongNameTable
src/seg2/world_level_db	string-record subclass singleton (_vt.12WorldLevelDb) and level runtime (timer, object passes)
src/seg2/camera_driver	game-object base class (78-slot vtable _vt.12CameraDriver) and trig helpers
src/seg2/chase_camera	derived game-object class (vtable _vt.11ChaseCamera), update/physics
src/seg2/camera_rig	sin-driven update and singleton wrapper (gCameraRig) over camera_driver methods
```

## Outside scope

**Function starts that are branch targets inside the preceding function.** GCC places code after an
early `jr $ra`, and spimdisasm split there. GCC 2.8 has no sibling calls, so a `b*`/`j` to a
`func_` label is always internal. Each of these labels should be merged into the function named
after "in":
- main: `func_80045CB0` and `func_80045CD8` (in `getEntry__14GolStringTableUs`); `func_800466C8` (in
  `getExtension__13GolFileParser`); `func_800483A8`, `func_800483B4` and `func_800483BC` (in `mapMotorResult__16ControllerDevicel`);
  `func_80048680` and `func_80048694` (in `getButtonState__16ControllerDevicel`); `func_80048D40` (in `seek__7RomFileUl`);
  `func_8004A770` (in `alloc__4HeapUl`); `func_8004AA4C` (in `free__4HeapPv`); `func_8004D6B0` (in
  `find__7SfxBankUs`).
- seg2: `func_800CB360` (in `getFrame__13DemoRecording`); `func_800CB690` (in `nextEvent__9DemoFrame`);
  `func_800CD744` (in `LevelTable_CompareScores`); `func_800CD9A0` and `func_800CD9B8` (in `getFarClip__10LevelTableUc`);
  `func_800CD9E4`, `func_800CD9F8` and `func_800CDA0C` (in `isUnlockedByCheat__10LevelTableUc`; `func_800CD9E4` reads
  `$v1` set there); `func_800CDA2C` (in `isAllowedAtDifficulty__10LevelTableUc`); `func_800CF8D4` (in `findEvent__10RoundClockl`);
  `func_800D330C` (in `func_800D32F0`).

Four `open` candidates in this batch (`func_8004A770`, `func_8004D6B0`, `func_800CB360`,
`func_800CB690`) are such labels. The scan should drop them once the starts are fixed.

**Vtable labels with trailing pad junk.** `D_800B47B0` (dispatch_entity) ends with
`0x00000000, 0x4D61703A` ("Map:", stale string text), and `_vt.12WorldLevelDb` (world_level_db) ends with
`0x800BDE38, 0x800BDE38`. Both vtables are 0x18 bytes plus 8 pad bytes. tu_evidence counts no
function there, but an `absorb` or size for these vtables should stop at +0x18.

**Possible boundary at a misaligned start (no action).** In sfx_handle, `allocate__7SfxBankl`..`__7SfxBank`
look like a separate small class, but `allocate__7SfxBankl` is misaligned (`no`), so no cut is possible.
