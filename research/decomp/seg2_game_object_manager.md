# src/seg2/game_object_manager — the round's object manager

## Summary
- Purpose: `GameObjectManager` (vtable `_vt.17GameObjectManager`, 0x4E4 bytes; one instance `gGameObjectManager`, the
  game session's `unk34`) derives from object_table's object list (`ObjectTable`). It makes the
  game object of each track object (`makeObject__17GameObjectManagerP12ObjectRecordl`: a switch on the description's kind at
  0x64 over twelve small factories, each building one subclass of game_object's
  `GameObject` and handing it its world object from the world-object factory), runs the
  objects each frame (vfunc4/5/6) and shares the `.OBB` holders (`ObjectBehavior`) and `.ODB`
  databases (`OdbFile`) by name: a 200-entry name table (`index`, the same inline as
  `TrackObjManager::index` in track_obj_manager), with reference counts at 0x24 and the objects at 0x1B4.
- Strings: `"TrackObj"`, `""`, `"OBB"`/`"OBF"` (holder file extensions), `"ODB"`, `"COLLIDE"`
  (a track object's collision part, `makeCollideObject__17GameObjectManagerP12ObjectRecord`).
- Data owned: `.rodata` literals, `jtbl_800B86C8` (`makeObject__17GameObjectManagerP12ObjectRecordl`), the vtable `_vt.17GameObjectManager`.
  All literals and the vtable are compiled.
- Types: `include/types/game_object_manager.h` (new); `game_object.h` (stand-in, flags at 0x94,
  `unk70`, four methods); `OdbFile` gained its constructor and two methods (object_desc).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__17GameObjectManagerl` | vfunc4: paused for a cut scene (`gRoundClock` unk38): player and `unk4DC` only; else wake record-made objects within the chase camera's far distance (x/y), sleep the others, advance those that play sounds or are frozen (7/8 of the steps on easy) | vtable | matching (pass 8) | |
| `draw__17GameObjectManager` | vfunc5: draw objects up to 128 in front of the chase camera, fading from 124 (device `setAlphaOverride`), the player last | vtable | matching (pass 8) | |
| `initRegions__17GameObjectManagerP10GameObjectUlP14ObjectBehavior` | the object's spheres from its holder (flag-word mask), trigger-script spheres get flag 2 | `makeObject__17GameObjectManagerP12ObjectRecordl` | matching (pass 8) | `initRegions__17GameObjectManagerP10GameObjectUlP14ObjectBehavior` |
| `makeObject__17GameObjectManagerP12ObjectRecordl` | make a track object's game object (see the comment in the source) | level_table, world_level_db, 6 more | matching (pass 13) | |
| `makeCollideObject__17GameObjectManagerP12ObjectRecord` | factory for kind 20 (with `"COLLIDE"`) | `makeObject__17GameObjectManagerP12ObjectRecordl` | matching (pass 8) | `makeCollideObject__17GameObjectManagerP12ObjectRecord` |
| `startObjects__17GameObjectManager` | vfunc6: objects' vfunc28; holders within 128 of the player: `wake__14ScriptedObject` | vtable | matching | |
| `isInGameMode__17GameObjectManagerP10GameObject` | the object takes part in this round: subscriber-count and difficulty tests (both inlined) | `retireOutOfMode__17GameObjectManager` | matching (pass 8) | `isInRound` (tentative) |
| `slamNearby__17GameObjectManagerP10GameObject` | message 0x2E from objects within 50 units | player | matching (pass 13) | |
| `setBrightness__17GameObjectManagerl` | `setBrightness__10GameObjectl(flags)` on all objects | level_table | matching | |
| `sumBonus__17GameObjectManager` | sum of `getVar__14ScriptedObjectl(0x41)` | level_table | matching | |
| `retireOutOfMode__17GameObjectManager` | retire objects `isInGameMode__17GameObjectManagerP10GameObject` rejects | level_table | matching | |
| `matchesDifficulty__17GameObjectManagerP10GameObject`, `matchesSubscriberCount__17GameObjectManagerP10GameObject` | difficulty test (unkCC bits 0x100/0x200/0x400 for `gGameSettings->difficulty` 0/1/2); subscriber test (0x1000: unkCE < subscribers, 0x2000: subscribers < unkCE) | none | matching (pass 8; bodies twice: methods and the static inline copies `isInGameMode__17GameObjectManagerP10GameObject` inlines) | `matchesDifficulty__17GameObjectManagerP10GameObject`, `matchesSubscriberCount__17GameObjectManagerP10GameObject` |
| `broadcast__17GameObjectManagerl`, `makeAllGroups__17GameObjectManager` | holder objects: `handleEvent__14ScriptedObjectl`, `makeGroups__14ScriptedObject` | round_clock, game_session | matching | |
| `makeChaseCamera__17GameObjectManagerP12ObjectRecord`..`makePlayer__17GameObjectManagerP12ObjectRecord` | the twelve factories | `makeObject__17GameObjectManagerP12ObjectRecordl` | matching (pass 8; methods, asm labels) | `<name>__17GameObjectManagerP12ObjectRecord` |
| `releaseOdb__17GameObjectManagerP7OdbFile` | drop an `.ODB` reference | scripted_object, anim_world_object | matching | |
| `getOdb__17GameObjectManagerPCc` | get an `.ODB` by name | anim_world_object | matching (pass 8) | |
| `releaseObb__17GameObjectManagerP14ObjectBehavior` | drop an `.OBB` reference | scripted_object | matching (pass 13) | |
| `getObb__17GameObjectManagerPCc` | get an `.OBB` holder by name | `makeObject__17GameObjectManagerP12ObjectRecordl` | matching | |
| `indexOf__17GameObjectManagerPCc` | name index | none | matching | |
| `destroyObject__17GameObjectManagerP10GameObject` | remove and delete one object | `destroyAll__17GameObjectManager` | matching | |
| `func_800F40D4`, `func_800F40DC` | setter, empty | game_session_frame | matching | |
| `initPaths__17GameObjectManagerP10GameObjectUlP14ObjectBehavior`, `initValues__17GameObjectManagerP10GameObjectUlP14ObjectBehavior`, `initGroupDefs__17GameObjectManagerP10GameObjectUlP14ObjectBehavior` | per-object holder element setup from a bit word (`FlagMask`) | inlined into `makeObject__17GameObjectManagerP12ObjectRecordl` | matching (pass 8; bodies twice: methods and the static inline copies `makeObject__17GameObjectManagerP12ObjectRecordl` uses) | `init<X>__17GameObjectManagerP10GameObjectUlP14ObjectBehavior` |
| `drawFlagged__17GameObjectManager` | vfunc27(flags) of objects with flags 0 and 8 | none | matching | |
| `drawBackdrop__17GameObjectManager` | draw the kind-9 object without the z-buffer | track_obj_manager | matching (pass 8) | |
| `updateBackdrop__17GameObjectManagerl` | kind-9 object's vfunc26(steps) | game_session_frame | matching | |
| `destroyAll__17GameObjectManager` | free all objects | game_session | matching | |
| `setup__17GameObjectManager` | init: factory, 200-name table | game_session | matching | |
| `_._17GameObjectManager` | destructor | vtable | matching (pass 13) | `_._17GameObjectManager` |
| `__17GameObjectManager` | constructor | game_session | matching (pass 13) | `__17GameObjectManager` |
| `func_800F469C` | `unk4DC` | none | matching | |
| `GameObjectManager_Get` | `gGameObjectManager` | none | matching | |

## Reported to the coordinator
- Renames: `_._17GameObjectManager _._17GameObjectManager auto`, `__17GameObjectManager __17GameObjectManager auto`,
  `_vt.17GameObjectManager _vt.17GameObjectManager auto`.
- `gGameObjectManager` (player.h, `void*`) is `GameObjectManager*`; so is `LevelTable::unk48` /
  `WorldLevelDb::unk48`.
- `Unk_800F3CE8` (anim_world_object.h) is `OdbFile`; `OdbFile` is 0x14 bytes.
- `Unk_800F252C` is the game object `GameObject`; `makeObject__17GameObjectManagerP12ObjectRecordl` takes a third `s32`.
- `Unk_800CEAC0`: 0x4 is the track object's `ObjectDesc*`, 0x8 its `u8` variant.
- `Unk_801274A0`: 0x4 the game mode (0..2), 0x18 a flag; `Route`: 0xB05 a count.
- `DispatchMessage` needs a constructor from `DispatchEntity*` for `slamNearby__17GameObjectManagerP10GameObject`.

## Pass 8
- The factories, `makeCollideObject__17GameObjectManagerP12ObjectRecord`, the mode tests, the holder setup (`init*`) are
  `GameObjectManager` methods (a0 is the manager; asm labels keep the atlas names): propose the
  mangled names in the table.
- `matchesDifficulty__17GameObjectManagerP10GameObject` tests the difficulty (`GameSettings::difficulty`), not a game mode;
  `isInGameMode` is "takes part in this round".
- `FlagMask` (`include/types/flag_mask.h`): the 16-byte reader of a
  holder mask; its test is `testFlag__8FlagMaskl` (an asm label on the struct's method):
  LevelRecord begins with the same words (the flag word's address at 4). The real class may be a
  bit-array base of LevelRecord whose method pass 7 named after LevelRecord.
- `CameraDriver::getFarPoint` returns the far distance (f32, `$f0` used by `update`); its draft
  returns it.
- `GameObject::func_800F9EE4` takes the record (`makeObject` passes it in `$a1`).
- `Path::func_80113060(Path*)`: the empty counterpart of `copy` `initPaths__17GameObjectManagerP10GameObjectUlP14ObjectBehavior` calls with the
  holder's path (second declaration with the same label).
- `slamNearby`: matches with the message declared first (`DispatchMessage msg;` before the loop,
  `msg.set(o, obj, 0x2E)`), which needs `DispatchMessage()` and an inline setter in
  `dispatch_message.h` (not this TU's; reported).

## Pass 13: built `-O3`, the whole TU matches (47 functions, `.rodata`, vtable)
- The static inline copies (`setupGroupDefs`, `matchesDifficulty`'s and so on) and the inline `index()` are gone: the
  methods themselves are inlined under `-O3`, `index()` is `indexOf`. With that `makeObject` fell from 170 differing
  instructions to 11.
- Five functions stay in place only because they pass the inline limit, which fixes how much their source inlines:
  `makeCollideObject__17GameObjectManagerP12ObjectRecord` (an accessor for the record's description), `startObjects`, `slamNearby` (accessors, a distance
  helper), `initRegions__17GameObjectManagerP10GameObjectUlP14ObjectBehavior`, `isInGameMode` (`return 1`/`return 0`). The accessors are a choice that fits the size, not evidence.
- "ODB" lies before "COLLIDE" in `.rodata`: `getOdb` and `releaseOdb` are defined before `makeCollideObject__17GameObjectManagerP12ObjectRecord`.
- `makeObject`: the resource name's test indexes `names` with the `s32` variant, its read with a `(u8)` cast (the ROM
  keeps two shifts of the variant).
- `DispatchMessage()` and `set` added to `dispatch_message.h`.
