# src/seg2/tu_EDB10 — Unk_800BD560, a render device attached to a draw state

## Summary
- Purpose: `Unk_800BD560`, a `GolRenderDevice` that attaches itself to a draw state's device
  list with a target surface (`vfunc69`), detaches in `vfunc7`, returns the surface from
  `vfunc6`; `vfunc23` is empty, `vfunc24` and the new `vfunc70` are pure. Its one subclass is
  `Unk_80003560` (`tu_3A950`), which draws through the draw state's `N64RenderContext`.
- Data owned: `.rodata` `_vt.12Unk_800BD560` (atlas `_vt.12Unk_800BD560`, 71 slots, 0x238), then junk
  (`pad/seg2_800BD798`, the word pair `0, 0x80122304`, which reads like one more slot).
- Types: `Unk_800BD560` in `include/types/render/unk_80003560.h` (M2's header; unchanged).
- Calls `GolCommonDrawState::func_80010A10`/`func_80010A6C` (remove from / add to the draw
  state's device list).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80125730` | `vfunc23`: empty | vtable | matching | |
| `func_80125738` | `vfunc6`: the surface | vtable | matching | |
| `func_80125744` | `vfunc7`: detach from the draw state | vtable, `vfunc69` | matching | |
| `func_8012577C` | `vfunc69`: (re)attach to a draw state with a surface | vtable | matching | |
| `__12Unk_800BD560` | constructor | `__12Unk_80003560` | matching | |
| `func_8012582C` | sets the surface | | matching | |
| `_._12Unk_800BD560` | destructor (implicit; after the vtable) | vtable | matching | |

## Reported to the coordinator
- Rename: `_vt.12Unk_800BD560 -> _vt.12Unk_800BD560` (auto; the compiler emits it under that name).
