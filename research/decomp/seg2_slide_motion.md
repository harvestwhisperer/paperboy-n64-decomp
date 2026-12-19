# src/seg2/slide_motion — SlideMotion, the bounce behaviour

## Summary
- Purpose: an `MotionState` (kind 0x35) whose object falls (gravity 16) and bounces on the
  ground its probe finds: on the ground it loses the velocity into the ground (and, with flags
  bit 9, its direction's part along the normal) and 5% a frame; landing on ground with normal
  z > 0.45 sends key 0x88 (and 0x87 below -0.5 vertical speed). Each update it drives the
  player's effect `effect` (key 0x42) on the object (`ScriptedObject::findScriptEffect__14ScriptedObjectSc`, then
  `ParticleEffect::emit__14ParticleEffectP10GameObjectP5Vec3fl`). A zero frame time counts as 30 ms.
- Data owned: `.rodata` vfunc4's literals, `_vt.11SlideMotion` (vtable, compiled).
- Types: `SlideMotion` (`include/types/slide_motion.h`).
- Versions: identical.
- Built `-O3`: `update` in place; `begin` stands before the destructor, so the source has the constructor, the
  destructor, then `begin`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__11SlideMotionl` | vfunc4: falls and bounces | vtable | matching | |
| `begin__11SlideMotion` | vfunc3: clears the probe, reads key 0x42 | vtable | matching | |
| `_._11SlideMotion` | destructor | | matching | `_._11SlideMotion` |
| `__11SlideMotion` | constructor (kind 0x35) | motion_state_factory | matching | `__11SlideMotion` |
