# src/main/tu_3B720 — Unk_800038F0, vertex array with a float normal array (paperboy-n64 `Currawong`)

## Summary
- Purpose: subclass of `Unk_80002B30` (`tu_2EEA0`) that adds a `Vec3f` array at 0x18 for
  normals: `vfunc2` parses `x y z u v nx ny nz` (colour white), `vfunc5` drops the normals,
  `vfunc8`/`vfunc12` get/set them; `unk2` is 3 with normals, 1 without.
- Data owned: `.rodata` `vfunc2`'s floats, `""`, `_vt.12Unk_800038F0` (literals; all functions
  are ordinary definitions).
- Types: `Unk_800038F0` in `include/types/unk_800038F0.h` (implicit destructor).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8003AB20` | `vfunc2`: parse | matching |
| `func_8003AD6C` | `vfunc5`: free the normals | matching |
| `func_8003ADAC` | `vfunc12`: set normal | matching |
| `func_8003ADDC` | `vfunc8`: get normal | matching |
| `func_8003AE0C` | `vfunc4`: free | matching |
| `func_8003AE64` | `vfunc3`: allocate (clears only the first word of each array) | matching |
| `__12Unk_800038F0` | constructor | matching |
| `_._12Unk_800038F0` | implicit destructor | matching |

## Open questions
- `vfunc3` clears 4 bytes of each new array, not the whole array: a bug or deliberate (also in
  paperboy-n64).
