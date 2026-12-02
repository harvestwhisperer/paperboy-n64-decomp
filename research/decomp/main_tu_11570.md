# src/main/tu_11570 — GolCommonDrawState, a draw state with a list of child states

## Summary
- Purpose: `GolCommonDrawState : GolDrawState` (Lego Racers name, tentative): a linked list of
  children (`unk18`, linked through `Unk_80010A6C::next` at 0x44) and the current one (`unk1C`);
  forwards open/close/reset to the children; slots 11–33 are capability queries returning
  constants.
- Data owned: `.rodata` `_vt.18GolCommonDrawState`.
- Types: `include/types/render/draw_state.h` (adds `func_80010A10` to the class).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80010970`…`func_80010A08` | `vfunc26`…`vfunc12`: constant queries | vtable | matching | |
| `func_80010A10` | unlinks a child | | matching (new; asm in paperboy-n64) | |
| `func_80010A6C` | pushes a child | | matching | |
| `func_80010A7C`, `func_80010B04`, `func_80010B60`, `func_80010BC0` | `vfunc9`, `vfunc8`, `vfunc6`, `vfunc5`: base call plus children | vtable | matching | |
| `__18GolCommonDrawState` | constructor | | matching | |
| `func_80010C50` | returns `unk1C` | | matching | |
| `func_80010C5C`…`func_80010C6C` | `vfunc33`…`vfunc31`: return 0 | vtable | matching | |
| `_._18GolCommonDrawState` | implicit destructor (emitted after the vtable) | vtable | matching | |
