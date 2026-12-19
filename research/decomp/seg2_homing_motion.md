# src/seg2/homing_motion — HomingMotion, a ground-probing behaviour

## Summary
- Purpose: an `MotionState` (kind 0x34) that on start sets its object off along its direction
  at `speed` (key 0x32; `setSpeed__12HomingMotionf` sets it) and clears its ground probe (0x14).
- Data owned: `.rodata` the update's literals, `_vt.12HomingMotion` (vtable, compiled).
- Types: `HomingMotion` (`include/types/homing_motion.h`).
- Versions: identical.
- Built `-O3`: `update` in place, the rest in the tail in reverse source order. The gravity (-16) is a local set
  before a call: the scheduler moves its load down past the calls, but it keeps the saved register (`$f20`).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__12HomingMotionl` | vfunc4: steers toward the target (`getTargetCenter__14ScriptedObjectP5Vec3f`): the velocity turns toward it (96/s, harder the more it points away), climbs or drops toward its height (16/s), follows the ground probe on the ground; emits the player's "FXturbo" particles from the object | vtable | matching | |
| `_._12HomingMotion` | destructor | | matching | `_._12HomingMotion` |
| `__12HomingMotion` | constructor (kind 0x34) | motion_state_factory | matching | `__12HomingMotion` |
| `begin__12HomingMotion` | vfunc3: sets off at key 0x32's speed | vtable | matching | |
| `setParam__12HomingMotionG15MotionState_Arg` | vfunc2: stores its argument | vtable | matching | |
| `setSpeed__12HomingMotionf` | sets the speed | | matching | |
