# src/main/gol_font_base — GolFontBase, bitmap fonts cut from an image (building, measuring, drawing)

## Summary
- Purpose: `GolFontBase` (Lego Racers name, tentative): builds a glyph table from a font image:
  `vfunc1(name, device)` opens the image (`gBmpReader`, or `gTgaReader` with flag 0x10, both
  `GolImgFile`s), creates the draw surface `gFontTexture` (a `GolPalettedTexture`, through
  `GolTexture::vfunc16`), scans the glyph columns (`measureGlyphs__11GolFontBasePCc`: a column equal to the
  reference column `readReferenceColumn__11GolFontBasePlPUcl` read is a separator, `countSeparatorColumns__11GolFontBasePlPUcll`/`countGlyphColumns__11GolFontBasePlPUcll` count
  separator/glyph columns through `isSeparatorColumn__11GolFontBasePlPUcll`; asserts "Incomplete font image: %s\nmissing
  character %x\n"), packs the glyphs into texture strips no larger than the device allows
  (`packStrips__11GolFontBaseP15GolRenderDeviceP16GolSurfaceFormat`, device `vfunc63`-`vfunc66`), lets the subclass create the strips
  (`vfunc2`), sorts the glyphs by code (`qsort` with `Font_CompareGlyphs`) and blits them
  (`blitGlyphs__11GolFontBase`).
- Text: `measureCString__11GolFontBasePUcPlT2`/`measureString__11GolFontBaseP9GolStringPlT2` measure a C string / `GolString` (advance = glyph
  width or `unk14` for a space, plus the spacing `unk1C`); `drawString__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl`/`drawCString__11GolFontBasePUcP15GolRenderDevicellffP7GolRectl` draw
  one through `drawGlyphs__11GolFontBaseUlP15GolRenderDevicellffP7GolRectl` in runs of up to 0x80 glyph indices (`gGlyphIndexBuf`, a `.bss`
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
  `gFontTexturePtr`, `gDefaultCharSet`, the two image files. `.bss` `gFontTexture`, `gGlyphIndexBuf`.
- Types: `GolFontBase` (`include/types/gol_font_base.h`): the pure virtuals have their argument
  types now; the free functions with a `self` argument are methods.
- Ported from paperboy-n64 `src/gol_font_base.cpp` (pass 1). Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `build__11GolFontBasePCcP15GolRenderDevice` | `vfunc1`: build the font | matching |
| `measureGlyphs__11GolFontBasePCc` | measure glyphs | NON_MATCHING tier 2 |
| `isSeparatorColumn__11GolFontBasePlPUcll` | is a pixel column equal to the reference column | NON_MATCHING tier 2 |
| `packStrips__11GolFontBaseP15GolRenderDeviceP16GolSurfaceFormat` | pack the glyphs into strips | NON_MATCHING tier 3 |
| `blitGlyphs__11GolFontBase` | blit the glyphs into the draw surface | matching |
| `measureWrapped__11GolFontBaseP9GolStringllffPUlPl`, `drawWrapped__11GolFontBaseP9GolStringP15GolRenderDevicellllffP7GolRectll` | measure / draw word-wrapped `GolString` text | NON_MATCHING tier 3 |
| `drawInBox__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl` | draw a `GolString` scaled into a box | NON_MATCHING tier 3 |
| `getClipRect__11GolFontBaseP15GolRenderDeviceP7GolRectT2` | the clip rectangle (screen when NULL), clamped | NON_MATCHING tier 2 |
| `drawGlyphs__11GolFontBaseUlP15GolRenderDevicellffP7GolRectl` | draw `count` glyphs of `gGlyphIndexBuf` | NON_MATCHING tier 3 |
| `_GLOBAL_.I.gFontTexture` / `_GLOBAL_.D.gFontTexture` | static constructor / destructor of `gFontTexture` | NON_MATCHING tier 1 (order only: `-O2` emits the destructor first; see below) |

The functions from `Font_ClipGlyph` on are `gol_font_base_inline` (pass 3 cut).

## Open questions
- TU boundary (cut at ROM 0x19B90, pass 3): `_GLOBAL_.I.gFontTexture`/`_GLOBAL_.D.gFontTexture` are the static
  init/fini of `gFontTexture`, which a file emits after its ordinary functions. The code before
  the cut has inlined copies of `Font_ClipGlyph` (in `drawGlyphs__11GolFontBaseUlP15GolRenderDevicellffP7GolRectl`), `findGlyph__11GolFontBaseUs` (in
  `drawString__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl`, `drawCString__11GolFontBasePUcP15GolRenderDevicellffP7GolRectl`, `drawInBox__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl`, the measurers) and `measureString__11GolFontBaseP9GolStringPlT2` (in
  `drawInBox__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl`), all in `gol_font_base_inline`, as a header's inline methods would be (with `gol_font_base_inline`
  as their `#pragma implementation`). Written here as `static inline` helpers (`findGlyph`,
  `glyphWidth`, `drawString`, `clipGlyph`) until the header carries them.
- `.data` `gFontHeap`..`gDefaultCharSet` stay here: `gDefaultCharSet` is a global `char*` whose literal
  (`D_800014F0`) starts this TU's `.rodata`. `gBmpReader`/`gTgaReader` are `tiled_surface`'s.
  `_vt.11GolFontBase` is here: its key function `vfunc1` is.
- `GolRenderDevice::vfunc66` takes no argument (called so in `packStrips__11GolFontBaseP15GolRenderDeviceP16GolSurfaceFormat`); `vfunc63`,
  `vfunc64`, `vfunc65` take the bit depth and return limits (u32).

## Reported to the coordinator
- TU cut before `Font_ClipGlyph` (above).
- `GolRenderDevice` (W4): `vfunc66()` has no argument; `vfunc63`/`vfunc64`/`vfunc65(u16 depth)`.
- Pass 8: game_main, n64_app and tiled_surface match their static pairs (and n64_app its whole
  TU) when compiled `-O3` (`main_game_main.md`, `main_n64_app.md`). Under `-O3` every function
  small enough to inline is deferred to the end of the TU, in reverse order of definition,
  after the static pair, and is inlined into later callers in the TU. That is exactly what
  `gol_font_base_inline` looks like: the small methods, out of line after `_GLOBAL_.D`, with
  inlined copies in the large functions here. So `gol_font_base` + `gol_font_base_inline` are
  likely one TU built `-O3`, the cut at 0x19B90 not a TU boundary (reported; not tested whole).
