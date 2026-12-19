# src/seg2/rotating_motion — RotatingMotion, the spin behaviour

## Summary
- Purpose: an `MotionState` (kind 0x2B) that spins its object about the vertical: `angle`
  grows by `rate` radians a second (kept in [0, 2 pi)), and the start direction (`dir0`, taken
  on start) turned by it is the object's direction, at rest. The rate is key 0x33 in
  sixteenths of pi, else 2 pi; `setRotSpeed__14RotatingMotionf` sets it.
- Data owned: `.rodata` `_vt.14RotatingMotion` (vtable), then the literals of the constructor and the two
  virtuals (they follow the vtable: the `-O3` tail).
- Types: `RotatingMotion` (`include/types/rotating_motion.h`, `#pragma interface`).
- Versions: identical.
- Built `-O3`, whole: every function is in the tail, in reverse source order, so the literals follow the vtable.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._14RotatingMotion` | destructor | | matching (`.set` alias) | `_._14RotatingMotion` |
| `__14RotatingMotion` | constructor (kind 0x2B, rate 1) | motion_state_factory | matching | `__14RotatingMotion` |
| `update__14RotatingMotionl` | vfunc4: spins | vtable | matching | |
| `begin__14RotatingMotion` | vfunc3: takes the direction, reads the rate | vtable | matching | |
| `setRotSpeed__14RotatingMotionf` | sets the rate (not virtual) | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.14RotatingMotion -> _vt.14RotatingMotion`, `_._14RotatingMotion -> _._14RotatingMotion`,
  `__14RotatingMotion -> __14RotatingMotion`.
