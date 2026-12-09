# src/seg3/cinema_particles — the particle-effect scene element

## Summary
- Purpose: `CinemaParticles` (vtable `_vt.15CinemaParticles`), a subclass of the scene-element base
  `CinemaElement`: starting it starts the named effect of one of the scene's `.emb` sets
  (`ParticleEffectSet`, particle_effect_set) on a free emitter slot, at a position and orientation given in the
  file, taken from the attached object or the event, or following a joint of the jointed model
  (the scene's update, `update__15CinemaParticlesl`, moves the emitter with the joint). Stopping it frees
  the slot.
- Strings: none. Data owned: the token switch's jump table (compiled), the vtable (compiled,
  `#pragma implementation`: `begin` and the functions after it are an inline tail in reverse
  order of definition, so the vtable comes before `begin`'s 1.0f as in the ROM), then linker junk
  (`pad/seg3_80129C0C`).
- Types: `include/types/cinema_particles.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `parseParticles__15CinemaParticlesP13GolFileParserP11CinemaScene` | parses the `{ }` block: 0x3D effect (set index, name), 0x39 position, 0x3E axes, 0x3A flag 4, 0x3B joint, else the base's tokens | F5C80 | matching | |
| `update__15CinemaParticlesl` | update: keeps a running effect on its joint | F5C80 | matching | |
| `stop__15CinemaParticles` | vfunc7: frees the slot | vtable | matching | |
| `startEffect__15CinemaParticles` | starts the effect (`ParticleEffectSet::startEffect__17ParticleEffectSetPCcP5Vec3fN22`) | here | matching | |
| `attachJointed__15CinemaParticlesP14GolModelEntity` | vfunc6: takes the jointed model if it has none, starts | vtable | matching | |
| `attachEntity__15CinemaParticlesP14GolWorldEntity` | vfunc4: takes the object if it has none, starts | vtable | matching | |
| `startAt__15CinemaParticlesP5Vec3fN21` | vfunc3(pos, forward, up): places and starts the effect | vtable | matching | |
| `begin__15CinemaParticles` | vfunc2: vfunc3 at the origin, facing x, z up | vtable | matching | |
| `resetParticles__15CinemaParticles` | clears the fields and the base's | — | matching | |
| `initParticles__15CinemaParticles` | clears the fields | constructor | matching | |
| `__15CinemaParticles` | constructor | F5C80 | matching (asm label) | |
| `_._15CinemaParticles` | the compiler's implicit destructor | vtable | matching (the implicit destructor, last in the inline tail; pass 8) | |

The emitter updates in `update__15CinemaParticlesl` go through two `static inline` helpers that test the
slot's emitter: written in place, jump threading skips the second test the ROM keeps.

## Reported to the coordinator
- Renames: `__15CinemaParticles -> __15CinemaParticles`, `_._15CinemaParticles -> _._15CinemaParticles`,
  `_vt.15CinemaParticles -> _vt.15CinemaParticles` (auto).
