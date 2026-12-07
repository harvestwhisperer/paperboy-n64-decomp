# src/seg2/particle_system — ParticleSystem, a particle system

## Summary
- Purpose: `ParticleSystem`, a particle system without a vtable: a pool of `Particle`s
  (`particle`; `new Particle[count]` from the heap `gParticleSystemHeapId` selects), kept on a free list
  and an active list linked through `Particle::unk40`, with age/lifetime in `unk34`/`unk38` and a
  material in `unk3C`. `init__14ParticleSystemP12Unk_80123340llUl` sets it up with a model from a factory object
  (`Unk_80123340`, slot 6 makes it, slot 19 releases it) and sizes the model
  (`GolModelBase::vfunc9(device, 1, verts, faces, commands, materials)`); `update__14ParticleSysteml` ages
  and moves the particles under `accel` (expired ones go back to the free list; with flag 0x10
  an empty system resets itself); `steerTowards__14ParticleSystemlffP5Vec3f` steers them towards a point with a speed
  limit; `spawn__14ParticleSystemP5Vec3fT1Ul` spawns one (positions are kept relative to the system's entity, scaled
  by 32); `draw__14ParticleSystemP15GolRenderDevice` draws: if the camera is within the entity's radius it builds a
  camera-facing quad per particle (`buildQuad__14ParticleSystemP8Particle`: four vertices, two triangles, size growing
  with age when flag 4 is set) into the model's vertex and index arrays, a material command per
  material change (`emitMaterial__14ParticleSystemP11GolMaterial`) and a draw command per batch of up to 10 triangles
  (`flushBatch__14ParticleSystem`), double-buffering the vertices (`unk138`), then hands the embedded
  `GolModelEntity` to the device (`vfunc35`). `setShape__14ParticleSystemfffffP5Vec3f` and its two wrappers set the
  quad size, growth, radius and acceleration.
- Callers: `effect_database`, `particle_effect` (seg2), `particle_emitter` (seg3), `track_obj_manager` (constructor,
  destructor); `ParticleSystem_SetHeapId` (the heap setter) is called by `pak_note_name`.
- Strings: `""` (assert after a failed `new[]`).
- Data owned: `.rodata` `""` and the float literals of each function (0.03125, 1, -1, 0.001
  twice, 0.5, 0.01, 0.98, five copies of 32), then junk (`pad/seg2_800BD358`); `.data`
  `gParticleSystemHeapId` (`-1`; still `extern` while six functions are asm).
- Types: `ParticleSystem` and the factory interface `Unk_80123340` in
  `include/types/particle_system.h`. Uses `GolModelBase`'s inline command-list writers
  (`writeTriangleCmd__12GolModelBasellll`, `writeStripCmd__12GolModelBaselll`, `writeMaterialCmd__12GolModelBasell`, `writeEndCmd__12GolModelBasel`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `init__14ParticleSystemP12Unk_80123340llUl` | set up: model from the factory, particle array | `effect_database`, seg3 | NON_MATCHING tier 1 | |
| `update__14ParticleSysteml` | age and move the particles | `particle_effect`, seg3, `draw__14ParticleSystemP15GolRenderDevice` | NON_MATCHING tier 1 | |
| `steerTowards__14ParticleSystemlffP5Vec3f` | steer the particles towards a point | `particle_effect` | NON_MATCHING tier 2 | |
| `takeParticle__14ParticleSystem` | take a free particle (or the oldest active one) | `spawn__14ParticleSystemP5Vec3fT1Ul` | NON_MATCHING tier 1 | |
| `draw__14ParticleSystemP15GolRenderDevice` | draw | `particle_effect`, seg3 | NON_MATCHING tier 2 | |
| `buildQuad__14ParticleSystemP8Particle` | one particle's quad | `draw__14ParticleSystemP15GolRenderDevice` | NON_MATCHING tier 1 | |
| `flushBatch__14ParticleSystem` | close a batch: draw command | | matching | |
| `ParticleSystem_SetHeapId` | sets the heap id `gParticleSystemHeapId` | `pak_note_name` | matching | |
| `emitMaterial__14ParticleSystemP11GolMaterial` | material change: table entry, colour, material command | `draw__14ParticleSystemP15GolRenderDevice` | matching | |
| `freeAll__14ParticleSystem` | all particles to the free list | | matching | |
| `reset__14ParticleSystem`, `stop__14ParticleSystem` | reset when running / stop (reset now or when empty) | seg3 | matching | |
| `spawn__14ParticleSystemP5Vec3fT1Ul` | spawn a particle | `particle_effect`, seg3 | matching | |
| `setShape__14ParticleSystemfffffP5Vec3f`, `setShapeAndMaterial__14ParticleSystemP11GolMaterialfffffP5Vec3f`, `setShapeAndColors__14ParticleSystemlllfffffP5Vec3f` | size, growth, radius, acceleration (and material / three words) | seg3, `particle_effect` | matching | |
| `release__14ParticleSystem`, `clearFields__14ParticleSystem` | release everything / clear the fields | destructor / constructor | matching | |
| `_._14ParticleSystem`, `__14ParticleSystem` | destructor, constructor | `track_obj_manager`, seg3 | matching | |

## Open questions
- The six drafts differ in register choices and scheduling only; `draw__14ParticleSystemP15GolRenderDevice`'s triple copy of
  `unk138` suggests a chained assignment.

## Reported to the coordinator
- `Particle` (`include/types/util/particle.h`): `unk34` is the age and `unk38` the lifetime
  (compared unsigned), `unk3C` a `GolMaterial*`, `unk40` the next `Particle*`. The TU writes them
  through `NEXT()`/`MATERIAL()` casts until the fields get those types.
- `GolModelBase::vfunc9()` → `vfunc9(GolRenderDevice* ctx, u16 type, s32 vertexCount,
  s32 faceCount, u32 commandCount, u32 materialCount)`, and `N64Model::vfunc9` the same
  (`create__8N64ModelP15GolRenderDeviceUsllUlUl`'s parameters in `n64_model`; `init__14ParticleSystemP12Unk_80123340llUl`'s call).
