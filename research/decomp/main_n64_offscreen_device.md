# src/main/n64_offscreen_device — N64OffscreenDevice, a render device drawing through the N64 render context

## Summary
- Purpose: `N64OffscreenDevice : GolSurfaceDevice : GolRenderDevice`. `GolSurfaceDevice` (vtable
  `_vt.16GolSurfaceDevice` and methods in seg2's `gol_surface_device`) attaches a device to a draw state's device list
  with a surface (`vfunc69`) and detaches it (`vfunc7`). `N64OffscreenDevice` keeps the draw state's
  `N64RenderContext` (`ctx`, from `GolCommonDrawState::unk1C`) and forwards most slots to it, but
  begins frames on its own surface with its own camera and clear colour (`vfunc70`), draws models
  without clipping (`vfunc35`/`vfunc44`), and ignores the 2D slots (26..34). Probably an
  off-screen (render-to-texture) device.
- Data owned: `.rodata` `_vt.18N64OffscreenDevice` (compiled; the 8 junk bytes after it are
  `pad/main_80003798`).
- Types: `include/types/render/n64_offscreen_device.h` (`GolSurfaceDevice`, `N64OffscreenDevice`, `N64OffscreenDevice_BeginArgs`).
- Versions: identical.
- Built `-O3` (pass 15), whole: every function is small enough to be deferred, so the source is the reverse of the ROM
  (constructor first).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `drawScreenTriangle__18N64OffscreenDeviceP12ScreenVertexN21P11GolMateriall`...`drawCString__18N64OffscreenDevicePvP11GolFontBasellffll` | `vfunc34`..`vfunc26`: empty | vtable | matching | |
| `getDrawState__18N64OffscreenDevice`, `findFormat__18N64OffscreenDeviceP16GolSurfaceFormatT1l` | `vfunc5`, `vfunc4`: forward to `ctx` | vtable | matching | |
| `needsSquareTextures__18N64OffscreenDevice`...`getMinTextureWidth__18N64OffscreenDeviceUl` | `vfunc67`..`vfunc62`: format capabilities | vtable | matching | |
| `disableZBuffer__18N64OffscreenDevicel`...`drawSortedModel__18N64OffscreenDeviceP17GolBspModelEntity` | `vfunc58`..`vfunc52`, `vfunc45`, `vfunc36`: forward to `ctx` | vtable | matching | |
| `drawModelCulled__18N64OffscreenDeviceP14GolModelEntityP28GolWorldEntity_FrustumResult`, `drawModel__18N64OffscreenDeviceP14GolModelEntity` | `vfunc44`, `vfunc35`: draw a model unclipped | vtable | matching | |
| `endScene__18N64OffscreenDevice`, `applyCamera__18N64OffscreenDevice` | `vfunc60` (empty), `vfunc24` (camera) | vtable | matching | |
| `beginFrame__18N64OffscreenDeviceG28N64OffscreenDevice_BeginArgsl` | `vfunc70`: begin a frame on its surface | vtable | matching | |
| `setCamera__18N64OffscreenDeviceP13GolCameraBase`...`attach__18N64OffscreenDeviceP18GolCommonDrawStateP10GolSurface` | `vfunc9` camera, `vfunc8` clear colour, `vfunc7` detach, `vfunc69` attach | vtable | matching | |
| `_._18N64OffscreenDevice`, `__18N64OffscreenDevice` | destructor, constructor | | matching | |

## Open questions
- `beginFrame` takes a 12-byte struct by value that it does not use (a vector?), then the frame flags.
- `vfunc58` takes an argument (forwarded here; `N64RenderContext::vfunc58` ignores it).

## Reported to the coordinator
- `GolSurfaceDevice`'s constructor and destructor are `__16GolSurfaceDevice`/`_._16GolSurfaceDevice` (rename to
  `__16GolSurfaceDevice`/`_._16GolSurfaceDevice` when seg2's `gol_surface_device` is decompiled; its destructor
  is implicit).
