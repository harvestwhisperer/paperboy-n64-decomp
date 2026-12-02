# src/main/tu_3A950 — Unk_80003560, a render device drawing through the N64 render context

## Summary
- Purpose: `Unk_80003560 : Unk_800BD560 : GolRenderDevice`. `Unk_800BD560` (vtable
  `_vt.12Unk_800BD560` and methods in seg2's `tu_EDB10`) attaches a device to a draw state's device list
  with a surface (`vfunc69`) and detaches it (`vfunc7`). `Unk_80003560` keeps the draw state's
  `N64RenderContext` (`ctx`, from `GolCommonDrawState::unk1C`) and forwards most slots to it, but
  begins frames on its own surface with its own camera and clear colour (`vfunc70`), draws models
  without clipping (`vfunc35`/`vfunc44`), and ignores the 2D slots (26..34). Probably an
  off-screen (render-to-texture) device.
- Data owned: `.rodata` `_vt.12Unk_80003560` (compiled; the 8 junk bytes after it are
  `pad/main_80003798`).
- Types: `include/types/render/unk_80003560.h` (`Unk_800BD560`, `Unk_80003560`, `Unk_8003A0D4`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80039D50`...`func_80039D90` | `vfunc34`..`vfunc26`: empty | vtable | matching | |
| `func_80039D98`, `func_80039DC4` | `vfunc5`, `vfunc4`: forward to `ctx` | vtable | matching | |
| `func_80039DF4`...`func_80039E2C` | `vfunc67`..`vfunc62`: format capabilities | vtable | matching | |
| `func_80039E34`...`func_80039F9C` | `vfunc58`..`vfunc52`, `vfunc45`, `vfunc36`: forward to `ctx` | vtable | matching | |
| `func_80039FCC`, `func_8003A038` | `vfunc44`, `vfunc35`: draw a model unclipped | vtable | matching | |
| `func_8003A0A4`, `func_8003A0AC` | `vfunc60` (empty), `vfunc24` (camera) | vtable | matching | |
| `func_8003A0D4` | `vfunc70`: begin a frame on its surface | vtable | NON_MATCHING tier 1 | |
| `func_8003A1E8`...`func_8003A26C` | `vfunc9` camera, `vfunc8` clear colour, `vfunc7` detach, `vfunc69` attach | vtable | matching | |
| `_._12Unk_80003560`, `__12Unk_80003560` | destructor, constructor (inline, after the vtable) | | matching | |

## Open questions
- `vfunc70` takes a 16-byte struct by value and uses only its last word (the frame flags).
- `vfunc58` takes an argument (forwarded here; `N64RenderContext::vfunc58` ignores it).

## Reported to the coordinator
- `Unk_800BD560`'s constructor and destructor are `__12Unk_800BD560`/`_._12Unk_800BD560` (rename to
  `__12Unk_800BD560`/`_._12Unk_800BD560` when seg2's `tu_EDB10` is decompiled; its destructor
  is implicit).
