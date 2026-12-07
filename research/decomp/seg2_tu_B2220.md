# src/seg2/tu_B2220 — Unk_800EADD0, the tutorial

## Summary
- Purpose: the tutorial the level state (tu_89500) runs on the first level of a game. Each of
  its 18 steps shows a text (`D_80128634[step]`, "Welcome to the Tutorial..." etc.) on the
  "DUMY" object under the "TBOX" box, pausing the round on the hub's "TUDY" screen (not on
  difficulty 2, `D_801274A0->difficulty`), until the player does what it asks: steps 2..16 test bits of the
  player's `actions` word (0x254) or its control states (0x164..0x1A4); steps 0, 1, 8, 10, 17
  are timed (9, 12, 2, 2, 7 s). Closing the box plays animation 0xFA on "DUMY" (slot 44); two
  seconds later the next step opens. Step 18 is the end.
- Strings: the step texts (in `.rodata` before the TU's literals; see below), "TUDY", "DUMY",
  "TBOX".
- Data owned: `.data` `D_80128630` (the instance), `D_80128634` (19 text pointers and a 0).
  `.rodata`: the step texts, `func_800E9E40`'s jump table, the literals (now compiled, scope
  `literal`), linker junk after them (new `pad/` row).
- `.rodata` cut: the step texts at 0x800B8040..0x800B8526 belong to this TU (only
  `D_80128634` points at them; a global string array puts its literals at the head of the TU's
  `.rodata`), but the config cuts tu_B2220's `.rodata` at 0x800B8520 (`D_800B8520`, "s cool" is
  the end of the last text), so they sit in tu_B1CC0's piece after its vtable. The cut should
  move to 0x800B8040 (a `D_800B8040` row with tu tu_B2220); left for the coordinator.
- Types: `include/types/unk_800EADD0.h` (fields and methods; its functions were free functions
  in pass 3: tu_89500's calls become method calls; `_._12Unk_800EADD0`, the deleting destructor,
  keeps a free declaration until its rename).
- Emission: the five step tests inlined into `func_800E9E40` (steps 2..6) are also emitted at the
  end (`func_800EAACC`..`func_800EAD4C`), likewise the timer add (`func_800EA7F4`); written as
  static inline helpers plus the ordinary functions. "TUDY" and "DUMY" come before the draw
  function's literals: helpers (`pauseForStep`, `closeBox`) defined after `func_800E9E40`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800E9E40` | update(dt): the step's test while the round runs | tu_89500 | NON_MATCHING tier 2 | |
| `func_800EA0DC` | draw: the box and the step's text | tu_89500 (asm) | matching | |
| `func_800EA24C`..`func_800EA73C` | the tests of steps 7..16 (actions bits, control states, the throw count) | update | matching | |
| `func_800EA7E4`, `func_800EA7F4` | next step; timer += dt | `func_800EA80C` | matching; NON_MATCHING tier 2 | |
| `func_800EA80C` | timed steps: after `duration`, the next step | update | NON_MATCHING tier 1 | |
| `func_800EA884` | closes the box | step tests | matching | |
| `func_800EA8C8`, `func_800EA9E4` | resume the round (hub screen off, clock on, camera, player) | tu_C2F00, tu_A2C70 (asm) | NON_MATCHING tier 1; matching | |
| `func_800EA958`, `func_800EAA58` | start a step / pause on "TUDY" | tu_A80B0, tu_C2F00 (asm) | matching | |
| `func_800EAACC`..`func_800EAD4C` | step tests (also inlined into update) | tu_B31D0, tu_C2F00 (asm) | matching, except `func_800EAACC`, `func_800EACD4` tier 2 | |
| `func_800EAD7C`, `func_800EAD84` | empty; start (player, step 0) | tu_89500 | matching | |
| `_._12Unk_800EADD0`, `func_800EADD0` | destructor, constructor | tu_89500 | NON_MATCHING tier 1 (needs atlas name); matching | `_._12Unk_800EADD0` |

## Reported to the coordinator
- Renames: `_._12Unk_800EADD0 -> _._12Unk_800EADD0` (auto); then tu_89500's
  `_._12Unk_800EADD0(unk24, 3)` becomes `delete unk24`.
- The `.rodata` cut above.
