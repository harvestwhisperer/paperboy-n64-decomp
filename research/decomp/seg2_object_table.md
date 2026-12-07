# src/seg2/object_table — the object-list base and the `.OBB` holder

## Summary
- Purpose: two classes.
  - `ObjectTable` (vtable `_vt.11ObjectTable`): a name table (`LongNameTable`) with a growing array
    of game objects (`GameObject*`, game_object) and loops that run a virtual of every object
    (vfunc36, vfunc37 from the second object on; vfunc41 with 1/6 on all). Slot 4 is pure.
    Base of the UI hub's screen object (`UiManager`, ui_manager: its constructor calls
    `__11ObjectTable`) and of game_object_manager's object manager (`GameObjectManager`, constructor
    `__17GameObjectManager`, first own field at 0x20).
  - `ObjectBehavior` (0x60 bytes, no vtable): what obb_loader's `Obb_Load` loads a
    `<name>.OBB` file into. game_object_manager's `getObb__17GameObjectManagerPCc` makes one per name; a game object of
    scripted_object keeps one at 0xD8. Ten setters size its arrays (from seg3's free heap
    `gSeg3HeapId` when there is one); the two script arrays come from the script cache
    (`gScriptCache`, script_cache) under the holder's name. `freeAll__14ObjectBehavior` frees everything.
- Strings: `"NULL"` (`D_800B85A0`, unreferenced, kept as a stub at the head of `.rodata`).
- Data owned: `.rodata` `D_800B85A0`, the vtable `_vt.11ObjectTable` (`_vt.11ObjectTable`).
- Types: `include/types/object_table.h`, `include/types/object_behavior.h` (new);
  `include/types/game_object.h` (stand-in for game_object's game object: its vtable slots
  only); stand-ins for other owners' element classes: `unk_800CFC7C.h` (round_clock),
  `group_def.h` (object_record), `path.h` (path), `unk_800F7A64.h` (route).
- Versions: identical.
- TU boundary: the notes' possible cut before `freeAll__14ObjectBehavior` (between the two classes) has no
  section evidence; the TU stays whole.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `growItems__11ObjectTable` | grow the object array by 20 | ui_manager, game_object_manager | matching | |
| `func_800EB57C` | objects 1.. : vfunc37 | player | matching | |
| `func_800EB5F0` | objects 1.. : vfunc36 | player | matching | |
| `_._11ObjectTable` | destructor | ui_manager, game_object_manager | NON_MATCHING tier 1: matches; needs its atlas name | `_._11ObjectTable` |
| `__11ObjectTable` | constructor | ui_manager, game_object_manager | NON_MATCHING tier 1: matches; stores the vtable by its mangled name | `__11ObjectTable` |
| `getItem__11ObjectTableUl` | object `i` | ui_title_screen, route_map | matching | |
| `getCount__11ObjectTable` | object count | ui_title_screen, route_map | matching | |
| `clearItems__11ObjectTable` | forget the objects | ui_manager, game_object_manager | matching | |
| `draw__11ObjectTable` | vfunc5, empty | vtable | matching | |
| `endSlowMotion__11ObjectTable` | empty | round_clock | matching | |
| `slowAll__11ObjectTablel` | all objects: vfunc41(arg, 1/6) | round_clock | matching | |
| `touchesPlayer__11ObjectTableP5Vec3ff` | sphere (`pos`, `radius`) touches the player's radius-75 sphere | scripted_object | matching (the player is cast to `GolWorldEntity` until game.h says it is one) | |
| `func_800EB834` | empty | none | matching | |
| `bindWorld__11ObjectTable` | take the world-object factory (`gWorldObjectFactory`) and `gCameraRig` | ui_manager, game_object_manager | matching | |
| `startObjects__11ObjectTable` | vfunc6, empty | vtable | matching | |
| `freeAll__14ObjectBehavior` | `ObjectBehavior`: free every array | game_object_manager | NON_MATCHING tier 1: matches; `delete[]` calls four element destructors still under placeholder names | |
| `allocRegions__14ObjectBehaviorUl` | size `unk14` (`Region`, spheres) | obb_loader | matching | |
| `makeVariableSet__14ObjectBehavior` | make `unk18` (`ByteSet`) | obb_loader | matching | |
| `allocTimers__14ObjectBehaviorUl` | size `unk28` (`TimedEvent`) | obb_loader | matching | |
| `allocExpressions__14ObjectBehaviorUl` | the second script array, from the cache | obb_loader | matching | |
| `allocPaths__14ObjectBehaviorUl` | size `unk10` (`Path`) | obb_loader | matching | |
| `allocGroups__14ObjectBehaviorUl` | size `unkC` (`GroupDef`) | obb_loader | matching | |
| `allocMotionStates__14ObjectBehaviorUl` | size `unk2C` (bytes) | obb_loader | matching | |
| `allocBehaviorStates__14ObjectBehaviorUl` | size `unk8` (`BehaviorState`) | obb_loader | matching | |
| `allocTriggerScripts__14ObjectBehaviorUl` | the first script array, from the cache | obb_loader | matching | |
| `allocVariables__14ObjectBehaviorUl` | size `unk1C`/`unk20` (words) | obb_loader | matching | |
| `getGroup__14ObjectBehaviorl`..`getPath__14ObjectBehaviorl` | element accessors | game_object_manager | matching | |
| `getBehaviorToken__14ObjectBehaviorl` | `unk8[i].unk8`, 0x27 without the array | scripted_object | matching | |
| `findVariable__14ObjectBehaviorl`/`findVariableIndex__14ObjectBehaviorl` | `unk18` lookups | scripted_object, player | matching | |
| `getBehaviorId__14ObjectBehaviorl`..`getExpression__14ObjectBehaviorl` | element accessors | scripted_object | matching | |
| `findTriggerScript__14ObjectBehaviorl` | the first-array script of a token | scripted_object | matching | |
| `_._14ObjectBehavior` | destructor (empty) | game_object_manager, scripted_object | NON_MATCHING tier 1: matches; needs its atlas name | `_._14ObjectBehavior` |
| `__14ObjectBehavior` | constructor | game_object_manager | matching | `__14ObjectBehavior` |
| `getTriggerScript__14ObjectBehaviorl` | script `i` of the first array | game_object_manager, scripted_object | matching | |
| `setScripts__14ObjectBehaviorP14CompiledScriptP13BehaviorStateUlUl` | set the first script array and `unk8` with their counts | none | matching | |
| `setName__14ObjectBehaviorPCc` | set the name | obb_loader | matching | |

## Open questions
- `gCameraRig`'s type (camera_rig; a pointer whose 0x8 route_map reads): declared `void*` in a new
  `src/seg2/camera_rig.h`.
- Slot 4 of `ObjectTable` takes an `s32` (game_object_manager's override uses it; the UI hub's ignores it).

## Reported to the coordinator
- Renames: `_._11ObjectTable _._11ObjectTable auto`, `__11ObjectTable __11ObjectTable auto`,
  `_vt.11ObjectTable _vt.11ObjectTable auto`, `_._14ObjectBehavior _._14ObjectBehavior auto`,
  `__14ObjectBehavior __14ObjectBehavior auto` (vtable store / `flags & 1` delete).
- `UiManager_Base` (ui_manager's header) is `ObjectTable`: `UiManager` should derive from
  it (its vfunc4 then takes the `s32`).
- New stand-in headers of classes other workers own (`game_object.h` R1, `unk_800CFC7C.h` L,
  `group_def.h` R1, `path.h` E, `unk_800F7A64.h` R2): merge with the owners'.
