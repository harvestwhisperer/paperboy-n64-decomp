# src/seg2/flying_motion — FlyingMotion, the idle behaviour

## Summary
- Purpose: an `MotionState` (kind 0x38) whose update does nothing.
- Data owned: `.rodata` `_vt.12FlyingMotion` (vtable, compiled; junk after it is `pad/seg2_800BB618`).
- Types: `FlyingMotion` (`include/types/flying_motion.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12FlyingMotion` | destructor | | matching (`.set` alias) | `_._12FlyingMotion` |
| `__12FlyingMotion` | constructor (kind 0x38) | motion_state_factory | matching (asm label) | `__12FlyingMotion` |
| `update__12FlyingMotionl` | vfunc4: nothing | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12FlyingMotion -> _vt.12FlyingMotion`, `_._12FlyingMotion -> _._12FlyingMotion`,
  `__12FlyingMotion -> __12FlyingMotion`.
