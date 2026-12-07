# src/seg3/particle_emitter — the particle emitter and the `.emb` set's slot

## Summary
- Purpose: `ParticleEmitter` (0x188 bytes, no vtable; named after its constructor), an emitter that
  runs an emitter description (`EmitterDesc`, emitter_desc) on an embedded particle system
  (seg2's `ParticleSystem`, gol_entity_group): every `interval` ms, if a byte of the random table
  (`gRandTable`) is at least the description's `chance`, it spawns a particle at `pos` with a
  random spawn velocity turned by `basis` plus `vel`; it ends after the description's
  `duration`. Also `EmitterSlot` (8 bytes), the `.emb` set's slot that holds a running
  emitter (`flags` bit 0: in use).
- Strings: none. Data owned: `.rodata` 1000.0f, 1.0f (compiled), then linker padding
  `pad/seg3_80129E08`.
- Types: `include/types/particle_emitter.h` (`ParticleEmitter`, `EmitterSlot`).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `orient__15ParticleEmitterP5Vec3fT1` | orients the emitter: forward, side, up from two vectors | FD0A0 | matching | |
| `start__15ParticleEmitterP11EmitterDesc` | starts a description: particle look, acceleration, timers | FD0A0 | matching | |
| `update__15ParticleEmitterl` | update(dt): duration, spawns, moves the particles | FD0A0 | NON_MATCHING tier 1 (one register) | |
| `draw__15ParticleEmitterP15GolRenderDevice` | draws the particles | FD0A0 | matching | |
| `drawLate__15ParticleEmitterP15GolRenderDevice` | empty (gets the device) | FD0A0 | matching | |
| `finish__15ParticleEmitter` | ends: the particles finish (`stop__14ParticleSystem`), unlinks | FD0A0 | matching | |
| `kill__15ParticleEmitter` | stops at once (`reset__14ParticleSystem`), unlinks | FD0A0 | matching | |
| `setVelocity__15ParticleEmitterP5Vec3f` | sets `vel` from a per-second vector (x1000) | — | matching | |
| `getPosition__15ParticleEmitterP5Vec3f` | gets `pos` | — | matching | |
| `setPosition__15ParticleEmitterP5Vec3f` | sets `pos` | FD0A0, FA220 | matching | |
| `getBasis__15ParticleEmitterP5Mat3f` | gets `basis` | — | matching | |
| `setup__15ParticleEmitterP11N64PlatformP15GolRenderDevice` | sets the particle system up (12, 16 particles) on the platform | FD0A0 | matching | |
| `reset__15ParticleEmitter` | resets (identity basis) | constructor | matching | |
| `release__15ParticleEmitter` | resets (calls the above) | destructor | matching | |
| `_._15ParticleEmitter` | destructor | FD0A0 (`delete[]`) | parked: matches; needs `_._15ParticleEmitter` | |
| `__15ParticleEmitter` | constructor | FD0A0 (`new[]`) | matching (asm label) | |
| `_._11EmitterSlot` | slot destructor | FD0A0 | parked: matches; needs `_._11EmitterSlot` | |
| `__11EmitterSlot` | slot constructor | FD0A0 | matching (asm label) | |

TU boundary: 80134D30/80134D5C (the slot's constructor and destructor) end this TU's `.text`;
the slot class is used only by particle_effect_set, but nothing marks a cut before them.

## Reported to the coordinator
- Renames: `_._15ParticleEmitter -> _._15ParticleEmitter`, `__15ParticleEmitter -> __15ParticleEmitter`,
  `_._11EmitterSlot -> _._11EmitterSlot`, `__11EmitterSlot -> __11EmitterSlot` (auto).
- `ParticleSystem::init__14ParticleSystemP12Unk_80123340llUl(Unk_80123340* factory, s32 arg2, ...)`: the caller passes the
  platform (`N64Platform*`, as cinema_scene and effect_database do) and a `GolRenderDevice*` for arg2
  (its body casts it so); `setShapeAndColors__14ParticleSystemlllfffffP5Vec3f(s32 c4, ...)`: c4 is a frame pointer
  (`EmitterDesc_Frame*`).
