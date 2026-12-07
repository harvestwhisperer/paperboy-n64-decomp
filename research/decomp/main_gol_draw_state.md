# src/main/gol_draw_state — GolDrawState, the display mode and its surface

## Summary
- Purpose: `GolDrawState` (Lego Racers name, tentative): width/height/depth (`unk0`..`unk8`,
  defaults 320×240×16), mode flags (`unkC`), the surface (`unk10`). Slot 9 opens the mode and
  has the surface allocate its buffers; slot 5 reopens; slots 6/8 close.
- Data owned: `.rodata` `_vt.12GolDrawState`.
- Types: `include/types/render/draw_state.h`. `unk10` is a `GolDisplaySurface` (paperboy-n64's
  local `StructYYSubA8Unk10`, pass 1's `Unk_80016840`): `N64DrawState` points it at its
  `N64FrameBuffer`, and slot 14 takes the draw state (stored as `GolDisplaySurface::unk30`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `close__12GolDrawState` | `vfunc6`: close, release the surface | vtable | matching | |
| `swapBuffers__12GolDrawState` | `vfunc7`: surface slot 6 (swap) | vtable | matching | |
| `disableDitherFilter__12GolDrawState`, `enableDitherFilter__12GolDrawState` | `vfunc4`, `vfunc3`: empty | vtable | matching | |
| `setMode__12GolDrawStatellll` | `vfunc9`: set the mode, `vfunc1`, surface slot 14 | vtable | matching | |
| `suspend__12GolDrawState` | `vfunc8`: mark closed, release the surface | vtable | matching | |
| `resetMode__12GolDrawStatellll` | `vfunc5`: reopen | vtable | matching | |
| `_._12GolDrawState`, `__12GolDrawState` | destructor, constructor | | matching | |
| `func_80016AB8`…`getSurface__12GolDrawState` | flag bits, size, surface accessors | | matching | |

## Open questions
- Settled in pass 2: `Unk_80016840` is `GolDisplaySurface`; slot 6 takes an (unused) `s32`,
  slot 14 is `(GolDrawState* owner, s32 w, s32 h, u32 bpp)` (full words from the caller).
