# src/seg2/rising_motion — RisingMotion, the rise behaviour

## Summary
- Purpose: an `MotionState` (kind 0x3B) that raises its object's target (the object itself if
  it has none) by `speed` (key 0x32, read on start) per second.
- Data owned: `.rodata` `_vt.12RisingMotion` (vtable), then the literal 0.001 (after the vtable: the two
  virtuals are the `-O3` tail).
- Types: `RisingMotion` (`include/types/rising_motion.h`, `#pragma interface`).
- Versions: identical.
- Built `-O3`, whole: every function is in the tail, in reverse source order, so the literal follows the vtable.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12RisingMotion` | destructor | | matching (`.set` alias) | `_._12RisingMotion` |
| `__12RisingMotion` | constructor (kind 0x3B) | motion_state_factory | matching (asm label) | `__12RisingMotion` |
| `update__12RisingMotionl` | vfunc4: raises the target | vtable | matching | |
| `begin__12RisingMotion` | vfunc3: speed = key 0x32 | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12RisingMotion -> _vt.12RisingMotion`, `_._12RisingMotion -> _._12RisingMotion`,
  `__12RisingMotion -> __12RisingMotion`.
