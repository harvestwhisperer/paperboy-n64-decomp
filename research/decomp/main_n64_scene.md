# src/main/n64_scene — N64Scene, the game's scene resources (.tdf/.mdf/.adf/.gdf/...)

## Summary
- Purpose: `N64Scene` derives from a seg3 scene class (`World`, vtable
  `_vt.5World`, world) that reads a scene description: per kind of resource a count and
  a table of 8-character names (0x08..0x7C), and arrays of entities (0x98 `GolModelEntity`s,
  0x9C `GolAnimatedEntity` animated entities, 0xA0 0x88-byte items). This class allocates
  (`vfunc3`), loads (`vfunc4`: name + ".tdf", ".mdf", ".adf", ".gdf", ".sdf", ".bdf", ".maf"),
  frees (`vfunc7`) and draws (`vfunc8..11`) them, and returns item i of each array
  (`vfunc12..21`). Arrays: texture sets (`N64TextureSet`, .tdf), material sets
  (`N64MaterialSet`, .mdf), animation sets (`GolAnimationTable`, .adf), models (`N64Model`, .gdf),
  material tables (`GolModelMaterialTable`, .gdf), `N64Skeleton` (.sdf), seg2 `BspTree`
  (.bdf), billboards (`N64Billboard`), seg3 `MaterialAnim` (.maf), cameras (`N64Camera`).
  Each loads through a virtual `(device?, name, useBinaryParser)` (`World::unk4` is the
  binary-parser flag, as `GolModelMaterialTable::load__21GolModelMaterialTableP15GolRenderDevicePCcl` shows). Billboards come from
  0x38-byte descriptions (`World_Billboard`): an animated one (flags 4) takes its frames
  from material table `frameTable` (so `GolBillboard`'s frame list is a
  `GolModelMaterialTable`), the others the sprite material named by the description
  (`GolRenderDevice::findMaterial__15GolRenderDevicePCc`, else " sprite material not found").
- Strings: the extensions above and " sprite material not found" (`vfunc4`).
- Data owned: `.rodata` `""`, the strings, `_vt.8N64Scene` (22 slots).
- Emission: built `-O3` (`O3_SRCS`), the whole TU is C++. `allocResources__8N64Scene`, `loadResources__8N64Scene` and `release__8N64Scene` are over the
  inlining limit and come out in place; the rest follows in reverse source order.
- Types: `World` (seg3 base, fields this TU uses), `World_Billboard` and
  `N64Scene` (arrays typed) in `include/types/n64_scene.h`; `MaterialAnim` (seg3,
  `include/types/material_anim.h`) and `BspTree` (seg2), minimal; `gWorldHeapId` (seg3's
  scene heap id) declared in a new `src/seg3/world.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `allocResources__8N64Scene` | slot 3: allocate every resource array (`new T[count]` on heap `gWorldHeapId`) | matching |
| `loadResources__8N64Scene` | slot 4: load each resource from `name` + extension; set up the billboards | matching |
| `release__8N64Scene` | slot 7: base cleanup (`release__5World`), then `delete[]` every array | matching |
| `drawBillboards__8N64SceneP15GolRenderDevice` | slot 11: device slot 45 on every billboard | matching |
| `drawAnimEntities__8N64SceneP15GolRenderDevice`/`drawEntities__8N64SceneP15GolRenderDevice` | slots 10/9: draw the animated entities / entities | matching |
| `drawBspModels__8N64SceneP15GolRenderDevice` | slot 8: device slot 36 on every 0x88-byte item | matching |
| `getCamera__8N64SceneUl`…`getTextureSet__8N64SceneUl` | slots 21..12: item i of each array | matching |
| `_._8N64Scene` | destructor | matching |
| `__8N64Scene` | constructor | matching |

## Pass 13
- `loadResources__8N64Scene`'s billboard loop indexes `billboardDescs[i].field` at each use (a pointer to the element adds the base the
  other way round); the two calls on a billboard are inline helpers; one counter serves all nine loops.

## Reported to the coordinator
- seg3 `_._5World` is `_._5World` (base destructor; then this TU's dtor matches),
  `__5World` its constructor (asm label used here).
- Pass 3: seg2 `GolMaterialDatabase::vfunc8` (`load__19GolMaterialDatabaseP15GolRenderDevicePCcl`) and `GolSkeletonBase::vfunc5`
  (`load__15GolSkeletonBasePCcl`) are the loaders `(device, name, useBinaryParser)` / `(name, useBinaryParser)`;
  `BspTree` (vtable `_vt.7BspTree`: dtor `_._7BspTree`, load `load__7BspTreePCcl`) and seg3
  `MaterialAnim` (vtable `_vt.12MaterialAnim`: dtor `_._12MaterialAnim`, load `load__12MaterialAnimP15GolRenderDevicePCcl`) are minimal
  headers for their owners to extend; seg3 `bindBillboardTrack__5WorldP12N64BillboardP15World_Billboard` is `World`'s billboard
  setup `(N64Billboard*, World_Billboard*)`.
