# src/seg2/tu_EB720 — Unk_8012480C, a particle system

## Summary
- Purpose: `Unk_8012480C`, a particle system without a vtable: a pool of `Particle`s
  (`tu_ED9F0`; `new Particle[count]` from the heap `D_801295D0` selects), kept on a free list
  and an active list linked through `Particle::unk40`, with age/lifetime in `unk34`/`unk38` and a
  material in `unk3C`. `func_80123340` sets it up with a model from a factory object
  (`Unk_80123340`, slot 6 makes it, slot 19 releases it) and sizes the model
  (`GolModelBase::vfunc9(device, 1, verts, faces, commands, materials)`); `func_801234F4` ages
  and moves the particles under `accel` (expired ones go back to the free list; with flag 0x10
  an empty system resets itself); `func_80123654` steers them towards a point with a speed
  limit; `func_80124384` spawns one (positions are kept relative to the system's entity, scaled
  by 32); `func_801238E8` draws: if the camera is within the entity's radius it builds a
  camera-facing quad per particle (`func_80123C08`: four vertices, two triangles, size growing
  with age when flag 4 is set) into the model's vertex and index arrays, a material command per
  material change (`func_801241A4`) and a draw command per batch of up to 10 triangles
  (`func_8012409C`), double-buffering the vertices (`unk138`), then hands the embedded
  `GolModelEntity` to the device (`vfunc35`). `func_801244B4` and its two wrappers set the
  quad size, growth, radius and acceleration.
- Callers: `tu_E3450`, `tu_E27E0` (seg2), `tu_FCA00` (seg3), `tu_90C10` (constructor,
  destructor); `func_80124198` (the heap setter) is called by `tu_7FE0`.
- Strings: `""` (assert after a failed `new[]`).
- Data owned: `.rodata` `""` and the float literals of each function (0.03125, 1, -1, 0.001
  twice, 0.5, 0.01, 0.98, five copies of 32), then junk (`pad/seg2_800BD358`); `.data`
  `D_801295D0` (`-1`; still `extern` while six functions are asm).
- Types: `Unk_8012480C` and the factory interface `Unk_80123340` in
  `include/types/unk_8012480C.h`. Uses `GolModelBase`'s inline command-list writers
  (`func_80023D00`, `func_80023CAC`, `func_80023C2C`, `func_80023C0C`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80123340` | set up: model from the factory, particle array | `tu_E3450`, seg3 | NON_MATCHING tier 1 | |
| `func_801234F4` | age and move the particles | `tu_E27E0`, seg3, `func_801238E8` | NON_MATCHING tier 1 | |
| `func_80123654` | steer the particles towards a point | `tu_E27E0` | NON_MATCHING tier 2 | |
| `func_80123864` | take a free particle (or the oldest active one) | `func_80124384` | NON_MATCHING tier 1 | |
| `func_801238E8` | draw | `tu_E27E0`, seg3 | NON_MATCHING tier 2 | |
| `func_80123C08` | one particle's quad | `func_801238E8` | NON_MATCHING tier 1 | |
| `func_8012409C` | close a batch: draw command | | matching | |
| `func_80124198` | sets the heap id `D_801295D0` | `tu_7FE0` | matching | |
| `func_801241A4` | material change: table entry, colour, material command | `func_801238E8` | matching | |
| `func_80124260` | all particles to the free list | | matching | |
| `func_801242E8`, `func_80124348` | reset when running / stop (reset now or when empty) | seg3 | matching | |
| `func_80124384` | spawn a particle | `tu_E27E0`, seg3 | matching | |
| `func_801244B4`, `func_801245C4`, `func_80124614` | size, growth, radius, acceleration (and material / three words) | seg3, `tu_E27E0` | matching | |
| `func_80124660`, `func_8012474C` | release everything / clear the fields | destructor / constructor | matching | |
| `_._12Unk_8012480C`, `__12Unk_8012480C` | destructor, constructor | `tu_90C10`, seg3 | matching | |

## Open questions
- The six drafts differ in register choices and scheduling only; `func_801238E8`'s triple copy of
  `unk138` suggests a chained assignment.

## Reported to the coordinator
- `Particle` (`include/types/util/particle.h`): `unk34` is the age and `unk38` the lifetime
  (compared unsigned), `unk3C` a `GolMaterial*`, `unk40` the next `Particle*`. The TU writes them
  through `NEXT()`/`MATERIAL()` casts until the fields get those types.
- `GolModelBase::vfunc9()` → `vfunc9(GolRenderDevice* ctx, u16 type, s32 vertexCount,
  s32 faceCount, u32 commandCount, u32 materialCount)`, and `Unk_80002C58::vfunc9` the same
  (`func_80030510`'s parameters in `tu_2F750`; `func_80123340`'s call).
