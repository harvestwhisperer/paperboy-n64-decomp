# src/seg2/text_renderer — TextRenderer, the text drawer (FU* colour tags)

## Summary
- Purpose: the 0x334-byte object every game state makes (`gTextRenderer` while it lives): three
  fonts (`font` 0..2), each a glyph table in `.data` (`gMainFontGlyphs`, `gTitleFontGlyphs`,
  `gPaperFontGlyphs`: 124 three-byte entries by character, {image index, width in tenths of the
  scale, ?}) and 64 images (`images0` 0x34, `images2` 0x134, `images1` 0x234); `scale` at 8.
  It measures strings (`getWidth__12TextRendererPCc`, `getAdvance__12TextRendererc`), counts their lines ("%C"), and draws
  them character by character (`drawChar__12TextRendererUcPvsfffff`, `drawCharAtObject__12TextRendererUcP10GameObjectsfP5Mat3f`; clipped `drawClipped__12TextRendererPCcPvffff`;
  `draw__12TextRendererPCcPvfff`, `drawAtObject__12TextRendererPCcP10GameObjectP5Mat3f`). `init__12TextRendererll(this, a, b)` sets it up (the tag names
  "NULL", "F_BLACK" .. "F_PURPLE", "FUA", "FUB" through `sMainFontImageNames`; the factory
  `gWorldObjectFactory`), `release__12TextRenderer` releases it.
- Data owned, all compiled ("NULL" through an unused inline function): `.rodata` the tag-name strings and the three
  image-name tables (`sMainFontImageNames`.., the initialisers of `init__12TextRendererll`'s local arrays);
  `.data` the instance pointer, `gTextColorNames` and the glyph tables; `pad/` pieces after both.
- Emission: built `-O3` (`O3_SRCS`): `countLines` to the constructor are the deferred small functions, in
  reverse order of definition; `draw` is inlined into `drawFormatted` and `getAdvance` into `getWidth`,
  which are defined after them. The large functions come out in place.
- `init__12TextRendererll` passes `suffix[0]` ('A') to a `sprintf` whose formats (the colour names) take no argument.
- Types: `TextRenderer`, `TextRenderer_Glyph` (`include/types/text_renderer.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `init__12TextRendererll` | set-up: FONTS\\MAINFONT/PAPER/TITLE ("mfonts.mdf"/"nfonts.mdf"/"tfonts.mdf" material and texture sets, one `GolModelMaterialTable` per glyph image named by local tables), the seven colour objects (`gTextColorNames`, static world objects) | matching |
| `release__12TextRenderer` | releases the colour objects and the fonts | matching |
| `getGlyphIndex__12TextRendererSc` | glyph index of a character | matching |
| `drawShadowed__12TextRendererPCcPvfff` | draws a string twice: a black shadow (colour 0, scale +0.1, offset 0.1, alpha override 0x80) then the text | matching |
| `drawChar__12TextRendererUcPvsfffff` | draws a character with the colour object, in the frame of the owning game object (alignment `unkC`), flipping the rotation when upside down | matching |
| `drawCharAtObject__12TextRendererUcP10GameObjectsfP5Mat3f` | draws a character on the owner's bounding sphere, turned by a `Mat3f` | matching (asm label: takes `GameObject*`, `Mat3f*`) |
| `drawFormatted__12TextRendererPCcPvfffl` | draws a string with tags: %C new line, %N player name, %L level name, %P Paperboy/Papergirl, %S<colour>, %V<action> pad glyphs | matching |
| `countLines__12TextRendererPCc` | number of lines ("%C") | matching |
| `getFont__12TextRenderer` | current font | matching |
| `getWidth__12TextRendererPCc` | width of a string | matching |
| `getGlyphImage__12TextRendererc` | image of a character | matching |
| `drawClipped__12TextRendererPCcPvffff` | draws the characters within [lo, hi] | matching |
| `getGlyphBearing__12TextRendererSc` | minus the x of the colour object model's bounding centre | matching |
| `getAdvance__12TextRendererc` | advance of a character | matching |
| `draw__12TextRendererPCcPvfff` | draws a string | matching |
| `drawAtObject__12TextRendererPCcP10GameObjectP5Mat3f` | draws a string (other layout) | matching |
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
