# src/seg2/forward_motion — ForwardMotion, the roll behaviour

## Summary
- Purpose: an `MotionState` (kind 0x3C) whose object rolls along the ground at the speed it
  got on start (key 0x32, along its direction): on the ground it stands on the ground's normal,
  unless that is steeper than 60 degrees (then it steps back by three times its last step, up
  to five times) or `unk70->unk98` has 0x2000; in the air it falls (-16).
- Data owned: `.rodata` update's literals (a pooled `(0, 0, 1)` first), `_vt.13ForwardMotion` (vtable, compiled).
- Types: `ForwardMotion` (`include/types/forward_motion.h`).
- Versions: identical.
- Built `-O3`: `update` in place, the rest in the tail in reverse source order.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__13ForwardMotionl` | vfunc4: rolls | vtable | matching | |
| `_._13ForwardMotion` | destructor | | matching | `_._13ForwardMotion` |
| `__13ForwardMotion` | constructor (kind 0x3C) | motion_state_factory | matching | `__13ForwardMotion` |
| `begin__13ForwardMotion` | vfunc3: sets off at key 0x32's speed | vtable | matching | |
