# src/seg2/attached_motion — AttachedMotion, the follow-the-leader behaviour

## Summary
- Purpose: an `MotionState` (kind 0x29) whose object copies its leader (`obj->leader`, 0x8C of
  `GameObject`) each update: position, orientation, state byte 0xD4 (through
  `enterBehavior__14ScriptedObjectSc` when it changes), 0x144 and its animation speed.
- Data owned: `.rodata` `_vt.14AttachedMotion` (vtable, compiled; vfunc2 is declared first so it is the
  key function while vfunc4 is parked).
- Types: `AttachedMotion` (`include/types/attached_motion.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__14AttachedMotionl` | vfunc4: copies the leader | vtable | NON_MATCHING tier 1: the last copy's pointer chains load in the other order | |
| `_._14AttachedMotion` | destructor | | matching (`.set` alias) | `_._14AttachedMotion` |
| `__14AttachedMotion` | constructor | motion_state_factory | matching (asm label) | `__14AttachedMotion` |
| `begin__14AttachedMotion` | vfunc3: velocity 0 along its direction | vtable | matching | |
| `setParam__14AttachedMotionG15MotionState_Arg` | vfunc2: stores its argument (unused) | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.14AttachedMotion -> _vt.14AttachedMotion`, `_._14AttachedMotion -> _._14AttachedMotion`,
  `__14AttachedMotion -> __14AttachedMotion`.
