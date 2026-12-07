# src/seg2/gol_surface_device — GolSurfaceDevice, a render device attached to a draw state

## Summary
- Purpose: `GolSurfaceDevice`, a `GolRenderDevice` that attaches itself to a draw state's device
  list with a target surface (`vfunc69`), detaches in `vfunc7`, returns the surface from
  `vfunc6`; `vfunc23` is empty, `vfunc24` and the new `vfunc70` are pure. Its one subclass is
  `N64OffscreenDevice` (`n64_offscreen_device`), which draws through the draw state's `N64RenderContext`.
- Data owned: `.rodata` `_vt.16GolSurfaceDevice` (atlas `_vt.16GolSurfaceDevice`, 71 slots, 0x238), then junk
  (`pad/seg2_800BD798`, the word pair `0, 0x80122304`, which reads like one more slot).
- Types: `GolSurfaceDevice` in `include/types/render/n64_offscreen_device.h` (M2's header; unchanged).
- Calls `GolCommonDrawState::removeDevice__18GolCommonDrawStateP15GolRenderDevice`/`addDevice__18GolCommonDrawStateP15GolRenderDevice` (remove from / add to the draw
  state's device list).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `beginScene__16GolSurfaceDevicel` | `vfunc23`: empty | vtable | matching | |
| `getSurface__16GolSurfaceDevice` | `vfunc6`: the surface | vtable | matching | |
| `close__16GolSurfaceDevice` | `vfunc7`: detach from the draw state | vtable, `vfunc69` | matching | |
| `attach__16GolSurfaceDeviceP18GolCommonDrawStateP10GolSurface` | `vfunc69`: (re)attach to a draw state with a surface | vtable | matching | |
| `__16GolSurfaceDevice` | constructor | `__18N64OffscreenDevice` | matching | |
| `setSurface__16GolSurfaceDeviceP10GolSurface` | sets the surface | | matching | |
| `_._16GolSurfaceDevice` | destructor (implicit; after the vtable) | vtable | matching | |

## Reported to the coordinator
- Rename: `_vt.16GolSurfaceDevice -> _vt.16GolSurfaceDevice` (auto; the compiler emits it under that name).
