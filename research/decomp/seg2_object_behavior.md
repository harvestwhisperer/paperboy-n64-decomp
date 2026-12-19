# src/seg2/object_behavior — ObjectBehavior, the `.OBB` holder

## Summary
- Purpose: `ObjectBehavior` (0x60 bytes, no vtable): what obb_loader's `Obb_Load` loads a
  `<name>.OBB` file into. game_object_manager's `getObb__17GameObjectManagerPCc` makes one per name; a game object of
  scripted_object keeps one at 0xD8. Ten setters size its arrays (from seg3's free heap
  `gSeg3HeapId` when there is one); the two script arrays come from the script cache
  (`gScriptCache`, script_cache) under the holder's name. `freeAll__14ObjectBehavior` frees everything.
- TU boundary (pass 19): cut from `object_table` without a pad, at a 16-aligned address: `freeAll` stands in place behind `ObjectTable`'s
  `-O3` tail; each half matches whole with its functions in natural order.
- Data owned: none. Types: `include/types/object_behavior.h`. Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `freeAll__14ObjectBehavior` | `ObjectBehavior`: free every array | game_object_manager | matching | |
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
| `_._14ObjectBehavior` | destructor (empty) | game_object_manager, scripted_object | matching | `_._14ObjectBehavior` |
| `__14ObjectBehavior` | constructor | game_object_manager | matching | `__14ObjectBehavior` |
| `getTriggerScript__14ObjectBehaviorl` | script `i` of the first array | game_object_manager, scripted_object | matching | |
| `setScripts__14ObjectBehaviorP14CompiledScriptP13BehaviorStateUlUl` | set the first script array and `unk8` with their counts | none | matching | |
| `setName__14ObjectBehaviorPCc` | set the name | obb_loader | matching | |
