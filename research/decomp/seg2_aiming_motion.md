# src/seg2/aiming_motion — AimingMotion, the face-the-target behaviour

## Summary
- Purpose: an `MotionState` (kind 0x2C) that turns its object toward `target` (a
  `GolWorldEntity`, set by vfunc2) each update, clamping the vertical part of the direction to
  ±0.5 (horizontal part rescaled to 0.75); vfunc3 stops the object where it faces.
- Data owned: `.rodata` four float literals, `_vt.12AimingMotion` (vtable, compiled; junk after it is a
  `pad/` piece).
- Types: `AimingMotion` (`include/types/aiming_motion.h`).
- Versions: identical.
- Built `-O3`, whole: `update` in place, the rest in the tail in reverse source order (the constructor after the destructor).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__12AimingMotionl` | vfunc4: faces the target | vtable | matching (static inline `vec3_sub`, `vec2_scale`, `flatten`) | |
| `_._12AimingMotion` | destructor | | matching (`.set` alias) | `_._12AimingMotion` |
| `__12AimingMotion` | constructor | motion_state_factory | matching (asm label) | `__12AimingMotion` |
| `begin__12AimingMotion` | vfunc3: velocity 0 along its direction | vtable | matching | |
| `setParam__12AimingMotionG15MotionState_Arg` | vfunc2: sets the target | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12AimingMotion -> _vt.12AimingMotion`, `_._12AimingMotion -> _._12AimingMotion`,
  `__12AimingMotion -> __12AimingMotion`.
