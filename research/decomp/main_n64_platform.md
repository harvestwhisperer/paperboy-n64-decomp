# src/main/n64_platform — N64Platform, the N64 platform object and its factory

## Summary
- Purpose: `N64Platform` (global instance `gN64Platform`, built by `n64_app`'s static init) is
  the N64 platform: it embeds the draw state (`N64DrawState` at 8; `vfunc1` returns it; this
  is `N64App::inner`, whose `subA8` was the same member) and is a factory: slots 2-14
  create the platform objects with `new` under heap `gPlatformHeapId` (`N64Platform_SetHeapId` sets it) and
  assert on failure; slots 15-27 delete them in mirror order (slot `15+k` deletes what slot
  `2+k` creates). Created classes (size, constructor, owner): 2 `N64Scene` (0x118,
  `n64_scene`, W3), 3 `N64TextureSet` (0x20, `n64_texture_set`, W2), 4 `__14N64MaterialSet` (0x20,
  `n64_material_set`, W3), 5 `__8N64Model` (0x58, `n64_model`, W3), 6 `N64Skeleton` (0x1C,
  `n64_skeleton`), 7 `__7BspTree` (0x2C, seg2 `bsp_tree`), 8 `N64Camera` (0x290, `n64_camera`),
  9 `N64OffscreenDevice` (0x140, `n64_offscreen_device`, W4: a render device, vptr 0x12C), 10 `__15N64TiledSurface`
  (0x54, `n64_tiled_surface`, W2), 11 `__7N64Font` (0x50, `n64_font`, W2), 12 a `GolBillboard`
  subclass (0x68; local vtable copy `_vt.12N64Billboard`, its `vfunc20` is `setImage__12N64BillboardP11GolMaterialfff` in
  `n64_billboard`, W4), 13 `N64TiledSurfaceSet` (0x1C, `n64_tiled_surface_set`, W3), 14 `__10N64FontSet` (0x28,
  `n64_font_set`, W2). The vptr offsets the delete slots use: 0xEC, 8, 8, 0x48, 8, 0x28, 0x11C,
  0x12C, 0x4C, 0x3C, none (plain delete for 12), 8, 8.
- Strings: `""` (`__assert`).
- Data owned: `.rodata` `""` (`D_80003270`), `_vt.11N64Platform`, `D_80003360` (`GolPlatform`'s local
  vtable); `.data` `gPlatformHeapId`, then the linker's padding (`pad/main_80074084`).
- Types: `GolPlatform`/`N64Platform` in `include/types/app.h`: every slot typed (slots 2-14
  return the class they create, 15-27 take it); `BspTree` (seg2 `bsp_tree`'s class, size
  0x2C, vptr 0x28, constructor `__7BspTree`) in `include/types/bsp_tree.h`, the minimum
  this TU needs.
- Emission: built `-O3` (`O3_SRCS`; every function is deferred, in reverse source order; `-O2` with the source
  reversed gives the same), the whole TU is C++. `getDrawState` is the key function: it emits the vtable, the implicit
  destructor `_._11N64Platform` and `GolPlatform`'s inline destructor `func_8003947C` with its local
  vtable copy `D_80003360`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `N64Platform_SetHeapId` | set the heap id | matching |
| `destroyFontSet__11N64PlatformP10N64FontSet`…`destroyScene__11N64PlatformP8N64Scene` | slots 27-15: delete the object slot `k-13` made (virtual destructor; slot 25 a plain `delete`: `GolBillboard` has no destructor) | matching |
| `createFontSet__11N64Platform`…`createScene__11N64Platform` | slots 14-2: `new` under heap `gPlatformHeapId`, assert on failure | matching |
| `getDrawState__11N64Platform` | `vfunc1`: the draw state | matching |
| `_._11N64Platform`, `func_8003947C` | implicit destructor, `GolPlatform`'s inline destructor | matching (compiler-generated) |

## TU boundary
- `_vt.12N64Billboard` (0xB0 bytes before this TU's `""`) belongs to `n64_billboard`: its key function
  `setImage__12N64BillboardP11GolMaterialfff` is there, and it ends that TU's `.rodata`. This TU's `.rodata` starts at
  0x80003270 (16-aligned) with `__assert`'s `""`.

## Reported to the coordinator
- Renames: `D_80003360 _vt.11GolPlatform` and `func_8003947C _._11GolPlatform` (local copies, scope
  static), as `n64_app`'s copy is named.
