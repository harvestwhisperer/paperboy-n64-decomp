# src/seg2/animation_motion — AnimationMotion, a behaviour with a ground probe

## Summary
- Purpose: an `MotionState` (kind 0x28) with a ground probe (0xC) and a start velocity at
  0x78 (vfunc3: along the object's direction at key 0x32's speed, or from the object's model
  data when `obj->world->obj->animEntity` has some: `0x8C`, flags `0x68 & 0x20000`, `0xB4` /
  `0x98`); its update (0x7A8 bytes) is still asm.
- Data owned: `.rodata` `sAnimationMotionUp` and the asm functions' literals, `_vt.15AnimationMotion` (vtable, compiled with
  vfunc3, the key function).
- Types: `AnimationMotion` (`include/types/animation_motion.h`): 0x78 `velocity`, 0x84 `speed`, 0x88 `fall` (pass 8). `sAnimationMotionUp` is declared in `src/seg2/animation_motion.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__15AnimationMotionl` | vfunc4: falls (gravity -16/s in `fall`) and follows the ground probe: on ground within 60 degrees of the vertical it moves along its animation's velocity turned to the world, facing flattened onto the ground; steeper, it slides down the slope; objects with bit 9 of their flags (`keepsSoundVolume__10GameObject`, a doubtful name) stop at walls (three rays) | vtable | NON_MATCHING tier 2 (pass 8) | |
| `begin__15AnimationMotion` | vfunc3: the start velocity (the current animation's, turned to the world and scaled by the model's scale and rate * 30; else the facing at key 0x32's speed) | vtable | matching (pass 8; the vtable is compiled with it) | |
| `_._15AnimationMotion` | destructor | | matching (`.set` alias) | `_._15AnimationMotion` |
| `__15AnimationMotion` | constructor (kind 0x28) | motion_state_factory | matching (asm label) | `__15AnimationMotion` |

## Reported to the coordinator
- Renames (auto): `_vt.15AnimationMotion -> _vt.15AnimationMotion`, `_._15AnimationMotion -> _._15AnimationMotion`,
  `__15AnimationMotion -> __15AnimationMotion`.
- Left as asm: `update__15AnimationMotionl`, `begin__15AnimationMotion` (no drafts).
