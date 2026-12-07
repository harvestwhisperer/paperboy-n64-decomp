# src/seg3/world — World, the world read from a `.wdb` description

## Summary
- Purpose: `World` (vtable `_vt.5World`, 22 slots), the base of main's scene class
  `N64Scene` (n64_scene). `vfunc6(device, name, binary, f)` reads `name`.wdb (a
  `GolBinParser`, else the text parser `GolTrackTextParser`): blocks 0x27..0x2D and 0x40, 0x3D are
  lists of 8-character resource names (textures, material sets, animation sets, models, material
  tables, .sdf, .bdf, bounding volumes, .maf); 0x2E/0x2F/0x30/0x41 placed objects
  (`World_Object`, 0x64 bytes: entities, animated entities, `GolBspModelEntity` entities,
  bounded entities); 0x37 billboards; 0x43 cameras; 0x48/0x49 ambient and directional lights.
  Then the subclass allocates and loads the resources (`vfunc3`/`vfunc4`), `vfunc2` allocates
  the objects (heap `gWorldHeapId`), `build__5World` builds them from the description (models,
  material tables, skeletons, animation sets, positions, .maf track bindings, name tables), and
  `vfunc1` frees the description. `vfunc7` frees everything. The rest: per-frame update
  (`update__5Worldl`), mirroring in y (`mirrorY__5World`), drawing (`draw__5World`), camera aspect
  (`setAspect__5Worldf`), and the getters at the end (counts, item i, lookup by name).
- Strings: `""` (assert), `".wdb"`.
- Data owned: `.rodata` the literals and jump tables of the loaders, the local copy of
  `_vt.18GolTrackTextParser` (`D_8012CE90`), `_vt.5World` (`_vt.5World`), the `1.0f` of the
  inline `clear__5World`, then a junk word (`pad/seg3_8012CFFC`, 0x4F000000); `.data` the heap
  id `gWorldHeapId` (-1; set by `World_SetHeapId` from the seg3 loader `loadSeg3__9GameState`), still asm.
- Types: `World` and its description records `World_Object`, `_Binding`,
  `_Billboard`, `_Camera`, `_Light` (`include/types/world.h`, moved out of
  `n64_scene.h`; `#pragma interface`, this TU has the `#pragma implementation`).
  Stand-ins for W1's classes: `Unk_801476D4` (directional_light's directional light),
  `MaterialAnimTrack` (material_anim_track's material animation track).
- Emission: the getters, the constructor and `clear__5World` are `inline` in the `.cpp`,
  defined before every caller, and `#pragma implementation` emits them after the vtables in
  reverse order of definition. `types/gol_text_parser.h` is included between the getters and the
  constructor: the text parser's implicit destructor (`func_80147398`) is emitted there, and its
  vtable copy before `_vt.5World`. A loop that hoists `1.0f` into `$f20`
  (`readCameras__5WorldP13GolFileParser`) needs the constant in a local.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__5WorldP15GolRenderDevicePCclf` | slot 6: load `name`.wdb, build the world | vtable | matching | `load` |
| `freeDescription__5World` | slot 1: free the description | vtable, `vfunc6` | matching | |
| `release__5World` | slot 7: free everything, clear | vtable, dtor, n64_scene | matching | |
| `readEntities__5WorldP13GolFileParser` | block 0x2E: entities | `vfunc6` | matching | |
| `readAnimEntities__5WorldP13GolFileParser` | block 0x2F: animated entities | `vfunc6` | matching | |
| `readBspModels__5WorldP13GolFileParser` | block 0x30: `GolBspModelEntity` entities | `vfunc6` | matching | |
| `readBoundedEntities__5WorldP13GolFileParser` | block 0x41: bounded entities | `vfunc6` | matching | |
| `readBillboards__5WorldP13GolFileParser` | block 0x37: billboards | `vfunc6` | matching | |
| `readCameras__5WorldP13GolFileParser` | block 0x43: cameras (a look-at point becomes a direction) | `vfunc6` | matching | |
| `readAmbientLights__5WorldP13GolFileParser` | block 0x48: ambient lights | `vfunc6` | matching | |
| `readDirectionalLights__5WorldP13GolFileParser` | block 0x49: directional lights | `vfunc6` | matching | |
| `allocObjects__5World` | slot 2: allocate the objects | vtable, `vfunc6` | matching | |
| `build__5World` | build the objects from the description | `vfunc6` | NON_MATCHING tier 2 | |
| `setUpCamera__5WorldUlP13GolCameraBase` | set camera i up | `build__5World` | NON_MATCHING tier 1 | |
| `update__5Worldl` | advance tracks, entities, cameras by `dt` | (none in the ROM) | matching | |
| `mirrorY__5World` | mirror the world in y | (none in the ROM) | NON_MATCHING tier 1 | |
| `setLoadTextureImages__5Worldl` | slot 22: set gol_texture_set's heap id | vtable | matching | |
| `World_SetHeapId` | set the heap id `gWorldHeapId` | seg3 loader (game_state) | matching | |
| `setAspect__5Worldf` | set every camera's aspect | movie_set | matching | |
| `draw__5World` | draw (slots 8..11 when there is something to draw) | (none in the ROM) | matching | |
| `bindBillboardTrack__5WorldP12N64BillboardP15World_Billboard` | bind a billboard's .maf track | n64_scene | matching | |
| `bindEntityTracks__5WorldP14GolModelEntityP12World_Object` | bind an entity's .maf tracks (inlined thrice into `build__5World`) | (none in the ROM) | NON_MATCHING tier 1 | |
| `readBindings__5WorldP13GolFileParserPP13World_BindingPUl` | read a placed object's track bindings | the block readers | matching | |
| `readMafNames__5WorldP13GolFileParser`..`readTextureNames__5WorldP13GolFileParser` | name lists 0x3D, 0x40, 0x2D..0x27 | `vfunc6` | matching | |
| `_._5World` | destructor | vtable, n64_scene | matching | |
| `clear__5World` | clear (inline; inlined into `vfunc7`) | ctor | matching | |
| `__5World` | constructor (inline) | n64_scene | matching | |
| `func_80147398` | local copy of `_._18GolTrackTextParser` | local vtable | matching | (static) |
| `getEntityDesc__5WorldUlP12World_Object`..`isLoaded__5World` | getters (inline): entity description i, .maf name i, light/ambient i, lookups by name in the five name tables, object i of each array, the counts, loaded | other TUs' copies | matching | |

## Open questions
- `unk90` (vfunc6's float argument; 1.0 when cleared) is not read here.
- Block 0x30's objects (`unk58`, `GolBspModelEntity`, a model and a .bdf tree) and the `.sdf`/`.bdf`
  lists keep placeholder names.
- The per-slot arrays of `World_Object` have one entry (`N_ANIM_SLOTS`); the readers
  advance the slot index without a bound check.

## Reported to the coordinator
- Renames: `_vt.5World -> _vt.5World` (auto, the compiled vtable's name).
- Proposed class name: `World` -> a world class (tentative: the `.wdb` extension it loads).
- `GolModelEntity::overrideAnim` holds a `GolModelMaterialTable*` (the material-table override,
  scene `vfunc16`), set with a cast here; `GolBoundedEntity +0x68` (`pad68`) is a
  `GolModelMaterialTable*` too.
- `MaterialAnim::tracks` (+0x08) is its track array (`MaterialAnimTrack`, 0x18 bytes each);
  `update__12MaterialAniml(s32 dt)` added to the class.
