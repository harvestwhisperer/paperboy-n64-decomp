# src/main/tu_1AA60 — TiledSurface: loading an image into device-sized texture tiles

## Summary
- Purpose: `TiledSurface` (pass 1's descriptive name), the base of an image split into a grid
  of textures small enough for the render device. `func_80019E60` (`vfunc5`) opens the image
  named `name` with one of two global image readers (`D_80070508`, a `GolTgaFile`, when
  `texFlags & 0x10`, else `D_8006F630`, a `GolBmpFile`), asks the device for a pixel format,
  computes the grid (`func_8001A008`), sets up every tile (`func_8001AC14`) and has the reader
  fill the tiles (`GolImgFile::vfunc7`), and the two global image readers with their static
  init/fini. The tile-size helpers, reset, ctor/dtor and accessors are `tu_1B9A0`. The only subclass seen is in `tu_2DC10` (tiles are 0x4C-byte `GolTexture`
  subclasses `Unk_800037A8`, array at +0x50).
- Grid: the device (`GolRenderDevice::vfunc62..67`) gives min/max tile width/height per bit
  depth and whether tiles must be powers of two (`vfunc66`) and square (`vfunc67`). Without
  those, tiles are the maximum size (the last row/column takes the rest); power-of-two square
  tiles (`func_8001A470`) cut the shorter side with `func_8001ADA0`, then give the other side
  tiles from the sizes 1/8x..8x that every first-side tile shares.
- Strings: none.
- Data owned: `.rodata` `_vt.12TiledSurface` = `_vt.12TiledSurface` (8 slots; the C emits it), then
  junk (`pad/main_80001618`, added with `obj_fit`: the last 8 bytes splat put in the vtable,
  `0, func_8000C6A0`, are linker junk, not a ninth slot; the subclass vtable `_vt.12Unk_80002A78` has 8).
- Types: `TiledSurface` in `include/types/surface/tiled_surface.h`, rewritten with the ROM's
  slot order (1-4 pure: allocate widths/heights/tiles, set up a tile; 5 load; 6 dtor; 7 reset;
  8 pure: tile at (row, col), a `GolTexture*`), the 0x50-byte layout and the accessors.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80019E60` | `vfunc5`: load the image file into the tiles | vtables | matching | `TiledSurface::Load` (tentative) |
| `func_8001A008` | computes rowCount/colCount and the tile sizes; then sets up the tiles | `vfunc5` | NON_MATCHING tier 1 (size and the `col * maxH` induction variable swap s4/s5) | |
| `func_8001A470` | the same for power-of-two square tiles | `func_8001A008` | NON_MATCHING tier 1 (loop-counter registers) | |
| `func_8001AC14` | sets up each tile not yet set up (`GolSurface::unk22 & 1`): flags, colour key, `vfunc4` | both above | matching | |
| `func_8001AD40` | static init: constructs `D_8006F630` (`GolBmpFile`) and `D_80070508` (`GolTgaFile`) | `.ctors` | asm (compiler-made; see below) | |
| `func_8001AD6C` | static fini: destroys them | `.dtors` | asm | |

## TU boundary
- Cut made in pass 3 (us 0x1B9A0, pal 0x1B9B0; no junk pad, the cut is 16-aligned).
- `func_8001AD40`/`func_8001AD6C` are the compiler's static init/fini for two global objects
  (`D_8006F630`, `D_80070508`). GCC emits them at the end of a TU's ordinary functions, yet
  here 33 functions follow them. Those (`func_8001ADA0`…`func_8001B220`) are ordinary, not
  deferred inlines: the subclass in `tu_2DC10` calls the constructor and destructor out of line.
  So a TU ends after `func_8001AD6C` (us ROM 0x1B9A0, vram 0x8001ADA0): `tu_1AA60` =
  `vfunc5`, the grid code and the two global readers; a new TU from 0x1B9A0 = the rest of
  `TiledSurface`. The vtable stays in the first (its key function is `vfunc5`).
- The two global readers' `.data` (`D_8006F630` `GolBmpFile`, `D_80070508` `GolTgaFile`, 0xED8 +
  0x5E8 bytes) are this TU's (atlas `tu` moved from `tu_18120`); its `.data` piece starts at
  0x8006F630. The init/fini stay asm, and the objects `extern` (declared in `tu_18120.h`), until
  `func_8001A008`/`func_8001A470` match: only a stub-free TU carries its `.data`
  (`tools/sect_split.py`). Then the TU defines `GolBmpFile D_8006F630; GolTgaFile D_80070508;`
  and the compiler emits the init/fini (`GolBmpFile`/`GolTgaFile` have implicit destructors,
  inlined: the fini calls `_._10GolImgFile` with 2 directly). Their names will be the
  compiler's (`_GLOBAL_$I$...`/`_GLOBAL_$D$...`): a rename of `func_8001AD40`/`func_8001AD6C`.

## Open questions
- `unk46` (a colour, reset to opaque white) and flags 0x38 bits: no users seen yet (seg2/seg3).
- The unused "first non-zero size" scan in `func_8001A470` (its result is dead).

## Reported to the coordinator
- TU cut made at us 0x1B9A0 (pass 3). `D_8006F630`/`D_80070508` are this TU's: their `extern`
  lines belong in a `tu_1AA60.h` (as `GolBmpFile`/`GolTgaFile`), not `tu_18120.h`; `tu_29290`
  would include it.
