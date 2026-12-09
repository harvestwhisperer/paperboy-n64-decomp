# Images, textures, materials, fonts (assets pass 1, worker I)

The format sections are in `docs/resources.md` ("Images, textures, materials, fonts"); this file keeps the
proposals and open questions of assets pass 1.

## Proposals

Code (names from the readers above; the coordinator applies):
- `GolMaterial`: `color1` -> `diffuse`, `color2` -> `ambient`; `unk1C` alphaFunc, `unk1D`
  alphaRef, `unk1E` srcBlend, `unk1F` dstBlend (also the opacity of 0x46); `unk14` holds the
  material's own name (`load` stores `name` there), so `getTextureName`/`setTextureName` ->
  `getName`/`setName`; `isModulated__11GolMaterial` -> `isModulated` (flag 0x20), `isBilinear__11GolMaterial` ->
  `isBilinear` (0x400). Same for `GolMaterialSettings` (`color1/2`, `unk10-13`).
- `GolTexture`: `unk30` colorKey (accessors already say so), `unk34` param, `unk38` imageName;
  `isBmp__10GolTexture` -> `isBmp` (flag 8: `loadImages` picks `gBmpReader`), `isTga__10GolTexture` -> `isTga`.
- `GolBmpFile` / `GolImgFile`: `unk40` width, `unk44` height, `unk48` stride, `unk68`
  paletteCount, `unkECC` dataOffset, `unkED0` imageSize, `unkED4` compression (0x80 = the
  archive's LZSS blocks), `unk8F0` blockBuffer (0x1000), `unk9C` keyReplaceColor.
- `GolFontBase`: `unk14` spaceWidth, `unk18` height, `unk1C` spacing, `unk20` glyphCount,
  `unk24` glyphs (`unk0` char, `unk2` x, `unkA` width), `unk28` flags, `unk2C` imageName,
  `unk34` colorKey, `unk38` color.
- `TiledSurface::unk46` -> `color`. `TextRenderer_Glyph::unk2` is always 0.
- Comments: `GolTextureSet::load`, `GolMaterialDatabase::load`, `GolImageDatabase::load`,
  `GolFontTable::load` could name their keywords after the tables (the keyword enums could be
  `include/ids/` constants).

Shared files:
- `docs/resources.md`: the sections above, per format. `docs/assets.md`: the three kinds.
- `tools/assets/tokens.py` / `files.py`: nothing needed.

## Open questions

- What `Flag100` (TDB 0x2D) meant to the PC engine (the ground-tile textures carry it).
- The blend factor and alpha function enumerations beyond the values the N64 code pins down.
- Whether any cinema loads a font table (`CinemaScene::loadFonts`) or a second IDB.
