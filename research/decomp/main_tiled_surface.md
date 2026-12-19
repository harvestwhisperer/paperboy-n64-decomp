# src/main/tiled_surface — TiledSurface: loading an image into device-sized texture tiles

## Status
All 46 functions match from C++, in both versions, with `.data` (the two readers), `.rodata` and the vtable
(pass 12). One TU, built `-O3` (`O3_SRCS`); pass 3 had cut its tail off as `tiled_surface_methods`.

## Summary
- Purpose: `TiledSurface` (pass 1's descriptive name), the base of an image split into a grid
  of textures small enough for the render device. `load__12TiledSurface` (`vfunc5`) opens the image
  named `name` with one of two global image readers (`gTgaReader`, a `GolTgaFile`, when
  `texFlags & 0x10`, else `gBmpReader`, a `GolBmpFile`), asks the device for a pixel format,
  computes the grid (`computeGrid__12TiledSurface`), sets up every tile (`setupTiles__12TiledSurface`) and has the reader
  fill the tiles (`GolImgFile::vfunc7`), and the two global image readers with their static
  init/fini. The tile-size helpers, reset, ctor/dtor and accessors follow. The only subclass seen is in `n64_tiled_surface` (tiles are 0x4C-byte `GolTexture`
  subclasses `N64Texture`, array at +0x50).
- Grid: the device (`GolRenderDevice::vfunc62..67`) gives min/max tile width/height per bit
  depth and whether tiles must be powers of two (`vfunc66`) and square (`vfunc67`). Without
  those, tiles are the maximum size (the last row/column takes the rest); power-of-two square
  tiles (`computeGridPow2__12TiledSurface`) cut the shorter side with `pickTileSize__12TiledSurfaceUlUlUl`, then give the other side
  tiles from the sizes 1/8x..8x that every first-side tile shares.
- Strings: none.
- Data owned: `.data` `gBmpReader` (`GolBmpFile`), `gTgaReader` (`GolTgaFile`), then junk (`pad/main_80070AE4`). `.rodata` `_vt.12TiledSurface` = `_vt.12TiledSurface` (8 slots; the C emits it), then
  junk (`pad/main_80001618`, added with `obj_fit`: the last 8 bytes splat put in the vtable,
  `0, func_8000C6A0`, are linker junk, not a ninth slot; the subclass vtable `_vt.15N64TiledSurface` has 8).
- Types: `TiledSurface` in `include/types/surface/tiled_surface.h`, rewritten with the ROM's
  slot order (1-4 pure: allocate widths/heights/tiles, set up a tile; 5 load; 6 dtor; 7 reset;
  8 pure: tile at (row, col), a `GolTexture*`), the 0x50-byte layout and the accessors.
- Versions: identical.

## Functions (ROM order)
| ROM order | Functions |
|---|---|
| in place (too large to inline) | `load`, `computeGrid`, `computeGridPow2`, `setupTiles` |
| static pair of the two readers | `_GLOBAL_.I.gBmpReader`, `_GLOBAL_.D.gBmpReader` |
| deferred, in reverse source order | `pickTileSize`, `roundUpPow2`, `clear`, `reset`, destructor, constructor, then the accessors `getColor` ... `setTexFlags` |

## Evidence for the source order
- `computeGrid` and `computeGridPow2` call `roundUpPow2` and `pickTileSize` (`jal`), so both are defined after
  them; `pickTileSize` has `roundUpPow2` inlined, so it comes last. The constructor and `reset` call `clear`, and the
  destructor calls `reset`: each is defined before the function it calls.
- The accessors are not used in the TU: only the reverse of the ROM's order places them.

## Open questions
- `color` (0x46, reset to opaque white) and the `flags` bits 0x38: no users seen yet (seg2/seg3).
- The "first non-zero size" scan in `computeGridPow2` has no effect (its result is dead).
- `computeGrid` picks tile heights with the width limits (`minW`, `maxW`); `computeGridPow2` uses the height ones.
