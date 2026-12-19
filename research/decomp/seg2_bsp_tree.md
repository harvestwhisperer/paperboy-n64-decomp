# src/seg2/bsp_tree — BspTree (the .bdb BSP tree)

## Summary
- Purpose: `BspTree` (vtable `_vt.7BspTree`, 0x2C bytes): a BSP tree of the scene read from a text
     or binary `.bdb` file (`vfunc2`): token 0x27 the nodes (`readNodes__7BspTreeP13GolFileParser`: 0x28 a split
     plane with parent/front/back indices, 0x29 a leaf with a bounding-box index and a
     visible-leaf range), 0x2A the leaf bounding boxes (six floats, `readBounds__7BspTreeP13GolFileParser`), 0x2B the
     visible-leaf index list (`readVisList__7BspTreeP13GolFileParser`). The culling functions find the leaf a point is
     in (marking each split's side with the pass number `pass`), then walk back up and down the
     other sides that pass a test, linking leaves into a front-to-back list through the leaf
     part of the node (offset 4: next/prev at 0xC/0x10, clip flag at 0x1A): `cullFrustum__7BspTreeP11FrustumDataPP12BspTree_LeafT2` for a
     frustum (near-plane corners, and `Frustum_TestBox` per leaf box; with a visible-leaf list it
     uses `cullFrustumVis__7BspTreeP11FrustumDataP12BspTree_NodePP12BspTree_LeafT3` instead), `cullToPoint__7BspTreeP5Vec3fT1PP12BspTree_LeafT3` for a second point, `cullSphere__7BspTreeP5Vec3ffPP12BspTree_LeafT3` for a
     sphere, `cullPoints__7BspTreeP5Vec3fUl`/`cullPointsTo__7BspTreeP5Vec3fUlPP12BspTree_LeafT3` for a set of points. `mirrorY__7BspTree` mirrors it in
     y. The arrays come from the heap `gBspTreeHeapId` selects (`BspTree_SetHeapId`). Constructed by
     `n64_platform`/`n64_scene` (`new` of 0x2C bytes); `n64_render_context`'s `N64RenderContext::vfunc36`
     culls an `GolBspModelEntity`'s tree (its `unk84`) with `cullFrustum__7BspTreeP11FrustumDataPP12BspTree_LeafT2`.
- Strings: `""` (assert), `".bdb"`.
- Data owned: `.rodata` `D_800BCBD0` (`""`, a literal), `.bdb`, the compiler's local copy of
  `_vt.18GolTrackTextParser` (`D_800BCBE0`), `_vt.7BspTree` (atlas `_vt.7BspTree`); `.data`
  `gBspTreeHeapId` (`-1`).
- Types: `BspTree`, `BspTree_Node`, `BspTree_Leaf`, `BspTree_Bound` in
  `include/types/bsp_tree.h`.
- Versions: identical.

## TU boundary
- The TU ends after its deferred bodies: `func_8011F014` (the compiler's local
  `_._18GolTrackTextParser`) and the inline accessors `getLast__7BspTree`…`isLoaded__7BspTree`. The
  `GolBoundedEntity` functions after them are `gol_bounded_entity` (cut at ROM 0xE7450, pal 0xE7650):
  a deferred body can't precede ordinary ones of the same TU. With the cut, `vfunc2` and the
  whole tail match (accessors defined `inline` before the parser's header is included, in reverse
  order).

## Build flag
- Built `-O3`: the functions from `BspTree_SetHeapId` on stand in reverse order, the accessors after the compiler's copy of the parser's
  destructor (they are written before its header is included).

## The traversals
- One loop, not two: the walk starts with `n = &nodes[tail->parent]` before the loop and again where a leaf is linked. A second loop
  level changes the weight of the references and with it the float registers of the plane tests.
- The pass-8 drafts had the logic right (comparisons, loop starts, which side is marked when). `cullSphere` marks both sides of a split the
  sphere does not cross, so the other side is never visited.
- `FrustumNearData::header` (`gol_camera_base.h`) is the eye's position: `cullFrustum` tests it and the four corners after it as one
  `Vec3f` array, in the order 1, 4, 2, 3.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__7BspTreePCcl` | `vfunc2`: read from a file | vtable | matching | |
| `readNodes__7BspTreeP13GolFileParser` | read the nodes | `vfunc2` | matching | |
| `readBounds__7BspTreeP13GolFileParser` | read the leaf boxes | `vfunc2` | matching | |
| `cullFrustum__7BspTreeP11FrustumDataPP12BspTree_LeafT2` | frustum cull into a leaf list | `n64_render_context` | matching | |
| `cullToPoint__7BspTreeP5Vec3fT1PP12BspTree_LeafT3` | cull by a second point | | matching | |
| `cullSphere__7BspTreeP5Vec3ffPP12BspTree_LeafT3` | cull by a sphere | | matching | |
| `cullPoints__7BspTreeP5Vec3fUl`, `cullPointsTo__7BspTreeP5Vec3fUlPP12BspTree_LeafT3` | cull by a point set (into `first`/`last` / out parameters) | | matching | |
| `BspTree_SetHeapId` | sets the heap id | `pak_note_name` | matching | |
| `mirrorY__7BspTree` | mirror in y | `gol_bsp_model_entity` | matching | |
| `cullFrustumVis__7BspTreeP11FrustumDataP12BspTree_NodePP12BspTree_LeafT3` | frustum cull through the leaf's visible-leaf list | `cullFrustum__7BspTreeP11FrustumDataPP12BspTree_LeafT2` | matching | |
| `release__7BspTree` | `vfunc3`: free everything | vtable, destructor | matching | |
| `readVisList__7BspTreeP13GolFileParser` | read the visible-leaf list | `vfunc2` | matching | |
| `_._7BspTree` | destructor | vtable | matching | `_._7BspTree` |
| `__7BspTree` | constructor | `n64_platform`, `n64_scene` | matching | `__7BspTree` |
| `func_8011F014` | local copy of `GolTrackTextParser`'s implicit destructor | local vtable | matching (emitted by the compiler) | (static) |
| `getLast__7BspTree`…`isLoaded__7BspTree` | accessors: last, first, node `i`, node count, has nodes (inline) | | matching | |

## Open questions
- None.

## Reported to the coordinator
- TU cut: `bsp_tree` at ROM 0xE7450 (`rayTest__16GolBoundedEntityP5Vec3fT1P11GolTriangleT1Pl`), `GolBoundedEntity`: done in pass 4.
- Renames (auto): `_vt.7BspTree -> _vt.7BspTree`, `_._7BspTree -> _._7BspTree`,
  `__7BspTree -> __7BspTree`; `D_800BCBE0`, `func_8011F014` scope `static`.
- `SortedTreeNode` (`types/render/gol_render_device.h`) is `BspTree_Leaf`, and
  `N64Model_NodeList` (`types/n64_model.h`: a count and 0x20-byte items) is `BspTree`
  (`nodeCount`, `nodes`): `n64_render_context` passes the same tree to both.
- `bsp_tree.h`'s `extern "C" cullFrustum__7BspTreeP11FrustumDataPP12BspTree_LeafT2(void*, ...)` is gone (it collided with the method in
  the drafts); `n64_render_context.cpp`'s `NON_MATCHING` draft of `vfunc36` now calls
  `((BspTree*)tree)->cullFrustum__7BspTreeP11FrustumDataPP12BspTree_LeafT2(...)` and includes `types/bsp_tree.h`.
