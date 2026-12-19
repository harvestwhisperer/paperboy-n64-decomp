# src/seg2/gol_image_database — GolImageDatabase, the image database (.idb)

## Summary
- Purpose: `GolImageDatabase`, a `GolNameTable` of tiled images kept in the render device's fourth
  resource list (`GolRenderDevice::unk40`: `addTiledSet__15GolRenderDeviceP16GolImageDatabase` adds, `removeTiledSet__15GolRenderDeviceP16GolImageDatabase` removes).
  `vfunc8` reads a database from a text or binary (`.idb`) file: token 0x27 and an array count,
  then per image a name and a brace block of flags (0x28 → 4, 0x29 → 8, 0x2A → 0x10, 0x2B → colour
  key 0x20 + three ints, 0x2C → a colour (`unk46`) from three ints); the image gets the name,
  the flags (+0x40 when the device's `vfunc68` says so, +0x80 for a colour key on a device with
  flag 0x200), the colours and the device. Then `loadImages__16GolImageDatabase` loads every image (`vfunc5` of
  `TiledSurface`) not loaded yet. `vfunc7` makes `count` empty images instead.
  The subclass owns the images (`vfunc4` allocates, `vfunc9` returns one): `n64_tiled_surface_set`'s
  `N64TiledSurfaceSet`, whose images are `N64TiledSurface`.
- Strings: `""` (assert after a failed `new`), `".idb"`.
- Data owned: `.rodata` the strings, `vfunc8`'s jump table, the compiler's local copy of
  `_vt.18GolTrackTextParser` (`D_800BCDC8`, the text parser, as in `gol_bounding_volume`), `_vt.16GolImageDatabase`
  (atlas `_vt.16GolImageDatabase`), then junk (`pad/seg2_800BCEC8`).
- Types: `GolImageDatabase` in `include/types/gol_image_database.h` (derived from `GolNameTable`, with the
  device, the list link and the count). Base of `N64TiledSurfaceSet`, node of `GolRenderDevice`'s `tiledSets` list.
- Versions: identical.
- Emission: `-O3`; `load` in place, the rest the tail. The accessors after the constructor are inline in the header (the render device
  inlines `getNext`), in front of the parser's, so the compiler's `_._18GolTrackTextParser` comes first among them.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__16GolImageDatabaseP15GolRenderDevicePCcl` | `vfunc8`: read the database from a file | vtable, `N64TiledSurfaceSet` | matching | |
| `restore__16GolImageDatabase`, `release__16GolImageDatabase` | `vfunc6`, `vfunc5`: empty | vtable | matching | |
| `clear__16GolImageDatabase` | `vfunc3`: count 0, leave the device's list, empty the table | vtable, destructor, `N64TiledSurfaceSet::vfunc3` | matching | |
| `createEmpty__16GolImageDatabaseP15GolRenderDeviceUl` | `vfunc7`: `count` empty images on a device | vtable | matching | |
| `loadImages__16GolImageDatabase` | loads every image not loaded yet | `vfunc8`, `N64TiledSurfaceSet::vfunc6` | matching | |
| `_._16GolImageDatabase` | destructor | vtable, `N64TiledSurfaceSet`'s | matching | `_._16GolImageDatabase` |
| `__16GolImageDatabase` | constructor | `N64TiledSurfaceSet`'s | matching | `__16GolImageDatabase` |
| `func_80121214` | local copy of `GolTrackTextParser`'s implicit destructor | local vtable | matching | (static) |
| `hasImages__16GolImageDatabase`…`setNext__16GolImageDatabaseP16GolImageDatabase` | accessors: any images, find by name, count, set an image's colour key / flags / name, get/set `next` | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.16GolImageDatabase -> _vt.16GolImageDatabase`, `_._16GolImageDatabase -> _._16GolImageDatabase`,
  `__16GolImageDatabase -> __16GolImageDatabase`; `func_80121214` scope `static` (the compiler's local
  `_._18GolTrackTextParser`, like `gol_bounding_volume`'s `func_80120B94`).
- Until the destructor is renamed, the TU defines `_._16GolImageDatabase` as an assembler alias of
  `_._16GolImageDatabase`, because `n64_tiled_surface_set`'s asm destructor calls it: delete the alias with the
  rename.
