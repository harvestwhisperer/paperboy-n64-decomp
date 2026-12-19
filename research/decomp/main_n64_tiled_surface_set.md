# src/main/n64_tiled_surface_set — N64TiledSurfaceSet, a set of tiled textures on the device's resource list

## Summary
- Purpose: `N64TiledSurfaceSet`, a render-device resource (derived from seg2's
  `GolImageDatabase`) holding `count` tiled textures (`N64TiledSurface`, n64_tiled_surface's
  `TiledSurface`). The device calls slot 3 to release resources and slot 4 to recreate them
  (`GolRenderDevice::vfunc1/vfunc2`, gol_render_device); slot 5 reloads every texture whose flags have
  bit 0; slot 9 returns texture i. The base's slot 7 (`createEmpty__16GolImageDatabaseP15GolRenderDeviceUl`) registers the set with
  a device (`GolRenderDevice::addTiledSet__15GolRenderDeviceP16GolImageDatabase`, list 3) and sets `count`.
- Data owned: `.rodata` `""` (`D_80002AC0`, literal) and `_vt.18N64TiledSurfaceSet` (9 slots; the C
  emits both), then junk (`pad/main_80002B18`: in us the junk starts with `0, restoreColors__14GolWorldEntity`,
  which looks like a tenth slot; pal has text there). `.data` `gTiledSurfaceSetHeapId` (`-1`): the heap the
  array is allocated from, set by `N64TiledSurfaceSet_SetHeapId` (called from `pak_note_name`).
- Types: `N64TiledSurfaceSet` (`include/types/n64_tiled_surface_set.h`); `N64TiledSurface` (n64_tiled_surface's subclass,
  declared in `tiled_surface.h` so `new[]`/`delete[]` compile here).
- Versions: identical code; the junk after the vtable differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `N64TiledSurfaceSet_SetHeapId` | sets the heap id `gTiledSurfaceSetHeapId` | `pak_note_name` | matching | static `SetHeap` |
| `restore__18N64TiledSurfaceSet` | slot 6: calls the base's `loadImages__16GolImageDatabase` | vtable | matching | |
| `release__18N64TiledSurfaceSet` | slot 5: `vfunc7` (reset/reload) on every texture with flag 1 | vtable | matching | |
| `getSurface__18N64TiledSurfaceSetUl` | slot 9: texture i | vtable | matching | |
| `clear__18N64TiledSurfaceSet` | slot 3: `delete[]` the textures, then the base's slot 3 (`clear__16GolImageDatabase`) | vtable, dtor | matching | |
| `allocSurfaces__18N64TiledSurfaceSet` | slot 4: `new N64TiledSurface[count]` on heap `gTiledSurfaceSetHeapId` | vtable | matching | |
| `_._18N64TiledSurfaceSet` | destructor | vtable | matching | |
| `__18N64TiledSurfaceSet` | constructor | | matching | |

## Open questions
- What the set is used for (seg2 callers); slots 6 and 8 of the base.

## Emission
- Built `-O3` (`O3_SRCS`): every function is deferred and comes out in reverse source order, after the vtable.
- `GolTiledSurfaceSet` was `GolImageDatabase` under a second name (same vtable, fields, list). With it as the base the
  constructor and destructor call `__16GolImageDatabase` and `_._16GolImageDatabase`. Slots 4, 5, 6 and 9 of the base take
  the names this class's rows already had: `allocSurfaces`, `release`, `restore`, `getSurface`.
