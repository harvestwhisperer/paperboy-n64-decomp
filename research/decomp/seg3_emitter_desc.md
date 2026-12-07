# src/seg3/emitter_desc — a particle-emitter description of an `.emb` file

## Summary
- Purpose: `EmitterDesc` (no vtable; named after its constructor), one named entry of an
  `.emb` set (particle_effect_set): spawn velocities (`points`), acceleration, spawn interval and chance,
  priority, the particles' size, growth, radius and lifetime, the emitter's duration (-1:
  forever), and the particles' look: a frame of the set's `.maf` resources (`MaterialAnim`,
  its word 0x8 is a 0x18-byte array) or a material by name (`GolRenderDevice::findMaterial__15GolRenderDevicePCc`).
  Emitters (particle_emitter) run it.
- Strings: `""` (`__assert`). Data owned: `.rodata` (all compiled: `""`, the jump table,
  1000.0f, 256.0f, 1.0f; then linker padding `pad/seg3_80129F3C`); `.data` heap id
  `gEmitterDescHeapId` (stays asm while the constructor/destructor are parked; no setter found).
- Types: `include/types/emitter_desc.h` (`EmitterDesc`, `EmitterDesc_Frame`).
- Versions: none.

Tokens of a description (after 0x27 and its name): 0x28 rate per second (stored as ms),
0x29 chance (x256), 0x2A acceleration, 0x2B `[n] { x y z ... }` spawn velocities, 0x2C/0x2D
width/height, 0x2E frame index, 0x2F particle lifetime, 0x30 duration, 0x31/0x32 growth,
0x33 radius, 0x34 material name, 0x35 priority.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `parse__11EmitterDescP12MaterialAnimP15GolRenderDeviceP13GolFileParserP12GolNameTable` | parses one description and adds it to the set's name table | FD0A0 `load__17ParticleEffectSetUlP11N64PlatformP15GolRenderDeviceP12MaterialAnimPCcl` | matching | |
| `getAccel__11EmitterDescP5Vec3f` | copies the acceleration | FCA00 | matching | |
| `getSpawnVelocity__11EmitterDescP5Vec3fUl` | copies spawn velocity `index` | FCA00 | matching | |
| `reset__11EmitterDesc` | resets the fields (size 1, duration -1) | here | matching | |
| `release__11EmitterDesc` | frees the points and resets | destructor | matching | |
| `_._11EmitterDesc` | destructor | FD0A0 (`delete[]`) | parked: matches; needs `_._11EmitterDesc` | |
| `__11EmitterDesc` | constructor | FD0A0 (`new[]`) | matching (asm label) | |

## Open questions
- `gEmitterDescHeapId` is never set (the seg3 loader's six setters skip it), so this heap id stays -1.

## Reported to the coordinator
- Renames: `_._11EmitterDesc -> _._11EmitterDesc`, `__11EmitterDesc -> __11EmitterDesc` (auto).
- `MaterialAnim` (W1's): words 0x0 and 0x4 are passed to the particle system with a frame, the
  word at 0x8 is an array of 0x18-byte frames (`EmitterDesc_Frame`).
