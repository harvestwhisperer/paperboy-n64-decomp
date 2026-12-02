# src/main/tu_2A930 — N64Camera

## Summary
- Purpose: `N64Camera` (name from the atlas, `tentative`), the concrete `GolCameraBase`: it
  owns its `GolTransform` node (+0x120), and keeps a view matrix (+0x1B0, from the node's axes
  and position), a projection (+0x1F0: field of view, or an explicit near-plane window), their
  product `viewProj` (+0x230), the `GolRenderDevice` it draws to (+0x270), the RSP viewport
  (`Vp`, +0x278) and `perspNorm` (+0x288, for `gSPPerspNormalize`). Size 0x290 (`new` in
  `tu_39890`'s `func_80039164`).
- The viewport's `vscale` is four times the usual half size and the projection is scaled by 1/4
  to match; `vfunc9` projects a world point to screen coordinates the same way the RSP would.
- `GolCameraBase::flags` bits: 1 view stale, 2 projection stale, 4 near-plane window
  (off-axis projection; `func_800141D8` builds that frustum), 8 fixed aspect ratio.
- Strings: none.
- Data owned: `.rodata`: 13 literals, `_vt.9N64Camera`, 4 literals (all compiler-placed; the
  ones of `vfunc2` stay asm while it is a draft), then junk (`pad/main_80002848`, added by
  `obj_fit.py`). `.data`: `D_80072BA0` = 0.015625f, `D_80072BA4` = 0.02083f (minimum
  near-plane window width/height as fractions of the near-plane extent), 8 zero bytes; stays
  asm while `vfunc2` is a draft. `tu_2A500` passes `D_80072BA0`'s address as the top of the
  scheduler stack (the `.data` block before it), so `tu_2A930.h` declares it `u8[]` and this TU
  reads it through a cast.
- Types: `N64Camera` (`include/types/camera/n64_camera.h`); `GolCameraBase`'s pure virtuals now
  have signatures (slots 1, 2, 4–8, 11) and `CameraWindow` (the near-plane window struct) is new
  (`include/types/gol_camera_base.h`).
- Versions: identical.
- Emission: the vtable sits between `func_8002A3F8`'s and `func_8002A620`'s literals, so the
  first five functions are ordinary and the rest `inline`, in reverse ROM order (whole TU
  matches but `vfunc2`).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80029D30` | `vfunc11`: if stale, recompute viewport, view, projection, then `viewProj = view × proj` | vtable | matching | |
| `func_80029E3C` | `vfunc1`: view matrix = inverse of the node (axes as columns, `-axis·pos`) | vtable | matching | |
| `func_80029FD4` | `vfunc2`: projection, perspNorm = 2/(near+far)·65535 | vtable | NON_MATCHING tier 1: f0/f2 swapped | |
| `func_8002A1CC` | `vfunc9`: world point → screen (x, y, z) | vtable; `GolCameraBase::vfunc10` | matching | |
| `func_8002A3F8` | `viewProj` scaled about a world point, as `Mtx` | `tu_318E0` | matching | |
| `func_8002A620` | `vfunc5`: set the near-plane window, widened about its centre to the minimum | vtable | matching | |
| `func_8002A778` | `vfunc8`: world point → view space | vtable | matching | |
| `func_8002A8C0`, `func_8002A944` | `vfunc7`/`vfunc6`: copy projection / view | vtable | matching | |
| `func_8002A9C8` | calls `vfunc11` | `tu_318E0`, `tu_3A950` | matching | |
| `func_8002A9F0` | `vfunc4`: set viewport, rebuild frustum and projection | vtable | matching | |
| `func_8002AAF8` | viewport → `Vp` (+aspect) | `func_8002AB80` (inlined in two more) | matching | |
| `func_8002AB80` | bind to a render device; empty viewport = surface size | `tu_318E0`, `tu_3A950` | matching | |
| `_._9N64Camera` | destructor: `device->vfunc10()` | vtable | matching | |
| `__9N64Camera` | constructor | `tu_39890`, `tu_3C030` | matching | |
| `func_8002ACE8`, `func_8002ACF0`, `func_8002ADAC` | `&vp`, `perspNorm` get/set | | matching | |
| `func_8002ACFC` | `viewProj` → `Mtx` (libultra `guMtxF2L`, inlined by hand) | | matching | |

## Open questions
- `unk274` (+0x274) is never touched here.
- `GolRenderDevice::vfunc10` called from the destructor: what it releases.

## Reported to the coordinator
- `GolCameraBase`: pure virtual signatures filled in (`vfunc1/2/11()`, `vfunc4(Viewport*)`,
  `vfunc5(CameraWindow*)`, `vfunc6/7(Mat4f*)`, `vfunc8(f32*, f32*)`); no layout change.
  Proposed: `field_FC..field_108` → `CameraWindow window`; `Viewport::w/h` are the right/bottom
  edges, not sizes.
- `tu_2A500`: `osCreateScheduler(..., D_80072BA0, ...)` should become `&D_80072BA0` (or a stack
  symbol), so `tu_2A930.h` can declare `extern f32 D_80072BA0`.
