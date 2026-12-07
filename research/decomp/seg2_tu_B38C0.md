# src/seg2/tu_B38C0 — the object-list base and the `.OBB` holder

## Summary
- Purpose: two classes.
  - `ObjectTable` (vtable `_vt.11ObjectTable`): a name table (`LongNameTable`) with a growing array
    of game objects (`GameObject*`, tu_BFF50) and loops that run a virtual of every object
    (vfunc36, vfunc37 from the second object on; vfunc41 with 1/6 on all). Slot 4 is pure.
    Base of the UI hub's screen object (`UiManager`, tu_A2C70: its constructor calls
    `__11ObjectTable`) and of tu_BA380's object manager (`GameObjectManager`, constructor
    `__17GameObjectManager`, first own field at 0x20).
  - `ObjectBehavior` (0x60 bytes, no vtable): what tu_8D9F0's `Obb_Load` loads a
    `<name>.OBB` file into. tu_BA380's `getObb__17GameObjectManagerPCc` makes one per name; a game object of
    tu_C2F00 keeps one at 0xD8. Ten setters size its arrays (from seg3's free heap
    `gSeg3HeapId` when there is one); the two script arrays come from the script cache
    (`gScriptCache`, tu_B31D0) under the holder's name. `freeAll__14ObjectBehavior` frees everything.
- Strings: `"NULL"` (`D_800B85A0`, unreferenced, kept as a stub at the head of `.rodata`).
- Data owned: `.rodata` `D_800B85A0`, the vtable `_vt.11ObjectTable` (`_vt.11ObjectTable`).
- Types: `include/types/object_table.h`, `include/types/object_behavior.h` (new);
  `include/types/game_object.h` (stand-in for tu_BFF50's game object: its vtable slots
  only); stand-ins for other owners' element classes: `unk_800CFC7C.h` (tu_97030),
  `group_def.h` (tu_B8300), `path.h` (tu_D9920), `unk_800F7A64.h` (tu_BE2F0).
- Versions: identical.
- TU boundary: the notes' possible cut before `freeAll__14ObjectBehavior` (between the two classes) has no
  section evidence; the TU stays whole.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `growItems__11ObjectTable` | grow the object array by 20 | tu_A2C70, tu_BA380 | matching | |
| `func_800EB57C` | objects 1.. : vfunc37 | tu_CA860 | matching | |
| `func_800EB5F0` | objects 1.. : vfunc36 | tu_CA860 | matching | |
| `_._11ObjectTable` | destructor | tu_A2C70, tu_BA380 | NON_MATCHING tier 1: matches; needs its atlas name | `_._11ObjectTable` |
| `__11ObjectTable` | constructor | tu_A2C70, tu_BA380 | NON_MATCHING tier 1: matches; stores the vtable by its mangled name | `__11ObjectTable` |
| `getItem__11ObjectTableUl` | object `i` | tu_103CB0, tu_A80B0 | matching | |
| `getCount__11ObjectTable` | object count | tu_103CB0, tu_A80B0 | matching | |
| `clearItems__11ObjectTable` | forget the objects | tu_A2C70, tu_BA380 | matching | |
| `draw__11ObjectTable` | vfunc5, empty | vtable | matching | |
| `endSlowMotion__11ObjectTable` | empty | tu_97030 | matching | |
| `slowAll__11ObjectTablel` | all objects: vfunc41(arg, 1/6) | tu_97030 | matching | |
| `touchesPlayer__11ObjectTableP5Vec3ff` | sphere (`pos`, `radius`) touches the player's radius-75 sphere | tu_C2F00 | matching (the player is cast to `GolWorldEntity` until game.h says it is one) | |
| `func_800EB834` | empty | none | matching | |
| `bindWorld__11ObjectTable` | take the world-object factory (`gWorldObjectFactory`) and `gCameraRig` | tu_A2C70, tu_BA380 | matching | |
| `startObjects__11ObjectTable` | vfunc6, empty | vtable | matching | |
| `freeAll__14ObjectBehavior` | `ObjectBehavior`: free every array | tu_BA380 | NON_MATCHING tier 1: matches; `delete[]` calls four element destructors still under placeholder names | |
| `allocRegions__14ObjectBehaviorUl` | size `unk14` (`Region`, spheres) | tu_8D9F0 | matching | |
| `makeVariableSet__14ObjectBehavior` | make `unk18` (`ByteSet`) | tu_8D9F0 | matching | |
| `allocTimers__14ObjectBehaviorUl` | size `unk28` (`TimedEvent`) | tu_8D9F0 | matching | |
| `allocExpressions__14ObjectBehaviorUl` | the second script array, from the cache | tu_8D9F0 | matching | |
| `allocPaths__14ObjectBehaviorUl` | size `unk10` (`Path`) | tu_8D9F0 | matching | |
| `allocGroups__14ObjectBehaviorUl` | size `unkC` (`GroupDef`) | tu_8D9F0 | matching | |
| `allocMotionStates__14ObjectBehaviorUl` | size `unk2C` (bytes) | tu_8D9F0 | matching | |
| `allocBehaviorStates__14ObjectBehaviorUl` | size `unk8` (`BehaviorState`) | tu_8D9F0 | matching | |
| `allocTriggerScripts__14ObjectBehaviorUl` | the first script array, from the cache | tu_8D9F0 | matching | |
| `allocVariables__14ObjectBehaviorUl` | size `unk1C`/`unk20` (words) | tu_8D9F0 | matching | |
| `getGroup__14ObjectBehaviorl`..`getPath__14ObjectBehaviorl` | element accessors | tu_BA380 | matching | |
| `getBehaviorToken__14ObjectBehaviorl` | `unk8[i].unk8`, 0x27 without the array | tu_C2F00 | matching | |
| `findVariable__14ObjectBehaviorl`/`findVariableIndex__14ObjectBehaviorl` | `unk18` lookups | tu_C2F00, tu_CA860 | matching | |
| `getBehaviorId__14ObjectBehaviorl`..`getExpression__14ObjectBehaviorl` | element accessors | tu_C2F00 | matching | |
| `findTriggerScript__14ObjectBehaviorl` | the first-array script of a token | tu_C2F00 | matching | |
| `_._14ObjectBehavior` | destructor (empty) | tu_BA380, tu_C2F00 | NON_MATCHING tier 1: matches; needs its atlas name | `_._14ObjectBehavior` |
| `__14ObjectBehavior` | constructor | tu_BA380 | matching | `__14ObjectBehavior` |
| `getTriggerScript__14ObjectBehaviorl` | script `i` of the first array | tu_BA380, tu_C2F00 | matching | |
| `setScripts__14ObjectBehaviorP14CompiledScriptP13BehaviorStateUlUl` | set the first script array and `unk8` with their counts | none | matching | |
| `setName__14ObjectBehaviorPCc` | set the name | tu_8D9F0 | matching | |

## Open questions
- `gCameraRig`'s type (tu_9C470; a pointer whose 0x8 tu_A80B0 reads): declared `void*` in a new
  `src/seg2/tu_9C470.h`.
- Slot 4 of `ObjectTable` takes an `s32` (tu_BA380's override uses it; the UI hub's ignores it).

## Reported to the coordinator
- Renames: `_._11ObjectTable _._11ObjectTable auto`, `__11ObjectTable __11ObjectTable auto`,
  `_vt.11ObjectTable _vt.11ObjectTable auto`, `_._14ObjectBehavior _._14ObjectBehavior auto`,
  `__14ObjectBehavior __14ObjectBehavior auto` (vtable store / `flags & 1` delete).
- `UiManager_Base` (tu_A2C70's header) is `ObjectTable`: `UiManager` should derive from
  it (its vfunc4 then takes the `s32`).
- New stand-in headers of classes other workers own (`game_object.h` R1, `unk_800CFC7C.h` L,
  `group_def.h` R1, `path.h` E, `unk_800F7A64.h` R2): merge with the owners'.
