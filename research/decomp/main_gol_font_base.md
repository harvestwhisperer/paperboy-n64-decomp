# src/main/gol_font_base — GolFontBase, bitmap fonts cut from an image (building, measuring, drawing)

## Summary
- Purpose: `GolFontBase` (Lego Racers name, tentative): builds a glyph table from a font image:
  `vfunc1(name, device)` opens the image (`gBmpReader`, or `gTgaReader` with flag 0x10, both
  `GolImgFile`s), creates the draw surface `sFontTexture` (a `GolPalettedTexture`, through
  `GolTexture::vfunc16`), scans the glyph columns (`measureGlyphs__11GolFontBasePCc`: a column equal to the
  reference column `readReferenceColumn__11GolFontBasePlPUcl` read is a separator, `countSeparatorColumns__11GolFontBasePlPUcll`/`countGlyphColumns__11GolFontBasePlPUcll` count
  separator/glyph columns through `isSeparatorColumn__11GolFontBasePlPUcll`; asserts "Incomplete font image: %s\nmissing
  character %x\n"), packs the glyphs into texture strips no larger than the device allows
  (`packStrips__11GolFontBaseP15GolRenderDeviceP16GolSurfaceFormat`, device `vfunc63`-`vfunc66`), lets the subclass create the strips
  (`vfunc2`), sorts the glyphs by code (`qsort` with `Font_CompareGlyphs`) and blits them
  (`blitGlyphs__11GolFontBase`).
- Text: `measureCString__11GolFontBasePUcPlT2`/`measureString__11GolFontBaseP9GolStringPlT2` measure a C string / `GolString` (advance = glyph
  width or `unk14` for a space, plus the spacing `unk1C`); `drawString__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl`/`drawCString__11GolFontBasePUcP15GolRenderDevicellffP7GolRectl` draw
  one through `drawGlyphs__11GolFontBaseUlP15GolRenderDevicellffP7GolRectl` in runs of up to 0x80 glyph indices (`sGlyphIndexBuf`, a `.bss`
  buffer), which clips each glyph to the screen or a clip rectangle (`getClipRect__11GolFontBaseP15GolRenderDeviceP7GolRectT2`,
  `Font_ClipGlyph`) and draws it with the subclass's `vfunc4`-`vfunc7`; `drawInBox__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl` draws a
  `GolString` scaled into a box; `measureWrapped__11GolFontBaseP9GolStringllffPUlPl`/`drawWrapped__11GolFontBaseP9GolStringP15GolRenderDevicellllffP7GolRectll` measure/draw word-wrapped text
  (CR/LF, a maximum width, a line gap, optional centring).
- Fields now understood: `unk00` strip count, `unk04`/`unk08` strip size, `unk0C`/`unk10` last
  strip size, `unk14` space width, `unk18` height, `unk1C` spacing, `unk20`/`unk24` glyph count
  and table, `unk28` flags, `unk2C` the font image's 8-character file name (`createFromTable__11GolFontBaseP15GolRenderDeviceP9GolStringl`
  passes it, NUL-terminated, as the name to `vfunc1`; pass 1 read it as a pen position),
  `unk34` colour, `unk38` primitive colour.
- Data owned: `.rodata` the default character set string `D_800014F0` (new row; it was counted
  in `gol_font_table`'s piece, `gDefaultCharSet` points to it), `""` (`D_80001530`), the format string and
  float literals, `_vt.11GolFontBase`. `.data` heap id `gFontHeap`, surface pointer
  `gFontTexturePtr`, `gDefaultCharSet`. `.bss` `sFontTexture`, `sGlyphIndexBuf`.
- Types: `GolFontBase` (`include/types/gol_font_base.h`): the pure virtuals have their argument
  types now; the free functions with a `self` argument are methods.
- Ported from paperboy-n64 `src/gol_font_base.cpp` (pass 1). Versions: identical.

## Status
All 41 functions match from C++, in both versions, with `.rodata`, `.data`, `.bss` and the vtable (pass 11).
One TU, built `-O3` (`O3_SRCS`); pass 3 had cut its tail off as `gol_font_base_inline`.

| ROM order | Functions |
|---|---|
| in place (too large to inline) | `build`, `measureGlyphs`, `isSeparatorColumn`, `packStrips`, `blitGlyphs`, `measureWrapped`, `drawWrapped`, `drawInBox`, `getClipRect`, `drawGlyphs` |
| static pair of `sFontTexture` | `_GLOBAL_.I.gFontHeap`, `_GLOBAL_.D.gFontHeap` (named after the TU's first public definition) |
| deferred, in reverse source order | `Font_ClipGlyph` ... `setFlags__11GolFontBaseUs` |

## Evidence for the source order
- A function calls another with `jal` when that one is defined later, and has it inlined when it is
  defined before: `findGlyph` comes after `measureString`, `measureCString`, `measureWrapped` and
  `drawWrapped`, and before `drawCString`, `drawString` and (through them) `drawInBox`.
- `isSeparatorColumn` is in place, so it was over `-O3`'s size limit: its byte temporary, nibble mask
  and `switch` are one way to get there with the same code, not the only one.
- `drawString` reads the length from `GolString`'s fields: with `size()` the copy inlined in
  `drawInBox` schedules differently (`size()` itself is right: `gol_string` and the other users match).

## Open questions
- `measureWrapped`'s `outWidth` is converted to float as signed: `s32*` is likelier than `u32*`
  (nothing calls it, so the mangled name stays).
- `Font_ClipGlyph` ignores its first argument: probably a method of `GolFontBase`.
