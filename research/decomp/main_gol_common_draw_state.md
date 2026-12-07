# src/main/gol_common_draw_state — GolCommonDrawState, a draw state with a list of child states

## Summary
- Purpose: `GolCommonDrawState : GolDrawState` (Lego Racers name, tentative): a linked list of
  children (`unk18`, linked through `Unk_80010A6C::next` at 0x44) and the current one (`unk1C`);
  forwards open/close/reset to the children; slots 11–33 are capability queries returning
  constants.
- Data owned: `.rodata` `_vt.18GolCommonDrawState`.
- Types: `include/types/render/draw_state.h` (adds `removeDevice__18GolCommonDrawStateP15GolRenderDevice` to the class).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80010970`…`func_80010A08` | `vfunc26`…`vfunc12`: constant queries | vtable | matching | |
| `removeDevice__18GolCommonDrawStateP15GolRenderDevice` | unlinks a child | | matching (new; asm in paperboy-n64) | |
| `addDevice__18GolCommonDrawStateP15GolRenderDevice` | pushes a child | | matching | |
| `setMode__18GolCommonDrawStatellll`, `suspend__18GolCommonDrawState`, `close__18GolCommonDrawState`, `resetMode__18GolCommonDrawStatellll` | `vfunc9`, `vfunc8`, `vfunc6`, `vfunc5`: base call plus children | vtable | matching | |
| `__18GolCommonDrawState` | constructor | | matching | |
| `getCurrentDevice__18GolCommonDrawState` | returns `unk1C` | | matching | |
| `func_80010C5C`…`func_80010C6C` | `vfunc33`…`vfunc31`: return 0 | vtable | matching | |
| `_._18GolCommonDrawState` | implicit destructor (emitted after the vtable) | vtable | matching | |
