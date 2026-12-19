# src/main/n64_model — N64Model (a vertex-array model) and textured-quad drawing

## Summary
- Purpose: `N64Model`, a `GolModelBase` drawn from one vertex array (`vertices`, also
  stored in `GolModelBase::unkC`): slots 4/5/6 read an `N64TexVertexArray` / `N64ColorVertexArray` /
  `N64LitVertexArray` from the model file (parse error 0x12 if one exists), slot 9 creates one of
  type 1/2/3 (`N64TexVertexArray`, `N64LitVertexArray`, `N64ColorNormalVertexArray`) with materials and a command
  list, slot 10 frees it. `dlSize`/`maxDlSize` count the display-list commands the command
  list needs (words with bits 28-30: 0 triangles, 1 strip of n, 4 material (35), 5, 6 end).
  The first six functions turn the command list into a display list (`N64RenderContext` calls
  them): a modelview matrix, then per command `gSPVertex` (0: start, slot, count), triangles
  (1: one `G_TRI1` for an odd count, then index pairs already laid out as `G_TRI2` words shifted
  right one bit, written as one 64-bit shift), a material (4, `N64RenderContext::emitMaterial__16N64RenderContextP11GolMaterialPP3Gfx`),
  a bone matrix (5), end (6). Variants: plain (`buildDisplayList__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxP12GolModelBase`), texture-scrolled
  (`buildDisplayListScrolled__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxP12GolModelBaseff`: `gSPModifyVertex` ST per loaded vertex, offset by the scroll scaled 127 x 32
  and shifted to the texture's size), skinned (`buildSkinnedDisplayList__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxT3UlP12GolModelBase`; `buildSkinnedDisplayListProj__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxN23UlP12GolModelBase` also loads a
  projection matrix per bone), skinned and scrolled (`buildSkinnedDisplayListScrolled__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxT3UlP12GolModelBaseff`), one BSP node's run
  (`buildNodeDisplayList__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxP12GolModelBaseP14SortedTreeNode`, `SortedTreeNode::first/count`). `drawTransformed__8N64ModelP16N64RenderContextP12GolModelBase` runs the command list on
  the render context instead (software path: `transformVertices__16N64RenderContextlUll` etc.).
- Data owned: `.rodata` the asserts' `""`, the literals 127/32 of the two scrolled builders, `_vt.8N64Model` (17 slots;
  the 18th-looking word in us is junk, pal has the same layout: `pad/main_80002CE8`).
- Built `-O3`, whole: the six builders in place, `drawTransformed` to `getDlSize` the reversed tail. The asserts' `""`
  comes first because the constructor, `load`, `create` and the vertex readers stand before the builders in the source.
- `buildSkinnedDisplayListScrolled` reserves `dlSize` commands only; `buildDisplayListScrolled` adds four per vertex for its
  `gSPModifyVertex` commands. The ROM's own omission.
- Types: `N64Model` (`vertices` is an `N64VertexArray`, the base of all four vertex arrays), `N64Model_NodeList` in
  `include/types/n64_model.h`; `SortedTreeNode::first/count`, `DrawCallback_Batch::material`
  (`include/types/render/gol_render_device.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `buildDisplayList__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxP12GolModelBase` | display list of the command list, with matrix `m` | matching |
| `buildDisplayListScrolled__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxP12GolModelBaseff` | the same with the texture scrolled by (s, t) | matching |
| `buildSkinnedDisplayList__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxT3UlP12GolModelBase` | skinned: bone commands load bone matrices | matching |
| `buildSkinnedDisplayListProj__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxN23UlP12GolModelBase` | skinned, a second (projection) matrix per bone | matching |
| `buildSkinnedDisplayListScrolled__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxT3UlP12GolModelBaseff` | skinned and scrolled | matching |
| `buildNodeDisplayList__8N64ModelP16N64RenderContextP14N64DisplayListP3MtxP12GolModelBaseP14SortedTreeNode` | one BSP node's run of the command list | matching |
| `drawTransformed__8N64ModelP16N64RenderContextP12GolModelBase` | runs the command list on the render context | matching |
| `computeMaxDlSize__8N64ModelP17N64Model_NodeList` | largest display-list size over a set's used entries | matching |
| `computeDlSize__8N64ModellUl` | display-list size of the command list | matching |
| `readLitVertices__8N64ModelP13GolFileParser`/`readColorVertices__8N64ModelP13GolFileParser`/`readTexVertices__8N64ModelP13GolFileParser` | slots 6/5/4: read a vertex array | matching |
| `free__8N64Model` | slot 10: free the vertex array, then the base's | matching |
| `create__8N64ModelP15GolRenderDeviceUsllUlUl` | slot 9: set up an empty model (materials, vertex array of `type`, faces, commands) | matching |
| `load__8N64ModelP15GolRenderDevicePCcl` | slot 8: load, then bounds and `dlSize` | matching |
| `_._8N64Model` | destructor | matching |
| `__8N64Model` | constructor | matching |
| `getVertices__8N64Model`/`getMaxDlSize__8N64Model`/`getDlSize__8N64Model` | accessors | matching |

## Reported to the coordinator
- Renames: `_vt.8N64Model -> _vt.8N64Model`, `_._8N64Model -> _._8N64Model`,
  `__8N64Model -> __8N64Model`; then drop the aliases and the dtor's `#ifdef`.
- `GolModelBase::vfunc9` takes `(GolRenderDevice*, u16 type, s32 vertexCount, s32 faceCount,
  u32 commandCount, u32 materialCount)` (`create__8N64ModelP15GolRenderDeviceUsllUlUl`, written as a free function).
