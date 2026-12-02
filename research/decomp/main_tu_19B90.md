# src/main/tu_19B90 — GolFontBase's small methods (glyph lookup, string drawing, setup)

## Summary
- Purpose: the second half of `GolFontBase` (`tu_18120` builds, measures and draws): clip a
  glyph (`func_80018F90`), the heap-id setter (`func_80019080`, `D_8006F620`), the glyph
  comparator for `qsort` (`func_8001908C`), draw a `GolString` / C string in runs of 0x80
  glyphs (`func_800190B8`, `func_80019250`), binary-search a character (`func_80019398`),
  measure a C string / `GolString` (`func_80019408`, `func_80019520`), the column readers
  (`func_80019648`, `func_80019724`, `func_80019800`), `vfunc9`, the font setup
  (`func_80019924`…`func_80019CDC`: name, colours, character set), destructor, constructor and
  accessors. `tu_18120` has inlined copies of several of them (see its notes), so they are
  most likely inline methods of the class's header with this TU as its
  `#pragma implementation`.
- Strings, data: none of its own (`D_8006F620`..`D_8006F628`, `D_8008CA90` are `tu_18120`'s).
- Types: `GolFontBase` (`include/types/gol_font_base.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80018F90` | clip a glyph's rectangles (scaled) | matching |
| `func_80019080`, `func_8001908C` | set the heap id; glyph comparator | matching |
| `func_800190B8`, `func_80019250` | draw a `GolString` / C string | matching |
| `func_80019398` | binary search for a character | matching |
| `func_80019408`, `func_80019520` | measure a C string / `GolString` | NON_MATCHING tier 1 |
| `func_80019648`, `func_80019724` | count separator / glyph columns | NON_MATCHING tier 1 |
| `func_80019800`…`func_80019E48` | column reader, reset, setup, ctor/dtor, accessors | matching |

## Open questions
- Header-inline form: once `findGlyph`/`clipGlyph`/`drawString`/`glyphWidth` are inline
  methods in `gol_font_base.h` (`#pragma interface`, implementation here), both TUs can drop
  their `static inline` copies; the emission order here then needs checking.
