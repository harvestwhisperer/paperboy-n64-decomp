# src/main/n64_camera — N64Camera

## Summary
- Purpose: `N64Camera` (name from the atlas, `tentative`), the concrete `GolCameraBase`: it
  owns its `GolTransform` node (+0x120), and keeps a view matrix (+0x1B0, from the node's axes
  and position), a projection (+0x1F0: field of view, or an explicit near-plane window), their
  product `viewProj` (+0x230), the `GolRenderDevice` it draws to (+0x270), the RSP viewport
  (`Vp`, +0x278) and `perspNorm` (+0x288, for `gSPPerspNormalize`). Size 0x290 (`new` in
  `n64_platform`'s `createCamera__11N64Platform`).
- The viewport's `vscale` is four times the usual half size and the projection is scaled by 1/4
  to match; `vfunc9` projects a world point to screen coordinates the same way the RSP would.
- `GolCameraBase::flags` bits: 1 view stale, 2 projection stale, 4 near-plane window
  (off-axis projection; `buildWindowFrustum__13GolCameraBasePf` builds that frustum), 8 fixed aspect ratio.
- Strings: none.
- Data owned: `.rodata`: 13 literals, `_vt.9N64Camera`, 4 literals (all compiler-placed; the
  ones of `vfunc2` stay asm while it is a draft), then junk (`pad/main_80002848`, added by
  `obj_fit.py`). `.data`: `gCameraMinWindowWidth` = 0.015625f, `gCameraMinWindowHeight` = 0.02083f (minimum
  near-plane window width/height as fractions of the near-plane extent), 8 zero bytes; stays
  asm while `vfunc2` is a draft. `n64_draw_state` passes `gCameraMinWindowWidth`'s address as the top of the
  scheduler stack (the `.data` block before it), so `n64_camera.h` declares it `u8[]` and this TU
  reads it through a cast.
- Types: `N64Camera` (`include/types/camera/n64_camera.h`); `GolCameraBase`'s pure virtuals now
  have signatures (slots 1, 2, 4–8, 11) and `CameraWindow` (the near-plane window struct) is new
  (`include/types/gol_camera_base.h`).
- Versions: identical.
- Emission: the vtable sits between `getScaledViewProjMtx__9N64CameraP3MtxfPf`'s and `setWindow__9N64CameraP12CameraWindow`'s literals, so the
  first five functions are ordinary and the rest `inline`, in reverse ROM order (whole TU
  matches but `vfunc2`).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__9N64Camera` | `vfunc11`: if stale, recompute viewport, view, projection, then `viewProj = view × proj` | vtable | matching | |
| `updateView__9N64Camera` | `vfunc1`: view matrix = inverse of the node (axes as columns, `-axis·pos`) | vtable | matching | |
| `updateProjection__9N64Camera` | `vfunc2`: projection, perspNorm = 2/(near+far)·65535 | vtable | NON_MATCHING tier 1: f0/f2 swapped | |
| `worldToScreen__9N64CameraPfT1` | `vfunc9`: world point → screen (x, y, z) | vtable; `GolCameraBase::vfunc10` | matching | |
| `getScaledViewProjMtx__9N64CameraP3MtxfPf` | `viewProj` scaled about a world point, as `Mtx` | `n64_render_context` | matching | |
| `setWindow__9N64CameraP12CameraWindow` | `vfunc5`: set the near-plane window, widened about its centre to the minimum | vtable | matching | |
| `worldToView__9N64CameraPfT1` | `vfunc8`: world point → view space | vtable | matching | |
| `getProjectionMatrix__9N64CameraP5Mat4f`, `getViewMatrix__9N64CameraP5Mat4f` | `vfunc7`/`vfunc6`: copy projection / view | vtable | matching | |
| `prepare__9N64Cameral` | calls `vfunc11` | `n64_render_context`, `n64_offscreen_device` | matching | |
| `setViewport__9N64CameraP8Viewport` | `vfunc4`: set viewport, rebuild frustum and projection | vtable | matching | |
| `updateVp__9N64Camera` | viewport → `Vp` (+aspect) | `bindDevice__9N64CameraP15GolRenderDevice` (inlined in two more) | matching | |
| `bindDevice__9N64CameraP15GolRenderDevice` | bind to a render device; empty viewport = surface size | `n64_render_context`, `n64_offscreen_device` | matching | |
| `_._9N64Camera` | destructor: `device->vfunc10()` | vtable | matching | |
| `__9N64Camera` | constructor | `n64_platform`, `n64_scene` | matching | |
| `getVp__9N64Camera`, `getPerspNorm__9N64Camera`, `setPerspNorm__9N64CameraUs` | `&vp`, `perspNorm` get/set | | matching | |
| `getViewProjMtx__9N64CameraP3Mtx` | `viewProj` → `Mtx` (libultra `guMtxF2L`, inlined by hand) | | matching | |

## Open questions
- `unk274` (+0x274) is never touched here.
- `GolRenderDevice::vfunc10` called from the destructor: what it releases.

## Reported to the coordinator
- `GolCameraBase`: pure virtual signatures filled in (`vfunc1/2/11()`, `vfunc4(Viewport*)`,
  `vfunc5(CameraWindow*)`, `vfunc6/7(Mat4f*)`, `vfunc8(f32*, f32*)`); no layout change.
  Proposed: `field_FC..field_108` → `CameraWindow window`; `Viewport::w/h` are the right/bottom
  edges, not sizes.
- `n64_draw_state`: `osCreateScheduler(..., gCameraMinWindowWidth, ...)` should become `&gCameraMinWindowWidth` (or a stack
  symbol), so `n64_camera.h` can declare `extern f32 gCameraMinWindowWidth`.
