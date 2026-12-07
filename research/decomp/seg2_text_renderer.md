# src/seg2/text_renderer — TextRenderer, the text drawer (FU* colour tags)

## Summary
- Purpose: the 0x334-byte object every game state makes (`gTextRenderer` while it lives): three
  fonts (`font` 0..2), each a glyph table in `.data` (`gMainFontGlyphs`, `gTitleFontGlyphs`,
  `gPaperFontGlyphs`: 124 three-byte entries by character, {image index, width in tenths of the
  scale, ?}) and 64 images (`images0` 0x34, `images2` 0x134, `images1` 0x234); `scale` at 8.
  It measures strings (`getWidth__12TextRendererPCc`, `getAdvance__12TextRendererSc`), counts their lines ("%C"), and draws
  them character by character (`drawChar__12TextRendererUcPvsfffff`, `drawCharAtObject__12TextRendererUcPvsfl`; clipped `drawClipped__12TextRendererPCcPvffff`;
  `draw__12TextRendererPCcPvfff`, `drawAtObject__12TextRendererPCcPvl`). `TextRenderer_Init(this, a, b)` sets it up (the tag names
  "NULL", "F_BLACK" .. "F_PURPLE", "FUA", "FUB" through `sMainFontImageNames`; the factory
  `gWorldObjectFactory`), `TextRenderer_Release` releases it.
- Data owned: `.rodata` the tag-name strings and tables (all `INCLUDE_RODATA` stubs still);
  `.data` the instance pointer and the glyph tables (stubs; declared in `text_renderer.h`).
- Types: `TextRenderer`, `TextRenderer_Glyph` (`include/types/text_renderer.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `TextRenderer_Init` | set-up (fonts, tags) | asm |
| `TextRenderer_Release` | release | asm |
| `getGlyphIndex__12TextRendererSc` | glyph index of a character | NON_MATCHING tier 3 |
| `drawShadowed__12TextRendererPCcPvfff` | | asm |
| `drawChar__12TextRendererUcPvsfffff` | draws a character | asm |
| `drawCharAtObject__12TextRendererUcPvsfl` | draws a character (other layout) | asm |
| `drawFormatted__12TextRendererPCcPvfffl` | | asm |
| `countLines__12TextRendererPCc` | number of lines ("%C") | matching |
| `getFont__12TextRenderer` | current font | matching |
| `getWidth__12TextRendererPCc` | width of a string | NON_MATCHING tier 3 |
| `getGlyphImage__12TextRendererSc` | image of a character | matching |
| `drawClipped__12TextRendererPCcPvffff` | draws the characters within [lo, hi] | NON_MATCHING tier 1 |
| `getGlyphBearing__12TextRendererSc` | a glyph's extent (negated) | asm |
| `getAdvance__12TextRendererSc` | advance of a character | NON_MATCHING tier 2 |
| `draw__12TextRendererPCcPvfff` | draws a string | NON_MATCHING tier 3 |
| `drawAtObject__12TextRendererPCcPvl` | draws a string (other layout) | NON_MATCHING tier 2 |
| `_._12TextRenderer` | destructor | matching (`.set` alias; cinema_state/89D80/8A2A0 call it by its atlas name) |
| `__12TextRenderer` | constructor | matching (asm label) |

## Reported to the coordinator
- Renames (auto): `_._12TextRenderer -> _._12TextRenderer`, `__12TextRenderer -> __12TextRenderer`;
  then cinema_state/tu_89D80/tu_8A2A0 can `delete` it instead of calling `_._12TextRenderer(p, 3)`.
- Left as asm: `TextRenderer_Init`, `TextRenderer_Release`, `drawShadowed__12TextRendererPCcPvfff`, `drawChar__12TextRendererUcPvsfffff`,
  `drawCharAtObject__12TextRendererUcPvsfl`, `drawFormatted__12TextRendererPCcPvfffl`, `getGlyphBearing__12TextRendererSc` (no drafts).
