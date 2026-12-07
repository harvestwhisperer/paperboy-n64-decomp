# src/main/gol_font_base_inline — GolFontBase's small methods (glyph lookup, string drawing, setup)

## Summary
- Purpose: the second half of `GolFontBase` (`gol_font_base` builds, measures and draws): clip a
  glyph (`Font_ClipGlyph`), the heap-id setter (`Font_SetHeap`, `gFontHeap`), the glyph
  comparator for `qsort` (`Font_CompareGlyphs`), draw a `GolString` / C string in runs of 0x80
  glyphs (`drawString__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl`, `drawCString__11GolFontBasePUcP15GolRenderDevicellffP7GolRectl`), binary-search a character (`findGlyph__11GolFontBaseUs`),
  measure a C string / `GolString` (`measureCString__11GolFontBasePUcPlT2`, `measureString__11GolFontBaseP9GolStringPlT2`), the column readers
  (`countSeparatorColumns__11GolFontBasePlPUcll`, `countGlyphColumns__11GolFontBasePlPUcll`, `readReferenceColumn__11GolFontBasePlPUcl`), `vfunc9`, the font setup
  (`allocGlyphs__11GolFontBasel`…`reset__11GolFontBase`: name, colours, character set), destructor, constructor and
  accessors. `gol_font_base` has inlined copies of several of them (see its notes), so they are
  most likely inline methods of the class's header with this TU as its
  `#pragma implementation`.
- Strings, data: none of its own (`gFontHeap`..`gDefaultCharSet`, `gGlyphIndexBuf` are `gol_font_base`'s).
- Types: `GolFontBase` (`include/types/gol_font_base.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `Font_ClipGlyph` | clip a glyph's rectangles (scaled) | matching |
| `Font_SetHeap`, `Font_CompareGlyphs` | set the heap id; glyph comparator | matching |
| `drawString__11GolFontBaseP9GolStringP15GolRenderDevicellffP7GolRectl`, `drawCString__11GolFontBasePUcP15GolRenderDevicellffP7GolRectl` | draw a `GolString` / C string | matching |
| `findGlyph__11GolFontBaseUs` | binary search for a character | matching |
| `measureCString__11GolFontBasePUcPlT2`, `measureString__11GolFontBaseP9GolStringPlT2` | measure a C string / `GolString` | NON_MATCHING tier 1 |
| `countSeparatorColumns__11GolFontBasePlPUcll`, `countGlyphColumns__11GolFontBasePlPUcll` | count separator / glyph columns | NON_MATCHING tier 1 |
| `readReferenceColumn__11GolFontBasePlPUcl`…`setFlags__11GolFontBaseUs` | column reader, reset, setup, ctor/dtor, accessors | matching |

## Open questions
- Header-inline form: once `findGlyph`/`clipGlyph`/`drawString`/`glyphWidth` are inline
  methods in `gol_font_base.h` (`#pragma interface`, implementation here), both TUs can drop
  their `static inline` copies; the emission order here then needs checking.
