# src/seg2/homing_motion — HomingMotion, a ground-probing behaviour

## Summary
- Purpose: an `MotionState` (kind 0x34) that on start sets its object off along its direction
  at `speed` (key 0x32; `setSpeed__12HomingMotionf` sets it) and clears its ground probe (0x14); the update
  (`update__12HomingMotionl`, 0x51C bytes, the ground probe and the object's sphere/effect, still asm)
  moves it.
- Data owned: `.rodata` the update's literals, `_vt.12HomingMotion` (vtable, compiled: vfunc2 is
  declared first so it is the key function).
- Types: `HomingMotion` (`include/types/homing_motion.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__12HomingMotionl` | vfunc4: moves on the ground | vtable | asm | |
| `_._12HomingMotion` | destructor | | matching (`.set` alias) | `_._12HomingMotion` |
| `__12HomingMotion` | constructor (kind 0x34) | motion_state_factory | matching (asm label) | `__12HomingMotion` |
| `begin__12HomingMotion` | vfunc3: sets off at key 0x32's speed | vtable | matching | |
| `setParam__12HomingMotionG15MotionState_Arg` | vfunc2: stores its argument | vtable | matching | |
| `setSpeed__12HomingMotionf` | sets the speed | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12HomingMotion -> _vt.12HomingMotion`, `_._12HomingMotion -> _._12HomingMotion`,
  `__12HomingMotion -> __12HomingMotion`.
- Left as asm: `update__12HomingMotionl` (no draft).
