# src/seg2/flee_motion — FleeMotion, the flee behaviour

## Summary
- Purpose: chase_motion's steering behaviour with kind 0x31 (steers away from the target). No
  virtuals of its own: its constructor and destructor store `ChaseMotion`'s vtable.
- Types: `FleeMotion` (`include/types/flee_motion.h`).
- Versions: identical.
- Built `-O3`, whole: both functions are the tail (the constructor after the destructor).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._10FleeMotion` | destructor | | matching (`.set` alias) | `_._10FleeMotion` |
| `__10FleeMotion` | constructor (kind 0x31) | motion_state_factory | matching (asm label) | `__10FleeMotion` |

## Reported to the coordinator
- Renames (auto): `_._10FleeMotion -> _._10FleeMotion`, `__10FleeMotion -> __10FleeMotion`.
