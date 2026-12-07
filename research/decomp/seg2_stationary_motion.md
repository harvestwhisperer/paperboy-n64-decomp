# src/seg2/stationary_motion — StationaryMotion, the stop behaviour

## Summary
- Purpose: an `MotionState` (kind 0x2A) that stops its object every update; on start it also
  stands it upright, keeping its heading, when bit 16 of its flags is set (read as the high
  halfword of `GameObject::flags`: the ROM's `lhu 0x94; andi 1`).
- Data owned: `.rodata` the function-static `{0, 0, 1}` (`sStationaryMotionUp`), `_vt.16StationaryMotion` (vtable,
  compiled; junk after it is a `pad/` piece).
- Types: `StationaryMotion` (`include/types/stationary_motion.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `begin__16StationaryMotion` | vfunc3: stops, stands upright | vtable | matching | |
| `_._16StationaryMotion` | destructor | | matching (`.set` alias) | `_._16StationaryMotion` |
| `__16StationaryMotion` | constructor (kind 0x2A) | motion_state_factory | matching (asm label) | `__16StationaryMotion` |
| `update__16StationaryMotionl` | vfunc4: stops | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.16StationaryMotion -> _vt.16StationaryMotion`, `_._16StationaryMotion -> _._16StationaryMotion`,
  `__16StationaryMotion -> __16StationaryMotion`.
- Borrowed `GameObject` (R1): `flags` at 0x94 shares a union with `u16 flagsHi`.
