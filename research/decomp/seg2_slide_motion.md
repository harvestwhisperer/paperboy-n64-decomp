# src/seg2/slide_motion — SlideMotion, the bounce behaviour

## Summary
- Purpose: an `MotionState` (kind 0x35) whose object falls (gravity 16) and bounces on the
  ground its probe finds: on the ground it loses the velocity into the ground (and, with flags
  bit 9, its direction's part along the normal) and 5% a frame; landing on ground with normal
  z > 0.45 sends key 0x88 (and 0x87 below -0.5 vertical speed). Each update it drives the
  player's effect `effect` (key 0x42) on the object (`ScriptedObject::findScriptEffect__14ScriptedObjectSc`, then
  `ParticleEffect::emit__14ParticleEffectlP5Vec3fl`). A zero frame time counts as 30 ms.
- Data owned: `.rodata` vfunc4's literals, `_vt.11SlideMotion` (vtable, compiled; vfunc3 is declared
  first so it is the key function while vfunc4 is parked).
- Types: `SlideMotion` (`include/types/slide_motion.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__11SlideMotionl` | vfunc4: falls and bounces | vtable | NON_MATCHING tier 2 (an extra saved float register) | |
| `begin__11SlideMotion` | vfunc3: clears the probe, reads key 0x42 | vtable | matching | |
| `_._11SlideMotion` | destructor | | matching (`.set` alias) | `_._11SlideMotion` |
| `__11SlideMotion` | constructor (kind 0x35) | motion_state_factory | matching (asm label) | `__11SlideMotion` |

## Reported to the coordinator
- Renames (auto): `_vt.11SlideMotion -> _vt.11SlideMotion`, `_._11SlideMotion -> _._11SlideMotion`,
  `__11SlideMotion -> __11SlideMotion`.
- New `src/seg2/world_collision.h` (worker G's TU) with `gWorldCollision` (the `WorldCollision` singleton).
- The draft calls `findScriptEffect__14ScriptedObjectSc` on `gPlayer` through a cast to `ScriptedObject*` until the
  player class derives from it (R3).
