# src/main/gol_texture_palette — GolTexturePalette, an RGBA palette

## Summary
- Purpose: `GolTexturePalette` (Lego Racers name, tentative), the `GolPaletteBase`
  implementation: `count` RGBA entries allocated for `1 << bitDepth` colours, get/set ranges,
  find a colour, copy from another palette.
- Data owned: `.rodata` the literal "" (`D_800020F0`), `_vt.17GolTexturePalette` (8 palette
  slots and the destructor), then junk (`pad/main_80002148`). `.data` `gTexturePaletteHeapId`: heap id
  (`-1`), set by `setHeapId__17GolTexturePalettel`; junk after it (`pad/main_80070B44`).
- Types: `GolTexturePalette`, `GolPaletteBase` (`include/types/gol_texture_palette.h`,
  `gol_surface.h`).
- Ported from paperboy-n64 `src/gol_texture_palette.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `setHeapId__17GolTexturePalettel` | static: set the heap id | matching |
| `getCount__17GolTexturePalette` / `getFreeCount__17GolTexturePalette` / `getFirstFree__17GolTexturePalette` | `vfunc8`/`vfunc7`: count; `vfunc6`: 0 | matching |
| `findColor__17GolTexturePalettePUc` | `vfunc5`: index of a colour, or -1 | matching |
| `copyFrom__17GolTexturePaletteP14GolPaletteBase` | `vfunc4`: copy from another palette | matching |
| `getEntry__17GolTexturePalettePUcl` / `setEntries__17GolTexturePaletteP9ColorRGBAlUl` / `getEntries__17GolTexturePalettePUclUl` | `vfunc3`/`vfunc2`/`vfunc1`: get one / set range / get range | matching |
| `free__17GolTexturePalette` / `allocate__17GolTexturePaletteP16GolSurfaceFormat` | free / allocate for a surface format | matching |
| `_._17GolTexturePalette`, `__17GolTexturePalette` | | matching |
| `getData__17GolTexturePalette` / `hasData__17GolTexturePalette` | data / has data | matching |
