# src/seg2/return_home_motion — ReturnHomeMotion, the go-home behaviour

## Summary
- Purpose: an `MotionState` (kind 0x37) that on start puts its object back at its home
  position and orientation (`GameObject` 0xA4/0xB0/0xBC), at rest; its update does nothing.
- Data owned: `.rodata` `_vt.16ReturnHomeMotion` (vtable, compiled; junk after it is a `pad/` piece).
- Types: `ReturnHomeMotion` (`include/types/return_home_motion.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._16ReturnHomeMotion` | destructor | | matching (`.set` alias) | `_._16ReturnHomeMotion` |
| `__16ReturnHomeMotion` | constructor (kind 0x37) | motion_state_factory | matching (asm label) | `__16ReturnHomeMotion` |
| `update__16ReturnHomeMotionl` | vfunc4: nothing | vtable | matching | |
| `begin__16ReturnHomeMotion` | vfunc3: back home, at rest | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.16ReturnHomeMotion -> _vt.16ReturnHomeMotion`, `_._16ReturnHomeMotion -> _._16ReturnHomeMotion`,
  `__16ReturnHomeMotion -> __16ReturnHomeMotion`.
- Borrowed `GameObject` (R1): fields 0xA4 `homePos`, 0xB0 `homeDir`, 0xBC `homeUp` (Vec3f).
