# src/main/n64_render_context — N64RenderContext, the N64 render device

## Summary
- Purpose: `N64RenderContext : GolRenderDevice` (paperboy-n64's name; 0xCD50 bytes), the device
  the N64 draw state (`N64DrawState::inner2`) renders through. It builds F3DEX2 display lists in
  two `N64DisplayList` buffers (`dl[frame]`), submits each frame as an `OSScTask` (`task[frame]`:
  rspboot + F3DEX2.NoN fifo, fifo buffer `sRspFifoBuffer`, yield buffer `sRspYieldBuffer`) to the
  scheduler's command queue and counts tasks in flight (`tasksPending`, `doneQueue`).
  - Frame: `vfunc23`/`beginSceneOnTarget__16N64RenderContextlP10GolSurfaceP13GolCameraBaseP9ColorRGBA` begin (wait for a free task, `setupFrame__16N64RenderContextlP10GolSurfaceP13GolCameraBaseP9ColorRGBA`: z-buffer clear
    through `zbuffer` (`N64ZBuffer`), colour image, optional fill, RSP/RDP init, camera,
    render-state caches), `vfunc60` ends and submits, `vfunc61` waits for all tasks.
  - Camera: `emitCamera__16N64RenderContextPP3GfxP9N64Camera` (viewport and projection from an `N64Camera` into the `unkBA0`/
    `unk3A0` rings, perspective normalisation, scissor), `vfunc9` sets the camera, `vfunc24`/
    `applyCameraFor__16N64RenderContextP13GolCameraBase` re-apply it.
  - Entities: `vfunc35`/`vfunc43`/`vfunc44` draw a `GolModelEntity` (`emitModel__16N64RenderContextP14GolModelEntityP14N64DisplayListl`: model
    matrix into the 640-entry `mtx` ring, billboard projection for vertex arrays of type 2/3,
    skeleton bones through `buildBoneMatrices__11N64SkeletonP5Mat4fP3Mtx`/`buildScaledBoneMatrices__11N64SkeletonP5Mat4fP3Mtxf`, then the model's own draw calls,
    `N64Model`); `vfunc36` draws a tree-sorted entity (`cullFrustum__7BspTreeP11FrustumDataPP12BspTree_LeafT2`'s front/back lists);
    `vfunc45` a billboard (`drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx`, n64_billboard); `vfunc37`/`vfunc39` draw with a callback
    (`DrawCallback`) that gets transformed vertices (`transformVertices__16N64RenderContextlUll`).
  - Materials: `emitMaterial__16N64RenderContextP11GolMaterialPP3Gfx` emits a material's render state (combine, render mode from the
    table `sRenderModeTable`, alpha compare, texture filter, texture/TLUT loads) only where it changed
    since the last one (`unk130`..`unk150`, `unk14C` the last texture); `emitLights__16N64RenderContextP11GolMaterialPP3Gfx` the
    lights (`unk1140` ring of `Lights3`, ambient `unk2D40`, light colours `unk2D44`).
  - 2D: `vfunc26`..`vfunc32` set the full-screen scissor and call the font and blit routines
    (gol_font_base, n64_tiled_surface); `vfunc34` draws one screen-space triangle; `emitTextureLoad__16N64RenderContextPP3GfxP10GolSurface` loads a
    texture (called from n64_font/tu_2DC10).
  - `N64RenderContext_PreNmiThread` is a thread (started once by `open__16N64RenderContextP12N64DrawStateP14N64FrameBufferll`, the open call) that waits for
    the pre-NMI message and stops task submission (`gGfxSubmitEnabled`) and ROM reads.
- Data owned (all defined here): `.rodata` float literals, the vtable,
  `D_80003018`/`func_80037824` (the compiler's local copy of `Unk_80003018`'s vtable and implicit
  destructor), `sRenderModeTable` (64 render-mode words; in us 8 bytes of padding follow,
  `pad/main_80003128`). `.data` `gRenderContextHeapId` (heap id), `gPreNmiThreadStarted` (thread started), `gGfxSubmitEnabled` (submit
  enabled), `gDisplayListSize` (display list size), `gOrthoMtx` (ortho `Mtx`). `.bss` the RSP stack,
  fifo and yield buffers, the pre-NMI thread's queue, messages, `OSThread`, stack, `OSScClient`.
- Types: `N64RenderContext`, `N64RenderContext_Msg`, `Unk_80003018`, `DrawCallback` (+ `_Batch`,
  `_Vertex`), `ScreenVertex`, `SortedTreeNode`, `N64TiledSurfaceSet`, `DirectionalLight` in
  `include/types/render/gol_render_device.h`; `N64Camera` (`types/camera/n64_camera.h`),
  `N64Model` (`types/n64_model.h`), `GolBspModelEntity` (`types/gol_model_entity.h`).
- Versions: `N64RenderContext_PreNmiThread` differs (`docs/version_diffs.md`); in `pal` its 1.0f literal lies
  after the vtable, as a deferred function's literals do.
- Emission: built `-O3` (`O3_SRCS`). Functions too large to inline come out in place, in source order; the
  rest (`N64RenderContext_PreNmiThread` to `allocViewport__16N64RenderContext`) after the vtable in reverse source order. The
  ROM's `jal`s fix where the small ones stand among the large: `computeModelMatrix__16N64RenderContextP14GolModelEntityl` is called by
  `drawModelScrolled__16N64RenderContextP14GolModelEntityff` and inlined into `emitModel__16N64RenderContextP14GolModelEntityP14N64DisplayListl`, so it is defined between them.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `reset__16N64RenderContext` | reset all state, ortho matrix, display list size | ctor, `vfunc7` | matching | |
| `drawModelScrolled__16N64RenderContextP14GolModelEntityff` | `vfunc43`: draw a model entity with two angles | vtable | matching | |
| `emitModel__16N64RenderContextP14GolModelEntityP14N64DisplayListl` | draw a model entity (billboard, skeleton) | `vfunc35`, `vfunc44`, N64OffscreenDevice | matching | |
| `drawSortedModel__16N64RenderContextP17GolBspModelEntity` | `vfunc36`: draw a tree-sorted entity | vtable | matching | |
| `drawBillboard__16N64RenderContextP12GolBillboard` | `vfunc45`: draw a billboard | vtable | matching | |
| `open__16N64RenderContextP12N64DrawStateP14N64FrameBufferll` | open on a draw state and surface; z-buffer; start the pre-NMI thread | `N64DrawState::vfunc10` | matching | |
| `emitCamera__16N64RenderContextPP3GfxP9N64Camera` | apply a camera into a display list | `setupFrame__16N64RenderContextlP10GolSurfaceP13GolCameraBaseP9ColorRGBA`, `vfunc24` | matching | |
| `setupFrame__16N64RenderContextlP10GolSurfaceP13GolCameraBaseP9ColorRGBA` | begin a frame | `vfunc23`, `beginSceneOnTarget__16N64RenderContextlP10GolSurfaceP13GolCameraBaseP9ColorRGBA` | matching | |
| `endScene__16N64RenderContext` | `vfunc60`: end the frame, submit the task | vtable | matching | |
| `initFormats__16N64RenderContext` | the nine surface formats (I4..CI8) | open | matching | |
| `enableZBuffer__16N64RenderContext` | `vfunc57`: z-buffer on | vtable | matching | |
| `drawScreenTriangle__16N64RenderContextP12ScreenVertexN21P11GolMateriall` | `vfunc34`: one screen-space triangle | vtable | matching | |
| `emitTextureLoad__16N64RenderContextPP3GfxP10GolSurface` | load a texture into TMEM | n64_font, n64_tiled_surface | matching | |
| `drawModelTransformed__16N64RenderContextP14GolModelEntityP12DrawCallbackl` | `vfunc37`: draw with a callback | vtable, `vfunc39` | matching | |
| `transformVertices__16N64RenderContextlUll` | transform vertices for the callback | (callbacks) | matching | |
| `setViewportScissor__16N64RenderContext`, `setFullScissor__16N64RenderContext` | scissor to the camera viewport / full surface | 2D slots | matching | |
| `addLight__16N64RenderContextP16DirectionalLight` | `vfunc13`: add a light | vtable | matching | |
| `emitLights__16N64RenderContextP11GolMaterialPP3Gfx` | lights into the display list | `emitMaterial__16N64RenderContextP11GolMaterialPP3Gfx` | matching | |
| `emitMaterial__16N64RenderContextP11GolMaterialPP3Gfx` | material render state | z-buffer switches | matching | |
| `N64RenderContext_PreNmiThread` | pre-NMI thread | `osCreateThread` | matching | |
| `disableLighting__16N64RenderContext`, `enableLighting__16N64RenderContext` | lighting off/on | model draws | matching | |
| `setAmbientLight__16N64RenderContextP9ColorRGBA`...`waitIdle__16N64RenderContext` | colour, vfunc46/47, callback hooks, `vfunc39`, `vfunc61` | | matching | |
| `drawImage__16N64RenderContextPvfllll`...`drawCString__16N64RenderContextPvP11GolFontBasellffll` | `vfunc32`..`vfunc26`: 2D draws | vtable | matching | |
| `needsSquareTextures__16N64RenderContext`...`getMinTextureWidth__16N64RenderContextUl` | `vfunc67`..`vfunc62`: format capabilities | vtable | matching | |
| `disableZBuffer__16N64RenderContextl`, `setZBufferEnabled__16N64RenderContextl` | z-buffer off; on/off | | matching | |
| `getSurface__16N64RenderContext`...`setClearColor__16N64RenderContextP9ColorRGBA` | `vfunc6`, `vfunc52`, `vfunc2`, `N64RenderContext_SetHeapId` (heap id), `vfunc8` | | matching | |
| `restore__16N64RenderContext` | `vfunc1` | vtable | matching | |
| `beginScene__16N64RenderContextl`, `beginSceneOnTarget__16N64RenderContextlP10GolSurfaceP13GolCameraBaseP9ColorRGBA`, `waitForFreeTask__16N64RenderContext` | `vfunc23` begin frame, begin on a target, wait | | matching | |
| `func_80036EC4`...`applyCamera__16N64RenderContext` | `vfunc53`..`vfunc56` (flags, colour dither), camera re-apply, `vfunc24` | | matching | |
| `emitProjection__16N64RenderContextP3Mtx`...`N64RenderContext_SetDisplayListSize` | projection matrix, display lists, `vfunc7`, model matrix, `vfunc44`, `vfunc35`, `vfunc9`, `vfunc5`, dl size | | matching | |
| `_._16N64RenderContext` | destructor | | matching | |
| `__16N64RenderContext` | constructor | | matching | |
| `setAlphaFunc__16N64RenderContextl`...`allocViewport__16N64RenderContext` | accessors, ring allocators | | matching | |
| `func_80037824` | local copy of `Unk_80003018`'s destructor | `D_80003018` | matching (compiler-generated) | |

## Open questions
- `doneMsg` has a word-sized type (`sw`), unlike libultra's `OSScMsg`.
- `open__16N64RenderContextP12N64DrawStateP14N64FrameBufferll` passes the base of the pre-NMI thread's stack (`sPreNmiThreadStack`) as its top: the
  stack grows down over the `OSThread` before it (a bug; harmless while the thread uses little).
- The 0x234 word and `unk344` are unused padding as far as this TU goes.

## Reported to the coordinator
- `GolCameraBase::vfunc11` takes no argument (changed: `N64Camera`'s slot 11 ignores `$a1`).
- `N64Camera` (n64_camera, W5): fields 0x230 projection, 0x270 device, 0x278 viewport, 0x288
  perspective normalisation (u16) are in `types/camera/n64_camera.h`; merge with W5's class.
- `N64Model` (the N64 model, n64_model, W3): the draw calls are declared as its methods in
  `types/n64_model.h`; `N64TiledSurfaceSet` (skeleton, n64_tiled_surface_set, W3) is `Unk_80025E7C_Item` plus
  `unk10` bones of `GolTransform` from `unk18`; `WorldNode`/`SceneTarget` in
  `gol_camera_base.h` are `Unk_80025E7C_Item`/`GolModelEntity`.
- `GolMaterial::linked` is the material's texture (`GolSurface`), cast here.
- `GolSurface` probably had inline `u32` width/height accessors (`Surface_width`/`_height` here).

## Pass 13
- Recompiled `-O3` in the order above, the vtable, both literals and the tail fell into the ROM's order in both
  versions at once. The last drafts then came from inline getters (`docs/compiler.md`).
- `enableZBuffer__16N64RenderContext` calls `setZBufferEnabled__16N64RenderContextl`, inlined: that makes it 73 RTL instructions, over the limit of a
  function with one argument, so it comes out in place; `disableZBuffer__16N64RenderContextl` (two arguments) is deferred.

## Reported to the coordinator (renames)
- `func_80037824` -> `_._12Unk_80003018`, `D_80003018` -> `_vt.12Unk_80003018` (local copies, scope static).
- The `.bss` objects are file-local now: `sRspDramStack`, `sRspFifoBuffer`, `sRspYieldBuffer`, `sPreNmiMsgQueue`,
  `sPreNmiMsgBuf`, `sPreNmiThread`, `sPreNmiThreadStack`, `sPreNmiScClient` -> `s...`.
