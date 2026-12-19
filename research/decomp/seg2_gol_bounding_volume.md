# src/seg2/gol_bounding_volume — GolBoundingVolume

## Summary
- Purpose: `GolBoundingVolume` (Lego Racers name, tentative; paperboy-n64
  `src/gol_bounding_volume.cpp`), a BSP collision volume: nodes (plane + face range + two
  children, `0xFFFF` solid / `0xFFFE` empty leaf), faces (three vertex indices + material),
  a vertex array (`GdbVertexArray`) and a material table. `vfunc2` loads it from a text or
  binary (`.bvb`) file; `rayTest__17GolBoundingVolumeP5Vec3fT1P11GolTriangleT1PlPf` ray-tests a segment with an explicit stack,
  `resolveHit__17GolBoundingVolume` resolves the hit face and plane, `containsPoint__17GolBoundingVolumeP5Vec3f` tests a point,
  `computeDepth__17GolBoundingVolume` measures the tree depth for the stack, `mirrorY__17GolBoundingVolume` mirrors it in y.
- Strings: `""` (the assert message after a failed `new`), `".bvb"`.
- Data owned: `.rodata` the two strings, the compiler's local copy of `_vt.18GolTrackTextParser`
  (`D_800BCCC0`, static), `_vt.17GolBoundingVolume`, the literal `1/2^30`, then junk
  (`pad/seg2_800BCD94`); `.data` `gBoundingVolumeHeapId` (allocation heap id, `-1`), then junk
  (`pad/seg2_801295B4`); `.bss` four static scratch vectors (`sRayDelta`…`sHitNormal`).
  A TU with no `INCLUDE_ASM` left takes `.data`/`.bss` from its object (`tools/sect_split.py`),
  so they are defined in the C++ here.
- Types: `BspNode`, `BspFace`, `GolTriangle`, `BspStackEntry` moved from paperboy-n64's `.cpp`
  into `include/types/gol_bounding_volume.h`; the text parser `GolTrackTextParser` and its base
  `GolTextParser` (paperboy-n64 `JabiruParrot`/`OtherBird`) in the new
  `include/types/gol_text_parser.h`: the local vtable here equals `_vt.18GolTrackTextParser` but for
  the destructor slot (each TU's own copy), so paperboy-n64's Lorikeet, Rosella, Corella and
  JabiruParrot are one class.
- Calls `__assert` (paperboy-n64 `__assert`; new atlas row, `src/main/pak_note_name.h`),
  `Heap_PushId`/`Heap_PopId` (select/restore the heap, `src/main/heap_pool_global.h`),
  `tri_contains_point` (point-in-triangle) and `vec3_normalize` (normalize).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__17GolBoundingVolumeP15GolRenderDevicePCcl` | `vfunc2`: load from a file (tokens 0x27 materials, 0x34 vertices, 0x2D faces, 0x8B/0x8E nodes) | vtable | matching | |
| `readNodes__17GolBoundingVolumeP13GolFileParser`, `readNodesFixed__17GolBoundingVolumeP13GolFileParser` | read the nodes (float / fixed-point normals) | `vfunc2` | matching | |
| `rayTest__17GolBoundingVolumeP5Vec3fT1P11GolTriangleT1PlPf` | segment ray test | `GolBoundedEntity::rayTest__16GolBoundedEntityP5Vec3fT1P11GolTriangleT1Pl` | matching | |
| `computeDepth__17GolBoundingVolume` | tree depth | `vfunc2` | matching | |
| `mirrorY__17GolBoundingVolume` | mirrors nodes, vertices and winding in y | | matching | |
| `BoundingVolume_SetHeapId` | sets the allocation heap | | matching | |
| `dot__7BspNodeP5Vec3f`…`setNormal__7BspNodeP5Vec3f` | `BspNode::dot`/`getNormal`/`setNormalFromInt`/`setNormal` (static copies) | | matching | |
| `containsPoint__17GolBoundingVolumeP5Vec3f` | point inside test | | matching | |
| `resolveHit__17GolBoundingVolume` | hit point, face and plane of a crossing | `rayTest__17GolBoundingVolumeP5Vec3fT1P11GolTriangleT1PlPf` | matching | |
| `readFaces__17GolBoundingVolumeP13GolFileParser`, `readVertices__17GolBoundingVolumeP13GolFileParser` | read the faces / the vertex array | `vfunc2` | matching | |
| `release__17GolBoundingVolume` | `vfunc3`: frees everything | vtable, destructor | matching | |
| `reset__17GolBoundingVolume` | clears the fields | constructor | matching | |
| `_._17GolBoundingVolume`, `__17GolBoundingVolume` | destructor, constructor | | matching | |
| `func_80120B94` | local copy of `GolTrackTextParser`'s implicit destructor | local vtable | matching | |
| `getVertices__17GolBoundingVolume`…`isLoaded__17GolBoundingVolume` | accessors | | matching | |

## Reported to the coordinator
- New row `__assert` (pak_note_name): a function splat had folded into `Error_Halt`; it
  regenerates `src/main/pak_note_name.cpp`'s stubs. paperboy-n64 names it `__assert`.
- `include/types/gol_text_parser.h` is new; W6's TUs (`cmb_model_part_track_data`, `gol_model_material_table`, `gol_model_base`) use the
  same two classes.
