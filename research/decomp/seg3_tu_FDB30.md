# src/seg3/tu_FDB30 — a particle-emitter description of an `.emb` file

## Summary
- Purpose: `Unk_80135CAC` (no vtable; named after its constructor), one named entry of an
  `.emb` set (tu_FD0A0): spawn velocities (`points`), acceleration, spawn interval and chance,
  priority, the particles' size, growth, radius and lifetime, the emitter's duration (-1:
  forever), and the particles' look: a frame of the set's `.maf` resources (`Unk_8012D0D0`,
  its word 0x8 is a 0x18-byte array) or a material by name (`GolRenderDevice::func_800264FC`).
  Emitters (tu_FCA00) run it.
- Strings: `""` (`__assert`). Data owned: `.rodata` (all compiled: `""`, the jump table,
  1000.0f, 256.0f, 1.0f; then linker padding `pad/seg3_80129F3C`); `.data` heap id
  `D_801481E0` (stays asm while the constructor/destructor are parked; no setter found).
- Types: `include/types/unk_80135CAC.h` (`Unk_80135CAC`, `Unk_80135CAC_Frame`).
- Versions: none.

Tokens of a description (after 0x27 and its name): 0x28 rate per second (stored as ms),
0x29 chance (x256), 0x2A acceleration, 0x2B `[n] { x y z ... }` spawn velocities, 0x2C/0x2D
width/height, 0x2E frame index, 0x2F particle lifetime, 0x30 duration, 0x31/0x32 growth,
0x33 radius, 0x34 material name, 0x35 priority.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80135800` | parses one description and adds it to the set's name table | FD0A0 `func_80134D70` | matching | |
| `func_80135B74` | copies the acceleration | FCA00 | matching | |
| `func_80135B90` | copies spawn velocity `index` | FCA00 | matching | |
| `func_80135BD0` | resets the fields (size 1, duration -1) | here | matching | |
| `func_80135C28` | frees the points and resets | destructor | matching | |
| `func_80135C68` | destructor | FD0A0 (`delete[]`) | parked: matches; needs `_._12Unk_80135CAC` | |
| `func_80135CAC` | constructor | FD0A0 (`new[]`) | parked: matches; needs `__12Unk_80135CAC` | |

## Open questions
- `D_801481E0` is never set (the seg3 loader's six setters skip it), so this heap id stays -1.

## Reported to the coordinator
- Renames: `func_80135C68 -> _._12Unk_80135CAC`, `func_80135CAC -> __12Unk_80135CAC` (auto).
- `Unk_8012D0D0` (W1's): words 0x0 and 0x4 are passed to the particle system with a frame, the
  word at 0x8 is an array of 0x18-byte frames (`Unk_80135CAC_Frame`).
