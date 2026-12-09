# src/seg3/particle_effect_set — the `.emb` particle-effect set

## Summary
- Purpose: `ParticleEffectSet` (vtable `_vt.17ParticleEffectSet`), a `GolNameTable` of named emitter
  descriptions (`EmitterDesc`, emitter_desc) read from an `.emb` file (binary `GolBinParser` or
  text `EmbTextParser`), plus a pool of emitters (`ParticleEmitter`, particle_emitter) on particle systems
  and 100 slots (`EmitterSlot`). `startEffect__17ParticleEffectSetPCcP5Vec3fN22` starts a named effect on a free emitter, else
  takes the one whose description has the lowest priority (if below the new one's); an effect
  with duration -1 runs until stopped and is handed back as its slot (`endEffect__17ParticleEffectSetP11EmitterSlot` ends it,
  `stopEffect__17ParticleEffectSetP11EmitterSlot` stops it). The cinema player (cinema_scene) owns several sets and updates/draws
  them; cinema_particles starts and stops effects.
- Strings: `""` (asserts), ".emb" (`D_80129E10`, `D_80129E14`: compiled literals of `load`).
- Data owned: `.rodata` `D_80129E10` (strings), `D_80129E20` (local copy of the text parser's
  vtable), `_vt.17ParticleEffectSet` (this class's vtable), all compiled (`#pragma implementation`; the
  parser's copy comes first as its class is defined later); `.data` heap id `gParticleEffectSetHeapId` (setter
  `ParticleEffectSet_SetHeapId`, not among the seg3 loader's six; asm while the TU has stubs).
- Types: `include/types/particle_effect_set.h` (`ParticleEffectSet`); `EmbTextParser` added to
  `include/types/gol_text_parser.h` (a leaf of `GolTextParser` like the others there).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__17ParticleEffectSetUlP11N64PlatformP15GolRenderDeviceP12MaterialAnimPCcl` | loads: `count` emitters, the `.emb` descriptions, sets the particle systems up | F5C80 | matching (pass 8: with both vtables compiled, the parser's copy lands before this class's) | |
| `startEffect__17ParticleEffectSetPCcP5Vec3fN22` | starts a named effect (pos, forward, up optional); the slot for a looping one | FA220 | NON_MATCHING tier 2 | |
| `ParticleEffectSet_SetHeapId` | sets the heap id | none | matching | |
| `draw__17ParticleEffectSetP15GolRenderDevice` | draws the running emitters | F5C80 | matching | |
| `drawLate__17ParticleEffectSetP15GolRenderDevice` | the running emitters' empty `drawLate__15ParticleEmitterP15GolRenderDevice` | F5C80 | matching | |
| `update__17ParticleEffectSetl` | updates the running emitters | F5C80 | matching | |
| `stopAll__17ParticleEffectSet` | stops every running emitter | — | matching | |
| `endEffect__17ParticleEffectSetP11EmitterSlot` | ends a slot's effect, frees the slot | — | matching | |
| `stopEffect__17ParticleEffectSetP11EmitterSlot` | stops a slot's effect, frees the slot | FA220 | matching | |
| `hasEffect__17ParticleEffectSetPCc` | whether a description is named so | — | matching | |
| `getEmitter__17ParticleEffectSetUl` | emitter `index` | — | matching | |
| `clear__17ParticleEffectSet` | vfunc3: frees descriptions and emitters | vtable, destructor | matching | |
| `_._17ParticleEffectSet` | destructor | — | matching | |
| `__17ParticleEffectSet` | constructor | F5C80 | matching (asm label) | |
| `func_801357B0` | the compiler's local destructor of `EmbTextParser` | `D_80129E20` | matching (implicit; first in the inline tail because `gol_text_parser.h` is included after the four accessors) | `_._13EmbTextParser` (local) |
| `getHeapId__17ParticleEffectSet` | heap id getter (static) | — | matching | |
| `isLoaded__17ParticleEffectSet` | whether descriptions are loaded | — | matching | |
| `getEmitterCount__17ParticleEffectSet` | emitter count | — | matching | |
| `getEffectCount__17ParticleEffectSet` | description count | — | matching | |

TU-boundary evidence: the review's cut at `parse__11EmitterDescP12MaterialAnimP15GolRenderDeviceP13GolFileParserP12GolNameTable` holds; this TU ends with the inline
tail 801357B0..801357F4 (the parser's local destructor, then four one-line accessors).

## Reported to the coordinator
- Renames: `_._17ParticleEffectSet -> _._17ParticleEffectSet`, `__17ParticleEffectSet -> __17ParticleEffectSet`,
  `_vt.17ParticleEffectSet -> _vt.17ParticleEffectSet`, `D_80129E20 -> D_80129E20` (local copy),
  `func_801357B0 -> func_801357B0` (auto).
- Worker A's stand-in `include/types/particle_effect_set.h` (master) differs: `drawLate__17ParticleEffectSetP15GolRenderDevice` takes a
  `GolRenderDevice*` (same here), `load__17ParticleEffectSetUlP11N64PlatformP15GolRenderDeviceP12MaterialAnimPCcl(s32 mode, N64Platform*, GolRenderDevice*,
  MaterialAnim*, const char*, s32)`: the first argument is the emitter count (here `u32 count`).
