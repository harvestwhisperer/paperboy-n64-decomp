# src/seg2/scripted_object — ScriptedObject, the script-driven round object

## Summary
- Purpose: the class `ScriptedObject` (`include/types/scripted_object.h`, 0x14C bytes), derived from
  game_object's round object `GameObject`. Each object has a script (`ObjectBehavior`, object_table)
  that maps message keys to command lists per state; `handleEvent__14ScriptedObjectl(key)` finds the handler
  (its group must hold the message's other object, its variant must be the last sphere
  touched) and runs its code through `interpret__14ScriptedObjectPUc`, the command interpreter (a 190-case
  switch, 0x3568 bytes). Messages seen here: 0x30 start, 0x31 stop, 0x33 near/touching an
  object of a watched group, 0x34/0x35 animation ended, 0x38/0x39 sphere entered/left,
  0x4A/0x4B state entered/left, 0x51 launched, 0x2D (variable: the near distance), 0x4C
  (register in the slot). Also: variables (`vars`, initial values from the script or the
  description), timers (`TimedEvent`, run by the round clock `gRoundClock`), slow motion
  (`vfunc41`/`vfunc42`: `slowRate` for `slowFrames`), a target to follow, groups of
  objects (`ObjectGroup`, iterated with object_record's `ObjectGroupIter`), one action per state
  (`MotionState`, made by `gMotionStateFactory`), point sets and spheres for the script's positions
  (results in the static `sScriptPoint`), launching child objects (`vfunc35`), the hit score
  ("FXfont", "%d" of the description's `points`), "CHECKPOINT" (vfunc59 kind 10).
- Free functions: `Script_GetQuadrant`, `Script_InterceptDir`, `Script_IsOnSide`, `Script_IsAhead` (vector
  tests and a bisected intercept direction used by the interpreter; Vec3f by value).
- Strings: "FXfont" (compiled, `literal`), "%d" (`D_800B8FA0`) and "CHECKPOINT" (`D_800B92EC`)
  stay `INCLUDE_RODATA` and are named from C until `interpret__14ScriptedObjectPUc` is C (it shares "%d").
- Data owned: `.rodata` the literals, `jtbl_800B8FA8` (the interpreter's), the vtable
  `_vt.14ScriptedObject`; `.bss` `sAddTimeText`, `sScriptPoint`.
- Types: new `ScriptedObject`; first definitions (owners' names, for the merge) of
  `GameObject` (game_object), `ObjectBehavior` (object_table), `ObjectGroupIter` (object_record),
  `Unk_800B49A4`/`TimedEvent` (round_clock), `Path` (path), `MotionState`
  (motion_state_factory); `House` gets `unk0/4/8`, `objs[2]`, `objCount`; `Route`
  `leaveHouse__5RouteP14ScriptedObject`, `attachChild__5RouteP5HouseP10GameObject`; `TokenList` `indexOf__9TokenListl`.
- Versions: none seen.

## Functions (ROM order)
Status: 62 matching, 29 `NON_MATCHING` (tiers in `research/nonmatching/tiers.csv`), 1 asm
(`interpret__14ScriptedObjectPUc`, the interpreter, not attempted).

| Function | What | Status |
|---|---|---|
| `Script_GetQuadrant` | direction test (0..3) | tier 1 |
| `Script_InterceptDir` | intercept direction | tier 2 |
| `startObject__14ScriptedObject` | vfunc28: start (effects, 0x51, 0x4A, slot) | matching |
| `setupScript__14ScriptedObject` | make timers and variables | tier 2 |
| `release__14ScriptedObject` | vfunc24: release | tier 2 (needs `_._10TimedEvent`) |
| `advance__14ScriptedObjectl` | vfunc26: frame update | tier 2 |
| `checkRegions__14ScriptedObject` | sphere enter/leave messages | matching |
| `sendNear__14ScriptedObject` | 0x33 to near objects | tier 3 (needs `_._15ObjectGroupIter`) |
| `handleEvent__14ScriptedObjectl` | run the handler of a key | tier 2 |
| `interpret__14ScriptedObjectPUc` | the command interpreter | asm |
| `enterBehavior__14ScriptedObjectUc` | enter a state | tier 2 |
| `nearestInGroupTo__14ScriptedObjectUlG5Vec3f`/`F434`/`F5D4` | nearest/nearest/farthest object of a group | tier 2 (iterator destructor name) |
| `farthestPathPoint__14ScriptedObjectUl` | farthest point of a set | tier 2 |
| `nearestRegionPoint__14ScriptedObjectUl`/`FFA20`/`FFB78` | sphere surface near/far/random point | matching |
| `perform__14ScriptedObjectlUc` | vfunc58: push | tier 2 |
| `shoot__14ScriptedObjectP5Vec3fT1PCc` | vfunc35: launch a child object | tier 3 |
| `nextAnim__14ScriptedObject`/`0410` | vfunc36/37: next/previous animation | tier 1 |
| `bounce__14ScriptedObjectP10GameObjectf` | bounce off an object | tier 2 |
| `applyHouseMaterials__14ScriptedObject` | house materials by slot | tier 2 |
| `setVarAt__14ScriptedObjectUll`..`setOdb__14ScriptedObjectP7OdbFile` | accessors, groups, points, arguments, messages | matching but those listed in tiers.csv |
| `deleteScript__14ScriptedObject` | delete the script | tier 1 (needs `_._14ObjectBehavior`) |
| `_._14ScriptedObject` | destructor | tier 1 (needs `_._14ScriptedObject`, `_._10GameObject`) |
| `__14ScriptedObject` | constructor | tier 1 (needs `_vt.14ScriptedObject`) |

## Open questions
- `interpret__14ScriptedObjectPUc`: the interpreter; its opcodes are the vocabulary of the `.ODB`/script data.
- `unk10C`/`unk10D` (getters only here).

## Reported to the coordinator
- Renames: `_._14ScriptedObject -> _._14ScriptedObject`, `_vt.14ScriptedObject -> _vt.14ScriptedObject` (auto);
  owners' destructors this TU needs: `_._10GameObject -> _._10GameObject`,
  `_._15ObjectGroupIter -> _._15ObjectGroupIter`, `_._10TimedEvent -> _._10TimedEvent`,
  `_._14ObjectBehavior -> _._14ObjectBehavior`.
- `Unk_800F252C` (world_level_db's placeholder for what `makeObject__17GameObjectManagerP12ObjectRecordl` returns) is `ScriptedObject`;
  `setPose__14ScriptedObjectUcUc` is its method and world_level_db's call follows (cast).
- `gGameObjectManager` is an `GameObjectManager*`, `gObjectDescDb` an `ObjectDescDb*`, `gRoundClock` an
  `Unk_800B49A4*` (casts meanwhile); `GolApp::unk78` a `GolRenderDevice*`.
- `Tutorial` (tutorial) has a word at 0x14 set to 1 by vfunc59 (written through `pad0`).
- `EffectRecord` (record) has its name at 0x14 (`unk14` is a `u8`; cast).
