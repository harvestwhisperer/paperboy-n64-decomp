# src/seg2/animation_motion — AnimationMotion, a behaviour with a ground probe

## Summary
- Purpose: an `MotionState` (kind 0x28) with a ground probe (0xC) that walks its object at its animation's speed.
- Data owned: `.rodata` update's literals (a pooled `(0, 0, 1)` first), `_vt.15AnimationMotion` (vtable, compiled).
- Types: `AnimationMotion` (`include/types/animation_motion.h`): 0x78 `velocity`, 0x84 `speed`, 0x88 `fall`.
- Versions: identical.
- Built `-O3`: `update` and `begin` in place (both over the limit), destructor and constructor in the tail.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__15AnimationMotionl` | vfunc4: falls (gravity -16/s in `fall`) and follows the ground probe: on ground within 60 degrees of the vertical it moves along its animation's velocity turned to the world, facing flattened onto the ground; steeper, it slides down the slope; objects with bit 9 of their flags (`keepsSoundVolume__10GameObject`, a doubtful name) stop at walls (three rays) | vtable | matching | |
| `begin__15AnimationMotion` | vfunc3: the start velocity (the current animation's, turned to the world and scaled by the model's scale and rate * 30; else the facing at key 0x32's speed) | vtable | matching | |
| `_._15AnimationMotion` | destructor | | matching | `_._15AnimationMotion` |
| `__15AnimationMotion` | constructor (kind 0x28) | motion_state_factory | matching | `__15AnimationMotion` |
