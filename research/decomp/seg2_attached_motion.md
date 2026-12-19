# src/seg2/attached_motion — AttachedMotion, the follow-the-leader behaviour

## Summary
- Purpose: an `MotionState` (kind 0x29) whose object copies its leader (`obj->leader`, 0x8C of
  `GameObject`) each update: position, orientation, state byte 0xD4 (through
  `enterBehavior__14ScriptedObjectSc` when it changes), 0x144 and its animation speed.
- Data owned: `.rodata` `_vt.14AttachedMotion` (vtable, compiled).
- Types: `AttachedMotion` (`include/types/attached_motion.h`).
- Versions: identical.
- Built `-O3`: `update` in place, then the tail in reverse source order.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__14AttachedMotionl` | vfunc4: copies the leader | vtable | matching (the leader's animation speed is read into a local first) | |
| `_._14AttachedMotion` | destructor | | matching | `_._14AttachedMotion` |
| `__14AttachedMotion` | constructor | motion_state_factory | matching | `__14AttachedMotion` |
| `begin__14AttachedMotion` | vfunc3: velocity 0 along its direction | vtable | matching | |
| `setParam__14AttachedMotionG15MotionState_Arg` | vfunc2: stores its argument (unused) | vtable | matching | |
