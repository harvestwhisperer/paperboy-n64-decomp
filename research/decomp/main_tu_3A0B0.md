# src/main/tu_3A0B0 — Unk_80003460, vertex array with position and UV (paperboy-n64 `Wombat`)

## Summary
- Purpose: like `Unk_80002B30` (`tu_2EEA0`) but the file holds no colours: `vfunc2` parses
  `x y z u v` and sets the colour to white; `unk2 = 1`.
- Data owned: `.rodata` `""`, `vfunc2`'s floats, `_vt.12Unk_80003460`, the deferred functions'
  floats (all literals).
- Types: `Unk_80003460` in `include/types/unk_80003460.h` (implicit destructor).
- Versions: identical.
- Emission: as `tu_2EEA0` (only `vfunc2` ordinary).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800394B0` | `vfunc2`: parse | matching |
| `func_800396F0` | `vfunc13`: set colour | matching |
| `func_80039738` | `vfunc12`: set normal (ignored) | matching |
| `func_80039740` | `vfunc11`: set UV | matching |
| `func_8003979C` | `vfunc10`: set position | matching |
| `func_800397EC` | `vfunc9`: get colour | matching |
| `func_80039834` | `vfunc8`: get normal (zero) | matching |
| `func_80039844` | `vfunc7`: get UV | matching |
| `func_8003989C` | `vfunc6`: get position | matching |
| `func_800398EC` | `vfunc3`: allocate | matching |
| `func_8003998C` | `vfunc4`: free | matching |
| `__12Unk_80003460` | constructor | matching |
| `_._12Unk_80003460` | implicit destructor | matching |
