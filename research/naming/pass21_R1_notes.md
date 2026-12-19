# Pass 21, worker R1: render, surface, camera, scene, app

`pass21_R1_fields.tsv`: 111 fields (two are the embedded members `inner`, `subD0E8` of `N64App`, two `inner1`/`inner2` of
`N64DrawState`, eight `gol_camera_base.h` fields, a header no worker had). `pass21_R1_names.tsv`: 20 methods. The fields were checked with a script for a clash with a
member of the class, its bases or subclasses, with macros, and for a local or parameter of the new name where the field is used without
`this->`: none left. Line numbers are those of the tree on the day (the coordinator was editing it).

## Type changes
- `GolApp` 0x74 `renderSurface`: `s32` -> `GolSurface*` (with `getRenderSurface`): `N64App::openDisplay` stores `device->getSurface()` through a cast.
- `GolApp` 0x78 `renderDevice`: `s32` -> `GolRenderDevice*` (with `getRenderDevice` and `GameContext::getRenderDevice`): same function; about 35 users cast it back.
- `GolSurface` 0x1C `backPixels`: `u32` -> `u8*`: `lockBack` casts it to `u8*`, the constructor clears it.
- `GolAttachedSurface` 0x30 `attachedTo`: `void*` -> `GolSurface*`: `N64ZBuffer::allocate(s32, GolSurface* src)` stores `src`.
- `GolBspModelEntity` 0x84 `trees`: `void*` -> `BspTree*` (with `getTree`, `setModelTree`, `setFirstSlot`): `mirrorWithTrees` and `drawSortedModel` cast to it, `World::build` passes `getBspTree()`.
- `GolBoundedEntity` 0x68 `pad68`: `char[4]` -> `GolModelMaterialTable* materialTable`: `World::build` stores one through the helper `boundedTable` (world.cpp:1295), which then goes. The constructor does not clear it.
- `N64RenderContext` 0x348 `triangleVerts`: `u8[0x30]` -> `Vtx[3]`: `drawScreenTriangle` does `gSPVertex(gfx++, unk348, 3, 0)`; 0x348 is 8-aligned.
- `DrawCallback_Batch` 0x10 `unk10` is two things: in `vertexBatch` the index in `verts` of the first vertex (`transformVertices`), in `drawBatch` the model's triangle array (`N64Model::drawTransformed`: `(s32)faces->unk8`, a `GdbModelIndexArray::Indices*`). A union, or one struct per callback. Not named for that reason.
- `FrustumNearData` 0x00 `eye`: `f32[3]` -> `Vec3f`: four readers cast it (bsp_tree, gol_billboard, gol_animated_entity, gol_model_entity).
- `N64ZBuffer::allocate`'s first argument is the draw state cast to `s32` (n64_render_context `open`, `restore`); unused in the callee.
- `GolBillboard::getFrames` returns `void*`: it is the `GolModelMaterialTable*` `frames`.

## Unifications
- `SortedTreeNode` (gol_render_device.h) is `BspTree_Leaf` (bsp_tree.h): `drawSortedModel` gets its lists from `BspTree::cullFrustum` through casts. `next[2]` (0x0C) is `next`/`prev`, walked by index `back`, so the code needs the array form (or a union).
- `N64Model_NodeList` (n64_model.h) is the head of `BspTree` (`nodeCount`, `nodes`) and `N64Model_NodeList_Item` is `BspTree_Node` (0x20 bytes; `unk0` is `type`, 0 split = skipped): `drawSortedModel` passes the tree to `computeMaxDlSize`.
- `GolRenderDeviceCaps` (gol_material.h) is `GolRenderDevice` (its first word, `flags`): every caller of `importFrom` casts a device.
- `GolRect` and `Viewport` have the same layout and meaning (left, top, right, bottom; exclusive). No code passes one for the other, so this is optional.

## Names already given that the code contradicts (not `func_`, so not in the names file)
- `TiledSurface::rowCount` / `colCount` are swapped: `rowCount = (totalWidth - 1) / size + 1` (computeGrid) is the number of columns, `getAvgTileWidth` is `totalWidth / rowCount`, and `tileWidths` has `rowCount` entries. The `row` and `col` parameters of `getTile`, `setupTile`, `getTileSize` are swapped likewise (tiles are stored column by column). Swap the field names, the two getters and the parameters together, or leave all of it.
- `FrustumNearData::nearCorners` (0x0C) are the far corners and `FrustumData::farCorners` (0x3C) the near ones: `buildFrustum` and `buildWindowFrustum` write `out + 3..14` with `dir[2] = farClip` and `out + 15..26` with `dir[2] = nearClip`. No code uses either by name. The struct itself, `FrustumData::near`, `getFrustumNear` and `getCameraNearFrustum` are then "eye and far corners" (suggest `FrustumFarData`, `FrustumData::far`, `getFrustumFar`, `getCameraFarFrustum`).
- `GolBillboard::setFacing` / `clearFacing` / `hasFacing` -> `setAxis` / `clearAxis` / `hasAxis`: `N64Billboard::buildMatrix` takes the vector as the quad's up axis and turns the quad about it; loadResources' helper is already `Billboard_setAxis`.
- `GolBillboard::getViewDistance` / `setViewDistance` hold a squared distance (`testFrustum`: `radius < distSq`).
- `GolSurfaceFormat::bitWidthUnk10` / `ctzUnk10` -> `bitWidthMaskIntensity` / `ctzMaskIntensity`, with the field `maskIntensity`.
- `N64RenderContext::getBlendMode` / `setBlendMode` -> `getSrcBlend` / `setSrcBlend`, `getBlendParam` / `setBlendParam` -> `getDstBlend` / `setDstBlend`: `emitMaterial` fills the fields from `srcBlend` and `dstBlend`.
- `N64RenderContext::setCallbackVertexBase` sets `drawBatch.unk10`, which holds the triangle array, not a vertex base (uncalled).
- `N64RenderContext_isBillboard` (n64_render_context.cpp:107) and the local `billboard` of `emitModel` mean "lit": types 2 and 3 are `N64LitVertexArray` and `N64ColorNormalVertexArray` (`N64Model::create`), and the result switches G_LIGHTING. Suggest `N64RenderContext_isLit`, `lit`.
- `GolWorldEntity_FrustumResult::pad` is the model (LOD) index: `drawModel` passes `result.pad` to `emitModel` as the slot.
- `GolSurface::hdr` is its pixel format; `format` would read better (no member of that name in the family; check the locals `format` in gol_texture_set). Optional.

## Wrong or stale comments
- include/types/render/draw_state.h:113: "Surface177B0" is `GolDisplaySurface`; the slots it lists are `lock`, `swapBuffers`, `copyFrontToBack`, `allocate`, `release`.
- include/types/gol_surface.h:8-11: the TODO is done (the class is `GolSurface`; blit is slot 10, the raw blit slot 11); :76: `vfunc14`/`vfunc15` are `allocate`/`release`; :50-56: the comments name `unk18`, `unk22`, `unk1C`, `unk24`.
- include/types/render/gol_render_device.h:45, 208, 215: `vfunc42` is `drawModelEnvMappedAxes`, `vfunc37` `drawModelTransformed`.
- include/types/render/n64_offscreen_device.h:14: `vfunc69` is `attach`, `vfunc7` `close`.
- include/types/gol_bsp_model_entity.h:7: "an object per model slot that cullFrustum tests" is the slot's `BspTree`.
- include/types/n64_scene.h:23 (`vfunc3`/`vfunc4`: `allocResources`/`loadResources`); include/types/bsp_tree.h:49 (`vfunc2`: `load`).
- include/types/gol_camera_base.h:10: "w/h hold the right/bottom edges" predates the field names; the next line says it right.
- src/main/n64_render_context.cpp:106: "camera-facing (types 2 and 3)" -> "lit (types 2 and 3: the arrays with normals)".
- src/main/n64_tiled_surface.cpp:116-118: "the colour unk46" is `color`; "Only while the surface is shown (flags & 8)": flag 8 is "textured" (`GolMaterial`'s bits).
- src/seg2/bsp_tree.cpp:191: "a corner of the near plane reaches" -> the far plane: `eye[1..4]` are the corners at 0x0C.
- include guards still with old names: bsp_tree.h (`TYPES_UNK_800BCC90_H`), n64_offscreen_device.h (`TYPES_RENDER_UNK_80003560_H`), n64_billboard.h (`SCENE_UNK_800031C0_H`), n64_skeleton.h (`SCENE_UNK_80003140_H`).
- research/decomp/main_gol_app.md, main_n64_app.md: `Unk_8000C780` (`unk70`) is `N64DrawState`; the open question is settled.
- research/decomp/main_tiled_surface.md, open questions: `color` and the flag bits 0x38 have a user now, `N64TiledSurface_DrawRegion`.

## The game's own bugs (worth a comment, not a rename)
- `GolDrawState::isDitherFilter` tests 0x40, the gamma-dither bit, like `isGammaDither`; the dither filter is 0x80 (`enableDitherFilter`, `applyViFeatures`). Uncalled.
- `GolCameraBase::buildWindowFrustum` stores the full far width and height in the fields where `buildFrustum` stores the halves.
- `N64Model::computeMaxDlSize` sizes the whole command list once per leaf instead of the leaf's run.

## Fields left
- `GolApp::unk88`: an object with one virtual that `func_8000C74C` calls if set; never set. `GolApp::unk98`: only cleared, and read by the uncalled `func_8000CA60`.
- `N64App::unk11AAC`, `N64Platform::unk4`, `N64Camera::unk274`, `GolRenderDevice::unk28`, `N64RenderContext::unk344`, `BspTree_Leaf::unk8`: no access.
- `N64App::sub11898`: a `HeapPool` nothing uses.
- `GolBoundedEntity::unk6C`: only cleared. `GolDisplaySurface::unk34`: only cleared; two uncalled getters test bits 1 and 2.
- `GolRenderDevice::unk114`: four bytes `vfunc48` copies in, with flag 0x80000 (`vfunc49` clears it); no caller and no reader. Probably a colour override, next to the alpha override slots.
- `N64OffscreenDevice_BeginArgs::unk0..8`: passed by value, unread; `beginFrame` has no caller.
- `N64RenderContext` `frameFlags` bits 2 and 4: set by `beginSceneOnTarget` (scene flag 2) and `vfunc53`/`vfunc54`, never tested.

## `func_` rows and slots left
- `GolApp`: flags 8, 0x100, 0x4000 (with its setter and clearer) and draw-state flag 0x2000: bits nothing reads or explains. `0x58`, the game's display flags, sets 8, but only the uncalled `func_8000CAF0` tests it.
- `GolDrawState` `func_80016AB8`..`func_80016B00`: bits 0x80000, 0x40000, 0x10000, 0x400, 0x2000, 0x200: never set.
- `GolCommonDrawState::vfunc11`..`vfunc33`: 23 constant answers (0, 1, 0x10), no callers: capability queries of the PC engine.
- `GolRenderDevice` `func_80026AB8` (0x1000), `func_80026AC4` (0x800), `func_8002694C` (0x20000), `func_8002695C` (0x10000), `func_8002693C` (0x40000, set and cleared by slots 18, 19), `func_8002692C` (0x80000, slots 48, 49): meaning unknown.
- `GolRenderDevice` slots 14-21, 25, 33, 38, 40, 48, 49, 51, 52, 54: no callers but `N64OffscreenDevice`'s forwarding. With callers, but empty or without effect: 50 (drawWorld, under `gCheatCodes->unk23C`), 53 (drawWorld, before the objects), 59 (`Movie::draw`, argument 4), 68 (returns 0; 1 would set texture flag 0x40, which nothing tests).
- `GolSurface::vfunc7`, `vfunc12`: empty, not overridden, not called. `func_8001679C`: surface flag 4, never set.
- `N64Skeleton::vfunc12` (`func_80037C4C`), `N64App::vfunc11` (`func_8000CCA8`): empty, not called.
- `func_80125850`..`func_80125870` (empty_virtuals) and `game_component`'s twelve: the coordinator's classes. `func_8000CB14`, `func_8003947C`, `func_8011F014`, `func_80120B94`, `func_8002EAD8`, `func_80037824`: local copies.
- `func_8002EB00`/`func_8002EB08`: already `unload`/`load` in the coordinator's tree; the callers support both names.
