# src/main/tu_27750 — GolTexturePalette, an RGBA palette

## Summary
- Purpose: `GolTexturePalette` (Lego Racers name, tentative), the `GolPaletteBase`
  implementation: `count` RGBA entries allocated for `1 << bitDepth` colours, get/set ranges,
  find a colour, copy from another palette.
- Data owned: `.rodata` the literal "" (`D_800020F0`), `_vt.17GolTexturePalette` (8 palette
  slots and the destructor), then junk (`pad/main_80002148`). `.data` `D_80070B40`: heap id
  (`-1`), set by `func_80026B50`; junk after it (`pad/main_80070B44`).
- Types: `GolTexturePalette`, `GolPaletteBase` (`include/types/gol_texture_palette.h`,
  `gol_surface.h`).
- Ported from paperboy-n64 `src/gol_texture_palette.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80026B50` | static: set the heap id | matching |
| `func_80026B5C` / `func_80026B68` / `func_80026B74` | `vfunc8`/`vfunc7`: count; `vfunc6`: 0 | matching |
| `func_80026B7C` | `vfunc5`: index of a colour, or -1 | matching |
| `func_80026BEC` | `vfunc4`: copy from another palette | matching |
| `func_80026C4C` / `func_80026C94` / `func_80026D00` | `vfunc3`/`vfunc2`/`vfunc1`: get one / set range / get range | matching |
| `func_80026D68` / `func_80026DA0` | free / allocate for a surface format | matching |
| `_._17GolTexturePalette`, `__17GolTexturePalette` | | matching |
| `func_80026EEC` / `func_80026EF8` | data / has data | matching |
