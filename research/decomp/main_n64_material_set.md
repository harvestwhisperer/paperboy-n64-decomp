# src/main/n64_material_set — N64MaterialSet, a material set on the device's resource list

## Summary
- Purpose: `N64MaterialSet`, a render-device resource (seg2 base `GolMaterialDatabase`, vtable
  `_vt.19GolMaterialDatabase` in `gol_material_database`, a node of `GolRenderDevice`'s list 0 like `GolTiledSurfaceSet`) holding
  `count` materials (`N64Material`: a `GolMaterial` with a loaded flag, methods in
  `n64_material`). Slot 3 releases them, 4 unloads all, 6 allocates, 7 loads material i, 11 returns
  material i; slot 5 calls the base's `loadMaterials__19GolMaterialDatabase`.
- Data owned: `.rodata` `""` (`D_80002BC0`, literal), `_vt.14N64MaterialSet` (`_vt.14N64MaterialSet`, 11
  slots), the local copy of `_vt.12Unk_80002C28` (`D_80002C28`, static: 1 slot, the implicit
  destructor), then junk (`pad/main_80002C38`; us junk reads as a slot `open__9GolStreamPCcll`,
  pal junk is `\r\n` text). `.data` `gMaterialSetHeapId` (`-1`): the heap the array comes from, set by
  `N64MaterialSet_SetHeapId` (called from `pak_note_name`).
- Types: `N64Material`, `GolMaterialDatabase` (seg2 base, modelled here: device 0xC, next 0x10,
  unk14, count 0x18; ctor `__19GolMaterialDatabase`) and `N64MaterialSet` in
  `include/types/n64_material_set.h`.
- Versions: identical code; the junk after the element vtable differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `loadMaterial__14N64MaterialSetUl` | slot 7: loads material i | vtable | matching | |
| `getMaterial__14N64MaterialSetUl` | slot 11: material i | vtable | matching | |
| `N64MaterialSet_SetHeapId` | sets the heap id `gMaterialSetHeapId` | `pak_note_name` | matching | static `SetHeap` |
| `clear__14N64MaterialSet` | slot 3: `delete[]` the materials, then the base's slot 3 | vtable, dtor | matching | |
| `reloadMaterials__14N64MaterialSet` | slot 5: the base's `loadMaterials__19GolMaterialDatabase` | vtable | matching | |
| `unloadMaterials__14N64MaterialSet` | slot 4: unloads every material | vtable | matching | |
| `allocMaterials__14N64MaterialSet` | slot 6: `new N64Material[count]` on heap `gMaterialSetHeapId` | vtable | matching | |
| `_._14N64MaterialSet` | destructor | vtable | NON_MATCHING tier 1 (matches; needs its rename) | `_._14N64MaterialSet` |
| `__14N64MaterialSet` | constructor | | matching (asm label) | `__14N64MaterialSet` |
| `func_8002EAD8` | local copy of `N64Material`'s implicit destructor | element vtable | matching (static) | |

## Reported to the coordinator
- Renames: `_vt.14N64MaterialSet -> _vt.14N64MaterialSet`, `_._14N64MaterialSet -> _._14N64MaterialSet`,
  `__14N64MaterialSet -> __14N64MaterialSet` (auto). Then drop the `asm(".set ...")` and the dtor's
  `#ifdef`, and the ctor's asm label.
- seg2 classes modelled here (no owner this pass): `GolMaterialDatabase` (gol_material_database). It and
  `_vt.16GolImageDatabase`'s class (gol_image_database, base of `N64TiledSurfaceSet`) are both `GolTiledSurfaceSet` nodes; once
  seg2 is decompiled they should share that base.
