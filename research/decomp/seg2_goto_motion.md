# src/seg2/goto_motion — GotoMotion, the run-away behaviour

## Summary
- Purpose: an `MotionState` (kind 0x36) that moves its object straight away from `from` (a
  `GolWorldEntity`, set by vfunc2) at `speed` (set by `setSpeed__10GotoMotionf`), facing away from it; a
  ground probe (0x14) follows the object (its result is not used here).
- Data owned: `.rodata` the literal 0.001, `_vt.10GotoMotion` (vtable, compiled). The `.data` word
  `gCollisionManager` the atlas gave this TU is collision_manager's (moved there: the effect system's pointer,
  defined in collision_manager.cpp).
- Types: `GotoMotion` (`include/types/goto_motion.h`).
- Versions: identical.
- Built `-O3`, whole: `update` in place, the rest in the tail in reverse source order (the constructor after the destructor).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__10GotoMotionl` | vfunc4: runs away | vtable | matching (static inline `vec3_sub`, `vec3_add`) | |
| `_._10GotoMotion` | destructor | | matching (`.set` alias) | `_._10GotoMotion` |
| `__10GotoMotion` | constructor (kind 0x36) | motion_state_factory | matching (asm label) | `__10GotoMotion` |
| `begin__10GotoMotion` | vfunc3: clears the probe | vtable | matching | |
| `setParam__10GotoMotionG15MotionState_Arg` | vfunc2: sets `from` | vtable | matching | |
| `setSpeed__10GotoMotionf` | sets `speed` | motion_state_factory? | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.10GotoMotion -> _vt.10GotoMotion`, `_._10GotoMotion -> _._10GotoMotion`,
  `__10GotoMotion -> __10GotoMotion`.
- `gCollisionManager`: `tu` column moved from goto_motion to collision_manager (its writer; defined there now).
