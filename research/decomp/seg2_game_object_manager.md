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
  (a track object's collision part, `makeCollideObject`).
- Data owned: `.rodata` literals, `jtbl_800B86C8` (`makeObject__17GameObjectManagerP12ObjectRecordl`), the vtable `_vt.17GameObjectManager`.
  `"OBB"` (`D_800B86C0`) and `"ODB"` (`D_800B871C`) stay stubs and are named by the compiled
  code (the ROM places them where `makeObject__17GameObjectManagerP12ObjectRecordl`'s inline helpers put them).
- Types: `include/types/game_object_manager.h` (new); `game_object.h` (stand-in, flags at 0x94,
  `unk70`, four methods); `OdbFile` gained its constructor and two methods (object_desc).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__17GameObjectManagerl` | vfunc4: run the objects (near ones by distance) | vtable | asm: needs `gRoundClock`/`gChaseCamera`/`gGameSettings` fields | |
| `draw__17GameObjectManager` | vfunc5: draw objects in front of the camera, fading 124..128 | vtable | asm: render device chain (`gGameContextPtr`) untyped | |
| `initRegions` | per-object holder setup | `makeObject__17GameObjectManagerP12ObjectRecordl` | asm | |
| `makeObject__17GameObjectManagerP12ObjectRecordl` | make a track object's game object | level_table, world_level_db, 6 more | asm (666 lines); takes a third argument (`unk4D4`) the declaration lacks | |
| `makeCollideObject` | factory for kind 20 (with `"COLLIDE"`) | `makeObject__17GameObjectManagerP12ObjectRecordl` | asm | |
| `startObjects__17GameObjectManager` | vfunc6: objects' vfunc28; holders within 128 of the player: `wake__14ScriptedObject` | vtable | matching | |
| `isInGameMode__17GameObjectManagerP10GameObject` | object visible in this game mode | `retireOutOfMode__17GameObjectManager` | asm: needs `Unk_801274A0::unk4`, `Route::unkB05` | |
| `slamNearby__17GameObjectManagerP10GameObject` | message 0x2E from objects within 50 units | player | asm: `DispatchMessage` has no constructor from `DispatchEntity*` | |
| `setBrightness__17GameObjectManagerl` | `setBrightness__10GameObjectl(flags)` on all objects | level_table | matching | |
| `sumBonus__17GameObjectManager` | sum of `getVar__14ScriptedObjectl(0x41)` | level_table | matching | |
| `retireOutOfMode__17GameObjectManager` | retire objects `isInGameMode__17GameObjectManagerP10GameObject` rejects | level_table | matching | |
| `matchesGameMode`, `matchesSubscriberCount` | mode/count tests | none | asm (as `isInGameMode__17GameObjectManagerP10GameObject`) | |
| `broadcast__17GameObjectManagerl`, `makeAllGroups__17GameObjectManager` | holder objects: `handleEvent__14ScriptedObjectl`, `makeGroups__14ScriptedObject` | round_clock, game_session | matching | |
| `makeChaseCamera`..`makePlayer` | the twelve factories | `makeObject__17GameObjectManagerP12ObjectRecordl` | asm: need `Unk_800CEAC0`'s 0x4/0x8 typed and the subclasses' headers | |
| `releaseOdb__17GameObjectManagerP7OdbFile` | drop an `.ODB` reference | scripted_object, anim_world_object | matching | |
| `getOdb__17GameObjectManagerPCc` | get an `.ODB` by name | anim_world_object | asm: `OdbFile` is 0x14 bytes (header says 0x10) | |
| `releaseObb__17GameObjectManagerP14ObjectBehavior` | drop an `.OBB` reference | scripted_object | NON_MATCHING tier 1: path arguments in the other order; needs `_._14ObjectBehavior` | |
| `getObb__17GameObjectManagerPCc` | get an `.OBB` holder by name | `makeObject__17GameObjectManagerP12ObjectRecordl` | matching | |
| `indexOf__17GameObjectManagerPCc` | name index | none | matching | |
| `destroyObject__17GameObjectManagerP10GameObject` | remove and delete one object | `destroyAll__17GameObjectManager` | matching | |
| `func_800F40D4`, `func_800F40DC` | setter, empty | game_session_frame | matching | |
| `initPaths`, `initValues`, `initGroupDefs` | per-object holder element setup from a bit word | `makeObject__17GameObjectManagerP12ObjectRecordl` | asm: an on-stack bit reader (`testFlag__11LevelRecordl` on a 16-byte local) | |
| `drawFlagged__17GameObjectManager` | vfunc27(flags) of objects with flags 0 and 8 | none | matching | |
| `drawBackdrop__17GameObjectManager` | draw the kind-9 object | track_obj_manager | asm (render device) | |
| `updateBackdrop__17GameObjectManagerl` | kind-9 object's vfunc26(steps) | game_session_frame | matching | |
| `destroyAll__17GameObjectManager` | free all objects | game_session | matching | |
| `setup__17GameObjectManager` | init: factory, 200-name table | game_session | matching | |
| `_._17GameObjectManager` | destructor | vtable | NON_MATCHING tier 1: matches; needs its atlas name | `_._17GameObjectManager` |
| `__17GameObjectManager` | constructor | game_session | NON_MATCHING tier 1: matches; stores the vtable by its mangled name | `__17GameObjectManager` |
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
