# src/main/tu_1AA60 — TiledSurface: an image cut into device-sized texture tiles

## Summary
- Purpose: `TiledSurface` (pass 1's descriptive name), the base of an image split into a grid
  of textures small enough for the render device. `func_80019E60` (`vfunc5`) opens the image
  named `name` with one of two global image readers (`D_80070508`, a `GolTgaFile`, when
  `texFlags & 0x10`, else `D_8006F630`, a `GolBmpFile`), asks the device for a pixel format,
  computes the grid (`func_8001A008`), sets up every tile (`func_8001AC14`) and has the reader
  fill the tiles (`GolImgFile::vfunc7`). The rest: tile-size helpers, reset, ctor/dtor and
  accessors. The only subclass seen is in `tu_2DC10` (tiles are 0x4C-byte `GolTexture`
  subclasses `Unk_800037A8`, array at +0x50).
- Grid: the device (`GolRenderDevice::vfunc62..67`) gives min/max tile width/height per bit
  depth and whether tiles must be powers of two (`vfunc66`) and square (`vfunc67`). Without
  those, tiles are the maximum size (the last row/column takes the rest); power-of-two square
  tiles (`func_8001A470`) cut the shorter side with `func_8001ADA0`, then give the other side
  tiles from the sizes 1/8x..8x that every first-side tile shares.
- Strings: none.
- Data owned: `.rodata` `_vt.12TiledSurface` = `_vt.12TiledSurface` (8 slots; the C emits it), then
  junk (`pad/main_80001618`, added with `obj_fit`: the last 8 bytes splat put in the vtable,
  `0, func_8000C6A0`, are linker junk, not a ninth slot; the subclass vtable `D_80002A78` has 8).
- Types: `TiledSurface` in `include/types/surface/tiled_surface.h`, rewritten with the ROM's
  slot order (1-4 pure: allocate widths/heights/tiles, set up a tile; 5 load; 6 dtor; 7 reset;
  8 pure: tile at (row, col), a `GolTexture*`), the 0x50-byte layout and the accessors.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80019E60` | `vfunc5`: load the image file into the tiles | vtables | matching | `TiledSurface::Load` (tentative) |
| `func_8001A008` | computes rowCount/colCount and the tile sizes; then sets up the tiles | `vfunc5` | NON_MATCHING tier 2 (header: `vfunc66/67` take no argument) | |
| `func_8001A470` | the same for power-of-two square tiles | `func_8001A008` | NON_MATCHING tier 1 (loop-counter registers) | |
| `func_8001AC14` | sets up each tile not yet set up (`GolSurface::unk22 & 1`): flags, colour key, `vfunc4` | both above | matching | |
| `func_8001AD40` | static init: constructs `D_8006F630` (`GolBmpFile`) and `D_80070508` (`GolTgaFile`) | `.ctors` | asm (compiler-made; see below) | |
| `func_8001AD6C` | static fini: destroys them | `.dtors` | asm | |
| `func_8001ADA0` | tile size for what is left: power of two in [min, max] | | matching | |
| `func_8001AE20` | smallest power of two >= n | | matching | |
| `func_8001AE54` | resets every field | ctor, `vfunc7` | matching | |
| `func_8001AEA4` | `vfunc7`: reset | vtables, subclass | matching | |
| `_._12TiledSurface` | destructor | vtable, subclass dtor | NON_MATCHING tier 1 (matches; needs its rename) | `_._12TiledSurface` |
| `__12TiledSurface` | constructor | subclass ctor | matching (asm label) | `__12TiledSurface` |
| `func_8001AF64`…`func_8001B220` | accessors: `unk46` colour, tile size (r, c), flag bits (0x38), name, format, sizes, counts, `texFlags`, colour key, device | none seen in code yet | matching | |

## TU boundary
- `func_8001AD40`/`func_8001AD6C` are the compiler's static init/fini for two global objects
  (`D_8006F630`, `D_80070508`). GCC emits them at the end of a TU's ordinary functions, yet
  here 33 functions follow them. Those (`func_8001ADA0`…`func_8001B220`) are ordinary, not
  deferred inlines: the subclass in `tu_2DC10` calls the constructor and destructor out of line.
  So a TU ends after `func_8001AD6C` (us ROM 0x1B9A0, vram 0x8001ADA0): `tu_1AA60` =
  `vfunc5`, the grid code and the two global readers; a new TU from 0x1B9A0 = the rest of
  `TiledSurface`. The vtable stays in the first (its key function is `vfunc5`).
- The two global readers' `.data` (`D_8006F630`, `D_80070508`, 0xED8 + 0x5E8 bytes) are in
  `tu_18120`'s `.data` piece in the atlas; they belong to the first TU above (whose static init
  constructs them). Until the cut, the init/fini stay asm and the objects stay `extern`.

## Open questions
- `unk46` (a colour, reset to opaque white) and flags 0x38 bits: no users seen yet (seg2/seg3).
- The unused "first non-zero size" scan in `func_8001A470` (its result is dead).

## Reported to the coordinator
- Renames: `_vt.12TiledSurface -> _vt.12TiledSurface`, `_._12TiledSurface -> _._12TiledSurface`,
  `__12TiledSurface -> __12TiledSurface` (tentative: pass 1's class name). After them: drop the
  `asm(".set ...")` aliases and the destructor's `#ifdef` in `tu_1AA60.cpp`, and the ctor's
  asm label in the header.
- `GolRenderDevice` (W4): `vfunc62..65` are `u32 (u16 bitDepth)` (min/max tile width/height),
  `vfunc66()`/`vfunc67()` take no argument (power-of-two / square tiles needed); same in
  `N64RenderContext`. Then `func_8001A008` drops its dummy argument.
- TU cut at us 0x1B9A0 (above); `D_8006F630`/`D_80070508` owner.
