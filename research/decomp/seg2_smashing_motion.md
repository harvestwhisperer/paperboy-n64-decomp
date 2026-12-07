# src/seg2/smashing_motion — SmashingMotion, a behaviour with two probes

## Summary
- Purpose: an `MotionState` with two ground probes (world_collision's `GroundProbe` at 0xC and 0x78)
  whose update does nothing; its constructor keeps the base's kind (0x27). What uses the probes
  is not in this TU (open).
- Data owned: `.rodata` `_vt.14SmashingMotion` (vtable, compiled; junk after it is a `pad/` piece).
- Types: `SmashingMotion` (`include/types/smashing_motion.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._14SmashingMotion` | destructor | | matching (`.set` alias) | `_._14SmashingMotion` |
| `__14SmashingMotion` | constructor | motion_state_factory | matching (asm label) | `__14SmashingMotion` |
| `update__14SmashingMotionl` | vfunc4: nothing | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.14SmashingMotion -> _vt.14SmashingMotion`, `_._14SmashingMotion -> _._14SmashingMotion`,
  `__14SmashingMotion -> __14SmashingMotion`.
