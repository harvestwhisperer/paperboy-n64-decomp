# src/main/tiled_surface — TiledSurface: loading an image into device-sized texture tiles

## Summary
- Purpose: `TiledSurface` (pass 1's descriptive name), the base of an image split into a grid
  of textures small enough for the render device. `load__12TiledSurface` (`vfunc5`) opens the image
  named `name` with one of two global image readers (`gTgaReader`, a `GolTgaFile`, when
  `texFlags & 0x10`, else `gBmpReader`, a `GolBmpFile`), asks the device for a pixel format,
  computes the grid (`computeGrid__12TiledSurface`), sets up every tile (`setupTiles__12TiledSurface`) and has the reader
  fill the tiles (`GolImgFile::vfunc7`), and the two global image readers with their static
  init/fini. The tile-size helpers, reset, ctor/dtor and accessors are `tiled_surface_methods`. The only subclass seen is in `n64_tiled_surface` (tiles are 0x4C-byte `GolTexture`
  subclasses `N64Texture`, array at +0x50).
- Grid: the device (`GolRenderDevice::vfunc62..67`) gives min/max tile width/height per bit
  depth and whether tiles must be powers of two (`vfunc66`) and square (`vfunc67`). Without
  those, tiles are the maximum size (the last row/column takes the rest); power-of-two square
  tiles (`computeGridPow2__12TiledSurface`) cut the shorter side with `pickTileSize__12TiledSurfaceUlUlUl`, then give the other side
  tiles from the sizes 1/8x..8x that every first-side tile shares.
- Strings: none.
- Data owned: `.rodata` `_vt.12TiledSurface` = `_vt.12TiledSurface` (8 slots; the C emits it), then
  junk (`pad/main_80001618`, added with `obj_fit`: the last 8 bytes splat put in the vtable,
  `0, func_8000C6A0`, are linker junk, not a ninth slot; the subclass vtable `_vt.15N64TiledSurface` has 8).
- Types: `TiledSurface` in `include/types/surface/tiled_surface.h`, rewritten with the ROM's
  slot order (1-4 pure: allocate widths/heights/tiles, set up a tile; 5 load; 6 dtor; 7 reset;
  8 pure: tile at (row, col), a `GolTexture*`), the 0x50-byte layout and the accessors.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__12TiledSurface` | `vfunc5`: load the image file into the tiles | vtables | matching | `TiledSurface::Load` (tentative) |
| `computeGrid__12TiledSurface` | computes rowCount/colCount and the tile sizes; then sets up the tiles | `vfunc5` | NON_MATCHING tier 1 (size and the `col * maxH` induction variable swap s4/s5) | |
| `computeGridPow2__12TiledSurface` | the same for power-of-two square tiles | `computeGrid__12TiledSurface` | NON_MATCHING tier 1 (loop-counter registers) | |
| `setupTiles__12TiledSurface` | sets up each tile not yet set up (`GolSurface::unk22 & 1`): flags, colour key, `vfunc4` | both above | matching | |
| `_GLOBAL_.I.gBmpReader` | static init: constructs `gBmpReader` (`GolBmpFile`) and `gTgaReader` (`GolTgaFile`) | `.ctors` | NON_MATCHING tier 1 (order only; see below) | `_GLOBAL_.I.load__12TiledSurface` (the compiler's name) |
| `_GLOBAL_.D.gBmpReader` | static fini: destroys them | `.dtors` | NON_MATCHING tier 1 (order only) | `_GLOBAL_.D.load__12TiledSurface` |

## TU boundary
- Cut made in pass 3 (us 0x1B9A0, pal 0x1B9B0; no junk pad, the cut is 16-aligned).
- `_GLOBAL_.I.gBmpReader`/`_GLOBAL_.D.gBmpReader` are the compiler's static init/fini for two global objects
  (`gBmpReader`, `gTgaReader`). GCC emits them at the end of a TU's ordinary functions, yet
  here 33 functions follow them. Those (`pickTileSize__12TiledSurfaceUlUlUl`…`setTexFlags__12TiledSurfaceUs`) are ordinary, not
  deferred inlines: the subclass in `n64_tiled_surface` calls the constructor and destructor out of line.
  So a TU ends after `_GLOBAL_.D.gBmpReader` (us ROM 0x1B9A0, vram 0x8001ADA0): `tiled_surface` =
  `vfunc5`, the grid code and the two global readers; a new TU from 0x1B9A0 = the rest of
  `TiledSurface`. The vtable stays in the first (its key function is `vfunc5`).
- The two global readers' `.data` (`gBmpReader` `GolBmpFile`, `gTgaReader` `GolTgaFile`, 0xED8 +
  0x5E8 bytes) are this TU's (atlas `tu` moved from `gol_font_base`); its `.data` piece starts at
  0x8006F630. The init/fini stay asm, and the objects `extern` (declared in `gol_font_base.h`), until
  `computeGrid__12TiledSurface`/`computeGridPow2__12TiledSurface` match: only a stub-free TU carries its `.data`
  (`tools/sect_split.py`). Then the TU defines `GolBmpFile gBmpReader; GolTgaFile gTgaReader;`
  and the compiler emits the init/fini (`GolBmpFile`/`GolTgaFile` have implicit destructors,
  inlined: the fini calls `_._10GolImgFile` with 2 directly). Their names will be the
  compiler's (`_GLOBAL_$I$...`/`_GLOBAL_$D$...`): a rename of `_GLOBAL_.I.gBmpReader`/`_GLOBAL_.D.gBmpReader`.

## Open questions
- `unk46` (a colour, reset to opaque white) and flags 0x38 bits: no users seen yet (seg2/seg3).
- The unused "first non-zero size" scan in `computeGridPow2__12TiledSurface` (its result is dead).

## Reported to the coordinator
- TU cut made at us 0x1B9A0 (pass 3). `gBmpReader`/`gTgaReader` are this TU's: their `extern`
  lines belong in a `tiled_surface.h` (as `GolBmpFile`/`GolTgaFile`), not `gol_font_base.h`; `gol_texture_set`
  would include it.

## Pass 8
- `gBmpReader`/`gTgaReader` are declared as `GolBmpFile`/`GolTgaFile` in the new
  `src/main/tiled_surface.h` (`gol_font_base.h` includes it for its users); the draft defines
  them under `NON_MATCHING`.
- Compiled `-O3` (with the globals defined), `load`, `setupTiles` and the static pair match and
  come out in the ROM's order (the grid functions differ as under `-O2`). Under `-O3` the
  33 small functions of `tiled_surface_methods` would be this TU's deferred tail (reverse
  order of definition after `_GLOBAL_.D`): the cut at 0x1B9A0 is likely not a TU boundary
  (reported; see `main_n64_app.md`, `main_game_main.md`).
