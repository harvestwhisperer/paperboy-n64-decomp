# src/main/tu_18120 — GolFontBase, bitmap fonts cut from an image

## Summary
- Purpose: `GolFontBase` (Lego Racers name, tentative): builds a glyph table from a font image:
  `vfunc1(name, device)` opens the image (`D_8006F630`, or `D_80070508` with flag 0x10, both
  `GolImgFile`s), creates the draw surface `D_8008CA40` (a `GolPalettedTexture`, through
  `GolTexture::vfunc16`), scans the glyph columns (`func_800176EC`, asserting "Incomplete font
  image: %s\nmissing character %x\n"), sorts the glyphs by code (`qsort` with
  `func_8001908C`) and blits them (`func_80017DA8`). The rest draws strings (asm here).
- Data owned: `.rodata` "" (`D_80001530`, `INCLUDE_RODATA`), the format string and seven 1.0f
  literals (in asm functions), `_vt.11GolFontBase` (slots 2-7 pure). `.data` heap id
  `D_8006F620`, the draw surface pointer `D_8006F624`, the default character set pointer
  `D_8006F628` (points into `tu_17910`'s `.rodata`: owner to check), the two image files.
  `.bss` `D_8008CA40` (constructed by `func_80018F2C`, destroyed by `func_80018F6C`), `D_8008CA90`.
- Types: `GolFontBase`, `GolFontBase_Glyph`, `_Pos`, `_Coords`, `_Bytes8`, `_DrawPos`
  (`include/types/gol_font_base.h`, new). paperboy-n64's local views map to this project's
  classes: `RenderTarget` = `GolImgFile`, `SurfaceBase`/`DrawSurface` = `GolSurface`/`GolTexture`,
  `Rect` = `Rect16970`, `Blob4` = `ColorRGBA`.
- Ported from paperboy-n64 `src/gol_font_base.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80017520` | `vfunc1`: build the font | matching |
| `func_800176EC` | measure glyphs | NON_MATCHING tier 2 (registers, branch layout) |
| `func_800178D0`, `func_800179CC` | glyph scanning helpers | asm |
| `func_80017DA8` | blit the glyphs into the draw surface | matching |
| `func_80017F80`…`func_80018B94` | string drawing | asm |
| `func_80018F2C` / `func_80018F6C` | static constructor / destructor of `D_8008CA40` | asm |
| `func_80018F90` | clip a rectangle pair (scaled) | matching |
| `func_80019080` | set the heap id | matching |
| `func_8001908C` | glyph comparator for `qsort` | matching |
| `func_800190B8`, `func_80019250` | | asm |
| `func_80019398` | binary search for a character | matching |
| `func_80019408`, `func_80019520`, `func_80019648`, `func_80019724` | | asm |
| `func_80019800` | read a pixel column | matching |
| `func_800198C4` | `vfunc9`: free the glyph table, reset | matching |
| `func_80019924` | allocate the glyph table | matching |
| `func_80019990` / `func_80019ABC` / `func_80019BE8` | build from a GolString / u8 string (default set `D_8006F628`) / at the pen position | matching |
| `func_80019CDC`, `_._11GolFontBase`, `__11GolFontBase` | reset, destructor, constructor | matching |
| `func_80019D98`…`func_80019E48` | accessors | matching |

## Open questions
- `func_80018F2C`/`func_80018F6C` sit mid-TU: a TU boundary before `func_80018F90`, or the
  static-init functions of a file whose code continues? (A file's `_GLOBAL_$I` would come last.)
