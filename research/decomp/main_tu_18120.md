# src/main/tu_18120 — GolFontBase, bitmap fonts cut from an image

## Summary
- Purpose: `GolFontBase` (Lego Racers name, tentative): builds a glyph table from a font image:
  `vfunc1(name, device)` opens the image (`D_8006F630`, or `D_80070508` with flag 0x10, both
  `GolImgFile`s), creates the draw surface `D_8008CA40` (a `GolPalettedTexture`, through
  `GolTexture::vfunc16`), scans the glyph columns (`func_800176EC`: a column equal to the
  reference column `func_80019800` read is a separator, `func_80019648`/`func_80019724` count
  separator/glyph columns through `func_800178D0`; asserts "Incomplete font image: %s\nmissing
  character %x\n"), packs the glyphs into texture strips no larger than the device allows
  (`func_800179CC`, device `vfunc63`-`vfunc66`), lets the subclass create the strips
  (`vfunc2`), sorts the glyphs by code (`qsort` with `func_8001908C`) and blits them
  (`func_80017DA8`).
- Text: `func_80019408`/`func_80019520` measure a C string / `GolString` (advance = glyph
  width or `unk14` for a space, plus the spacing `unk1C`); `func_800190B8`/`func_80019250` draw
  one through `func_80018B94` in runs of up to 0x80 glyph indices (`D_8008CA90`, a `.bss`
  buffer), which clips each glyph to the screen or a clip rectangle (`func_80018A1C`,
  `func_80018F90`) and draws it with the subclass's `vfunc4`-`vfunc7`; `func_800187B0` draws a
  `GolString` scaled into a box; `func_80017F80`/`func_800183AC` measure/draw word-wrapped text
  (CR/LF, a maximum width, a line gap, optional centring).
- Fields now understood: `unk00` strip count, `unk04`/`unk08` strip size, `unk0C`/`unk10` last
  strip size, `unk14` space width, `unk18` height, `unk1C` spacing, `unk20`/`unk24` glyph count
  and table, `unk28` flags, `unk2C` the font image's 8-character file name (`func_80019BE8`
  passes it, NUL-terminated, as the name to `vfunc1`; pass 1 read it as a pen position),
  `unk34` colour, `unk38` primitive colour.
- Data owned: `.rodata` the default character set string `D_800014F0` (new row; it was counted
  in `tu_17910`'s piece, `D_8006F628` points to it), `""` (`D_80001530`), the format string and
  float literals, `_vt.11GolFontBase`. `.data` heap id `D_8006F620`, surface pointer
  `D_8006F624`, `D_8006F628`, the two image files. `.bss` `D_8008CA40`, `D_8008CA90`.
- Types: `GolFontBase` (`include/types/gol_font_base.h`): the pure virtuals have their argument
  types now; the free functions with a `self` argument are methods.
- Ported from paperboy-n64 `src/gol_font_base.cpp` (pass 1). Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80017520` | `vfunc1`: build the font | matching |
| `func_800176EC` | measure glyphs | NON_MATCHING tier 2 |
| `func_800178D0` | is a pixel column equal to the reference column | NON_MATCHING tier 2 |
| `func_800179CC` | pack the glyphs into strips | NON_MATCHING tier 3 |
| `func_80017DA8` | blit the glyphs into the draw surface | matching |
| `func_80017F80`, `func_800183AC` | measure / draw word-wrapped `GolString` text | NON_MATCHING tier 3 |
| `func_800187B0` | draw a `GolString` scaled into a box | NON_MATCHING tier 3 |
| `func_80018A1C` | the clip rectangle (screen when NULL), clamped | NON_MATCHING tier 2 |
| `func_80018B94` | draw `count` glyphs of `D_8008CA90` | NON_MATCHING tier 3 |
| `func_80018F2C` / `func_80018F6C` | static constructor / destructor of `D_8008CA40` | asm (see below) |
| `func_80018F90` | clip a glyph's rectangles (scaled) | matching |
| `func_80019080`, `func_8001908C` | set the heap id; glyph comparator | matching |
| `func_800190B8`, `func_80019250` | draw a `GolString` / C string | matching |
| `func_80019398` | binary search for a character | matching |
| `func_80019408`, `func_80019520` | measure a C string / `GolString` | NON_MATCHING tier 1 |
| `func_80019648`, `func_80019724` | count separator / glyph columns | NON_MATCHING tier 1 |
| `func_80019800`…`func_80019E48` | pass 1 (column reader, reset, build, ctor/dtor, accessors) | matching |

## Open questions
- TU boundary: `func_80018F2C`/`func_80018F6C` are the static init/fini of `D_8008CA40`, which
  a file emits after all its functions, so a TU ends after `func_80018F6C` and another starts at
  `func_80018F90`. Supporting it: the code before the cut has inlined copies of
  `func_80018F90` (in `func_80018B94`), `func_80019398` (in `func_800190B8`, `func_80019250`,
  `func_800187B0`, the measurers) and `func_80019520` (in `func_800187B0`), all defined after
  it, as a header's inline methods would be (with the second file as their
  `#pragma implementation`). Written here as `static inline` helpers (`findGlyph`, `clipGlyph`,
  `drawString`, `glyphWidth`) until the cut.
- `GolRenderDevice::vfunc66` takes no argument (called so in `func_800179CC`); `vfunc63`,
  `vfunc64`, `vfunc65` take the bit depth and return limits (u32).

## Reported to the coordinator
- TU cut before `func_80018F90` (above).
- `GolRenderDevice` (W4): `vfunc66()` has no argument; `vfunc63`/`vfunc64`/`vfunc65(u16 depth)`.
