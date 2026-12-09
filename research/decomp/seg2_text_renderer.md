# src/seg2/text_renderer — TextRenderer, the text drawer (FU* colour tags)

## Summary
- Purpose: the 0x334-byte object every game state makes (`gTextRenderer` while it lives): three
  fonts (`font` 0..2), each a glyph table in `.data` (`gMainFontGlyphs`, `gTitleFontGlyphs`,
  `gPaperFontGlyphs`: 124 three-byte entries by character, {image index, width in tenths of the
  scale, ?}) and 64 images (`images0` 0x34, `images2` 0x134, `images1` 0x234); `scale` at 8.
  It measures strings (`getWidth__12TextRendererPCc`, `getAdvance__12TextRendererSc`), counts their lines ("%C"), and draws
  them character by character (`drawChar__12TextRendererUcPvsfffff`, `drawCharAtObject__12TextRendererUcP10GameObjectsfP5Mat3f`; clipped `drawClipped__12TextRendererPCcPvffff`;
  `draw__12TextRendererPCcPvfff`, `drawAtObject__12TextRendererPCcP10GameObjectP5Mat3f`). `TextRenderer_Init(this, a, b)` sets it up (the tag names
  "NULL", "F_BLACK" .. "F_PURPLE", "FUA", "FUB" through `sMainFontImageNames`; the factory
  `gWorldObjectFactory`), `TextRenderer_Release` releases it.
- Data owned: `.rodata` the tag-name strings and tables (all `INCLUDE_RODATA` stubs still; the
  three image-name tables `sMainFontImageNames`.. are the compiler's copies of `TextRenderer_Init`'s
  local initialisers);
  `.data` the instance pointer and the glyph tables (stubs; declared in `text_renderer.h`).
- Types: `TextRenderer`, `TextRenderer_Glyph` (`include/types/text_renderer.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `TextRenderer_Init` | set-up: FONTS\\MAINFONT/PAPER/TITLE ("mfonts.mdf"/"nfonts.mdf"/"tfonts.mdf" material and texture sets, one `GolModelMaterialTable` per glyph image named by local tables), the seven colour objects (`gTextColorNames`, static world objects) | NON_MATCHING tier 3 |
| `TextRenderer_Release` | releases the colour objects and the fonts | NON_MATCHING tier 1: matches; shares Init's literals |
| `getGlyphIndex__12TextRendererSc` | glyph index of a character | NON_MATCHING tier 3 |
| `drawShadowed__12TextRendererPCcPvfff` | draws a string twice: a black shadow (colour 0, scale +0.1, offset 0.1, alpha override 0x80) then the text | NON_MATCHING tier 1: lb for lbu |
| `drawChar__12TextRendererUcPvsfffff` | draws a character with the colour object, in the frame of the owning game object (alignment `unkC`), flipping the rotation when upside down | matching |
| `drawCharAtObject__12TextRendererUcP10GameObjectsfP5Mat3f` | draws a character on the owner's bounding sphere, turned by a `Mat3f` | matching (asm label: takes `GameObject*`, `Mat3f*`) |
| `drawFormatted__12TextRendererPCcPvfffl` | draws a string with tags: %C new line, %N player name, %L level name, %P Paperboy/Papergirl, %S<colour>, %V<action> pad glyphs | NON_MATCHING tier 3 |
| `countLines__12TextRendererPCc` | number of lines ("%C") | matching |
| `getFont__12TextRenderer` | current font | matching |
| `getWidth__12TextRendererPCc` | width of a string | NON_MATCHING tier 3 |
| `getGlyphImage__12TextRendererSc` | image of a character | matching |
| `drawClipped__12TextRendererPCcPvffff` | draws the characters within [lo, hi] | NON_MATCHING tier 1 |
| `getGlyphBearing__12TextRendererSc` | minus the x of the colour object model's bounding centre | matching |
| `getAdvance__12TextRendererSc` | advance of a character | NON_MATCHING tier 2 |
| `draw__12TextRendererPCcPvfff` | draws a string | NON_MATCHING tier 3 |
| `drawAtObject__12TextRendererPCcP10GameObjectP5Mat3f` | draws a string (other layout) | NON_MATCHING tier 2 |
| `_._12TextRenderer` | destructor | matching (`.set` alias; cinema_state/89D80/8A2A0 call it by its atlas name) |
| `__12TextRenderer` | constructor | matching (asm label) |

## Reported to the coordinator
- Renames (auto): `_._12TextRenderer -> _._12TextRenderer`, `__12TextRenderer -> __12TextRenderer`;
  then cinema_state/tu_89D80/tu_8A2A0 can `delete` it instead of calling `_._12TextRenderer(p, 3)`.
- Renames (named; the parameter types the ROM shows, kept by asm labels until then):
  `drawCharAtObject__12TextRendererUcP10GameObjectsfP5Mat3f -> drawCharAtObject__12TextRendererUcP10GameObjectsfP5Mat3f`,
  `drawAtObject__12TextRendererPCcP10GameObjectP5Mat3f -> drawAtObject__12TextRendererPCcP10GameObjectP5Mat3f`. The other draw
  methods' `void* dev` is a `GameObject*` too (their bodies cast it).
- `TextRenderer` fields typed: `objs` (0), `factory` (4), `fonts` (0x18), the three material/texture
  set pairs (0x1C..0x30), the glyph material tables.
