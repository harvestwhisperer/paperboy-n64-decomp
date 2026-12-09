# src/main/n64_tiled_surface — N64TiledSurface, a tiled image drawn with texture rectangles

## Summary
- Purpose: `N64TiledSurface` (`include/types/surface/tiled_surface.h`), the `TiledSurface`
  (tiled_surface) whose tiles are `N64Texture` paletted textures (`tiles` at 0x50,
  `rowCount * colCount` of them, `new N64Texture[n]` with the class's implicit inline
  constructor; heap `gTiledSurfaceHeapId`). The big `N64TiledSurface_DrawRegion` draws the image (or a source
  rectangle of it; `N64TiledSurface_Draw` passes the whole image) into the device's display list as
  texture rectangles, like `N64Font::vfunc4`-`vfunc7` (`n64_font`): reserve, TLUT load,
  `emitTextureLoad__16N64RenderContextPP3GfxP10GolSurface`, `N64DisplayList::commit__14N64DisplayListl`; float literals 1.0, 1024, 4, 32.
- Vtable `_vt.15N64TiledSurface` (slots): 1 `allocTileWidths__15N64TiledSurface` allocate the tile widths (`tileWidths`, one
  per row), 2 `allocTileHeights__15N64TiledSurface` the heights (one per column), 3 `allocTiles__15N64TiledSurface` the tiles, 4
  `setupTile__15N64TiledSurfaceUlUlP16GolSurfaceFormat(row, col, format)` set up tile (row, col) at its size (`vfunc14` with the
  device), 5 base `load__12TiledSurface`, 6 destructor `_._15N64TiledSurface`, 7 `reset__15N64TiledSurface` free all
  then the base's slot 7, 8 `getTile__15N64TiledSurfaceUlUl(row, col)` tile (row, col).
- Data: `.rodata` `""` (`D_80002A60`, stub), `N64TiledSurface_DrawRegion`'s floats, the vtable (stub);
  `.data` `gTiledSurfaceHeapId` (-1; `N64TiledSurface_SetHeapId` sets it).
- Callers: `n64_render_context` (`N64TiledSurface_Draw`, `N64TiledSurface_DrawRegion`); the constructor from `n64_tiled_surface_set`'s
  `new N64TiledSurface[count]` and `n64_platform`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `N64TiledSurface_DrawRegion` | draw a source rectangle (texels) of the image into a screen rectangle, clipped, one texrect per tile in view (see the source comment) | NON_MATCHING tier 3 (pass 8) | `N64TiledSurface::drawRegion` (tentative; `src` is the surface) |
| `N64TiledSurface_SetHeapId` | set the heap id | matching | |
| `getTile__15N64TiledSurfaceUlUl` | `vfunc8`: tile (row, col) | matching | |
| `N64TiledSurface_Draw` | draw the whole image | matching | |
| `setupTile__15N64TiledSurfaceUlUlP16GolSurfaceFormat` | `vfunc4`: set up a tile | matching | |
| `allocTiles__15N64TiledSurface` | `vfunc3`: allocate the tiles | matching | |
| `allocTileHeights__15N64TiledSurface` | `vfunc2`: allocate the heights | matching | |
| `allocTileWidths__15N64TiledSurface` | `vfunc1`: allocate the widths | NON_MATCHING tier 1 (matches; as the key function it emits the vtable) | |
| `reset__15N64TiledSurface` | `vfunc7`: free all, reset the base | matching | |
| `_._15N64TiledSurface` | destructor | NON_MATCHING tier 1 (matches as `_._15N64TiledSurface`) | `_._15N64TiledSurface` |
| `__15N64TiledSurface` | constructor (asm label) | NON_MATCHING tier 1 (needs the vtable's name) | `__15N64TiledSurface` |

## Open questions
- The `vfunc4` call passes the tile size through `tileDims` (an inline copy of
  `TiledSurface::getTileSize__12TiledSurfaceUlUlPlT3`, as gol_bmp_file/tu_27D10 have): the ROM keeps `w`/`h` in the frame.

## Reported to the coordinator
- Renames: `_vt.15N64TiledSurface _vt.15N64TiledSurface`, `_._15N64TiledSurface _._15N64TiledSurface`,
  `__15N64TiledSurface __15N64TiledSurface` (auto). Then `vfunc1`, the destructor and the constructor
  compile and the vtable stub goes.
