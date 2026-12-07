# src/seg2/tu_AEDE0 — Unk_800B72C0, the CONTROLLER PAK MENU

## Summary
- Purpose: the menu item (tu_AFA30's `Unk_800B7570` plus the pak listing; 0x3A8 bytes, made
  by the UI hub's `func_800DF69C`) that lists the Controller Pak's 16 notes (name, pages) with
  a cursor, the free pages, and deletes a note after a confirmation. The pak comes from
  `D_80127954` (tu_AC440's `Unk_800E69AC`, `func_800E641C`); notes are read through
  `Unk_800051A0` (vfunc7 free blocks, vfunc9 file info, vfunc5 delete). A "PBOY.1" note is listed
  only if `func_800E65C4` accepts it. The dialogue's buttons are the named objects "MCB7"/"MCB6",
  the menu's "MCB0" (`func_800DE81C` gives them the focus). After a delete or an abort the
  message stays for `D_801284A0` (2000) and the state goes back to -1.
- Strings: "NULL" (unreferenced), "EMPTY", "%d.", "%d", "CONTROLLER PAK MENU", "Free Pages %d",
  the dialogue texts, "\x02:exit", "\x01:delete note", "PBOY.1", "MCB7", "MCB6", "MCB0".
- Data owned: `.rodata` above and the vtable `_vt.12Unk_800B72C0` (splat label `D_800B731C` inside it);
  `func_800E74C4`'s floats after the vtable, then linker junk (`pad/seg2_800B7534`, new).
  `.data` `D_801284A0` (the timer).
- Emission: "EMPTY" and "Free Pages %d" come before the functions that use them: two inline
  helpers (`clearEntries`, `drawFreePages`) defined early; `func_800E74C4` is the out-of-line
  copy of the second, after the vtable with the class's inline tail (constructor, slots,
  destructor last). With `#pragma interface` all are ordinary bodies in ROM order.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800E6A00` | slot 27: the list, the dialogue, the title | vtable | NON_MATCHING tier 2 (the 5 kept in a register; frame 8 bytes larger) | |
| `func_800E6BBC` | the dialogue by state, else free pages and help | slot 27 | matching | |
| `func_800E6E74` | reads the notes from the pak | slots 26, delete | NON_MATCHING tier 2 (one saved register more) | |
| `func_800E6FF8` | asks, then deletes | hub (button) | NON_MATCHING tier 2 | |
| `func_800E7140` | slot 60: unk398 = 1, `func_800E6830` | vtable | matching | |
| `func_800E716C` | shows the delete buttons for an existing note | hub | matches, kept asm: shares "MCB*" with `func_800E6FF8` | |
| `func_800E7214` | aborts the delete | hub | matches, kept asm (same) | |
| `func_800E72A8` | hides the buttons | hub | matches, kept asm (same) | |
| `func_800E72FC`, `func_800E7318` | slots 69/67: cursor down/up | vtable | matching | |
| `func_800E7330` | slot 62: event 0x58 | vtable | matching | |
| `__12Unk_800B72C0` | constructor | hub | NON_MATCHING tier 1: needs atlas name | `__12Unk_800B72C0` |
| `func_800E73C4` | slot 24 | vtable | matching | |
| `func_800E73E0` | slot 26: model, re-read on demand or new pak (state 0x13), message timer | vtable | matching | |
| `func_800E74C4` | draws the free pages | none seen (inline copy) | matching | |
| `func_800E7548` | slot 57: base's, then "EMPTY" everywhere | vtable | matches, kept asm: shares "EMPTY" with `func_800E6E74` | |
| `func_800E75C0` | sets the state | hub | matching | |
| `func_800E75C8`..`func_800E7618` | slots 74..61 | vtable | matching | |
| `_._12Unk_800B72C0` | destructor | vtable | NON_MATCHING tier 1: needs atlas name | `_._12Unk_800B72C0` |

## Reported to the coordinator
- Renames: `__12Unk_800B72C0 -> __12Unk_800B72C0`, `_._12Unk_800B72C0 -> _._12Unk_800B72C0`,
  `_vt.12Unk_800B72C0 -> _vt.12Unk_800B72C0` (auto; absorb `D_800B731C` into it, 0x268 bytes).
- `Unk_800E69AC` (tu_AC440) methods declared: `func_800E641C` (the pak in use),
  `func_800E65C4(s32*)`, `func_800E67E4(s32)`, `func_800E6830()`.
