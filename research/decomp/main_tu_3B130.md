# src/main/tu_3B130 — Unk_80003840, vertex array with position, UV and normal (paperboy-n64 `Wallaby`)

## Summary
- Purpose: like `Unk_80002B30` (`tu_2EEA0`) but the colour bytes hold a normal (s8 ·127, alpha
  0xFF): `vfunc2` parses `x y z u v nx ny nz`; colour accessors do nothing; `unk2 = 2`.
- Data owned: `.rodata` `""`, `vfunc2`'s floats, `_vt.12Unk_80003840`, deferred floats (all
  literals; junk after: `pad/main_800038D8`); `.data` `D_800740B0` (heap id for vertex arrays,
  -1; set by `Unk_80003978::func_8003B1B4`, used by every vertex-array TU), defined in C now that
  the TU is complete (junk after: `pad/main_800740B4`).
- Types: `Unk_80003840` in `include/types/unk_80003840.h` (implicit destructor).
- Versions: identical.
- Emission: as `tu_2EEA0` (only `vfunc2` ordinary).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8003A530` | `vfunc2`: parse | matching |
| `func_8003A7A4` | `vfunc13`: set colour (ignored) | matching |
| `func_8003A7AC` | `vfunc12`: set normal | matching |
| `func_8003A820` | `vfunc11`: set UV | matching |
| `func_8003A87C` | `vfunc10`: set position | matching |
| `func_8003A8CC` | `vfunc9`: get colour (nothing) | matching |
| `func_8003A8D4` | `vfunc8`: get normal | matching |
| `func_8003A938` | `vfunc7`: get UV | matching |
| `func_8003A990` | `vfunc6`: get position | matching |
| `func_8003A9E0` | `vfunc4`: free | matching |
| `func_8003AA18` | `vfunc3`: allocate | matching |
| `__12Unk_80003840` | constructor | matching |
| `_._12Unk_80003840` | implicit destructor | matching |
