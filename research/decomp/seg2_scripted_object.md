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
- Strings: "%d" (`interpret`, `addScore`), "CHECKPOINT" (`custom`), "FXfont" (`addScore`).
- Data owned: `.rodata` the literals, `jtbl_800B8FA8` (the interpreter's), the vtable
  `_vt.14ScriptedObject`; `.bss` `sAddTimeText`, `sScriptPoint`.
- Types: new `ScriptedObject`; first definitions (owners' names, for the merge) of
  `GameObject` (game_object), `ObjectBehavior` (object_table), `ObjectGroupIter` (object_record),
  `Unk_800B49A4`/`TimedEvent` (round_clock), `Path` (path), `MotionState`
  (motion_state_factory); `House` gets `unk0/4/8`, `objs[2]`, `objCount`; `Route`
  `leaveHouse__5RouteP14ScriptedObject`, `attachChild__5RouteP5HouseP10GameObject`; `TokenList` `indexOf__9TokenListl`.
- Versions: none seen.

## Functions (ROM order)
Built `-O3` (pass 14): all 92 match.

| Function | What | Status |
|---|---|---|
| `Script_GetQuadrant` | direction test (0..3) | matching |
| `Script_InterceptDir` | intercept direction | matching |
| `startObject__14ScriptedObject` | vfunc28: start (effects, 0x51, 0x4A, slot) | matching |
| `setupScript__14ScriptedObject` | make timers and variables | matching |
| `release__14ScriptedObject` | vfunc24: release | matching |
| `advance__14ScriptedObjectl` | vfunc26: frame update | matching |
| `checkRegions__14ScriptedObject` | sphere enter/leave messages | matching |
| `sendNear__14ScriptedObject` | 0x33 to near objects | matching |
| `handleEvent__14ScriptedObjectl` | run the handler of a key | matching |
| `interpret__14ScriptedObjectPUc` | the command interpreter (opcodes commented in the source) | matching |
| `enterBehavior__14ScriptedObjectSc` | enter a state | matching |
| `nearestInGroupTo__14ScriptedObjectUlG5Vec3f`/`F434`/`F5D4` | nearest/nearest/farthest object of a group | matching |
| `farthestPathPoint__14ScriptedObjectUl` | farthest point of a set | matching |
| `nearestRegionPoint__14ScriptedObjectUl`/`FFA20`/`FFB78` | sphere surface near/far/random point | matching |
| `perform__14ScriptedObjectlUc` | vfunc58: push | matching |
| `shoot__14ScriptedObjectP5Vec3fT1PCc` | vfunc35: launch a child object | tier 3 |
| `nextAnim__14ScriptedObject`/`0410` | vfunc36/37: next/previous animation | matching |
| `bounce__14ScriptedObjectP10GameObjectf` | bounce off an object | matching |
| `applyHouseMaterials__14ScriptedObject` | house materials by slot | matching |
| `setVarAt__14ScriptedObjectUll`..`setOdb__14ScriptedObjectP7OdbFile` | accessors, groups, points, arguments, messages | matching |
| `deleteScript__14ScriptedObject` | delete the script | matching |
| `_._14ScriptedObject` | destructor | matching |
| `__14ScriptedObject` | constructor | matching |

## Open questions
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

## Pass 8: the interpreter
- Written as C++ from the asm (m2c first, then each case by hand): after a two-byte header
  (`code[1]` = length) each opcode reads its arguments through `readArg` (0x3F variable, 0x40..0x46
  constants/group/path/sphere). Tests 0x29..0x35 (non-zero, zero, ==, !=, <, <=, >, >=, in/out
  of a sphere, or, not) set `cond`; after a test the commands run only while `cond` holds, until
  0x33. Groups: variables (0x36..0x3C set/add/sub/mul/not/inc/dec), states and expressions
  (0x3D, 0x3E, 0x76), `perform` (0x48, 0x49, 0x4D), messages to the target (0x4E hit, 0x4F), target
  selection (0x50..0x57: other, player, self, group member/path point/sphere centre, random,
  nearest, farthest), rumble (0x58, 0x59), timers (0x5A..0x5B, 0x62..0x64), effects (0x5C..0x61, the
  player's from 0x5F), `custom` (0x65), turning (0x77 intercept, 0x78..0x7B face away/towards a point
  or object, 0x88 by degrees), the house in the slot (0x7D..0x81), player queries (0x83..0x85, 0x99),
  messages 0x5A+n to a group/parent/target/next instance (0x8A..0x8E), freezing (0x9A..0x9D),
  the clock/lives/health (0x96..0x98), player action bits (0x9E), sounds (0xA1..0x106, 0xE6).
- Data: `D_800B8F94` (0, 0, 1) and `sAddTimeText` are declared in `scripted_object.h`; `"%d"`
  stays the `D_800B8FA0` stub (shared).
- (pass 8's reading of the opcodes; the source is right where they differ)
- 0x67 reads the difficulty's low byte (`lb 7`); 0x63/0x64's first argument is the timer as in
  0x62 (m2c read them otherwise; check when matching).

## Pass 14: `-O3`
- The tail runs from `setVarAt` to `setOdb` (the accessors first in the source), so the source order is: accessors, constructor,
  destructor, `Script_*`, `reset`.., the events, `interpret`, `wake`.., the points and groups, `hasVar`.., `perform`, `shoot`,
  the animation steps, `bounce`, then `findScriptEffect` to `setVarAt`.
- `nextAnim`, `prevAnim`, `applyHouseMaterials` and `farthestPathPoint` are in place because they read fields through inline getters
  (the world object, the entity's flags and table, the house's flags): written directly they count too few instructions.
- GameObject's header accessors (`isRemoved__10GameObject`, `isFrozen__10GameObject`, `isInstanced__10GameObject`, `canPlaySounds__10GameObject`, `copyPosition__10GameObjectP5Vec3f`, `getPaths__10GameObject`..) and the
  vector helpers (`vec3_distSq`, `vec3_scale`..) were inlined everywhere here.
- `interpret`: `x` and `v` are shared by the comparing and arithmetic commands, every other command has its own block of
  variables; `nextByte`/`readByte` read the code through its address.
- `enterBehavior` takes an `s8` (callers sign-extend): declared with an asm label until its name is `enterBehavior__14ScriptedObjectSc`.

### Oddities of the game's interpreter (kept)
- LoopTime and LoopCount drop their first argument and use the second both as the timer's index and as the value.
- GETLEFT and GETFRONT have no `break` when their condition is false: they run on into TIG and BONUS.
- ELSEIF after a true branch makes the condition false (it is not an "or").
- SEND reaches every object of the group, SENDCHILD only this object's children in it (the draft had the two swapped).
