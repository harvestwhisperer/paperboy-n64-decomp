# src/seg2/controller_pak_menu — ControllerPakMenu, the CONTROLLER PAK MENU

## Summary
- Purpose: the menu item (ui_element's `UiElement` plus the pak listing; 0x3A8 bytes, made
  by the UI hub's `makePakMenu__9UiManagerP12ObjectRecord`) that lists the Controller Pak's 16 notes (name, pages) with
  a cursor, the free pages, and deletes a note after a confirmation. The pak comes from
  `gPakSaveMenu` (pak_save_menu's `PakSaveMenu`, `getPak__11PakSaveMenu`); notes are read through
  `PakFileSystem` (vfunc7 free blocks, vfunc9 file info, vfunc5 delete). A "PBOY.1" note is listed
  only if `readSave__11PakSaveMenuPl` accepts it. The dialogue's buttons are the named objects "MCB7"/"MCB6",
  the menu's "MCB0" (`moveFocus__9UiManagerP9UiElement` gives them the focus). After a delete or an abort the
  message stays for `sPakMessageTime` (2000) and the state goes back to -1.
- Strings: "NULL" (unreferenced), "EMPTY", "%d.", "%d", "CONTROLLER PAK MENU", "Free Pages %d",
  the dialogue texts, "\x02:exit", "\x01:delete note", "PBOY.1", "MCB7", "MCB6", "MCB0".
- Data owned: `.rodata` above and the vtable `_vt.17ControllerPakMenu` (splat label `D_800B731C` inside it);
  `drawFreePages__17ControllerPakMenuP12TextRenderer`'s floats after the vtable, then linker junk (`pad/seg2_800B7534`, new).
  `.data` `sPakMessageTime` (the timer).
- Emission: "EMPTY" and "Free Pages %d" come before the functions that use them: two inline
  helpers (`clearEntries`, `drawFreePages`) defined early; `drawFreePages__17ControllerPakMenuP12TextRenderer` is the out-of-line
  copy of the second, after the vtable with the class's inline tail (constructor, slots,
  destructor last). With `#pragma interface` all are ordinary bodies in ROM order.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `render__17ControllerPakMenu` | slot 27: the list, the dialogue, the title | vtable | NON_MATCHING tier 2 (the 5 kept in a register; frame 8 bytes larger) | |
| `drawDialogue__17ControllerPakMenu` | the dialogue by state, else free pages and help | slot 27 | matching | |
| `readNotes__17ControllerPakMenuP13PakFileSystem` | reads the notes from the pak | slots 26, delete | NON_MATCHING tier 2 (one saved register more) | |
| `deleteNote__17ControllerPakMenu` | asks, then deletes | hub (button) | NON_MATCHING tier 2 | |
| `focusIn__17ControllerPakMenu` | slot 60: unk398 = 1, `ackPakChange__11PakSaveMenu` | vtable | matching | |
| `showDeleteButtons__17ControllerPakMenu` | shows the delete buttons for an existing note | hub | matches, kept asm: shares "MCB*" with `deleteNote__17ControllerPakMenu` | |
| `abortDelete__17ControllerPakMenu` | aborts the delete | hub | matches, kept asm (same) | |
| `hideDeleteButtons__17ControllerPakMenu` | hides the buttons | hub | matches, kept asm (same) | |
| `pressDown__17ControllerPakMenu`, `pressUp__17ControllerPakMenu` | slots 69/67: cursor down/up | vtable | matching | |
| `select__17ControllerPakMenu` | slot 62: event 0x58 | vtable | matching | |
| `__17ControllerPakMenu` | constructor | hub | NON_MATCHING tier 1: needs atlas name | `__17ControllerPakMenu` |
| `release__17ControllerPakMenu` | slot 24 | vtable | matching | |
| `advance__17ControllerPakMenul` | slot 26: model, re-read on demand or new pak (state 0x13), message timer | vtable | matching | |
| `drawFreePages__17ControllerPakMenuP12TextRenderer` | draws the free pages | none seen (inline copy) | matching | |
| `reset__17ControllerPakMenu` | slot 57: base's, then "EMPTY" everywhere | vtable | matches, kept asm: shares "EMPTY" with `readNotes__17ControllerPakMenuP13PakFileSystem` | |
| `setState__17ControllerPakMenul` | sets the state | hub | matching | |
| `func_800E75C8`..`focusOut__17ControllerPakMenu` | slots 74..61 | vtable | matching | |
| `_._17ControllerPakMenu` | destructor | vtable | NON_MATCHING tier 1: needs atlas name | `_._17ControllerPakMenu` |

## Reported to the coordinator
- Renames: `__17ControllerPakMenu -> __17ControllerPakMenu`, `_._17ControllerPakMenu -> _._17ControllerPakMenu`,
  `_vt.17ControllerPakMenu -> _vt.17ControllerPakMenu` (auto; absorb `D_800B731C` into it, 0x268 bytes).
- `PakSaveMenu` (pak_save_menu) methods declared: `getPak__11PakSaveMenu` (the pak in use),
  `readSave__11PakSaveMenuPl(s32*)`, `notePakChange__11PakSaveMenul(s32)`, `ackPakChange__11PakSaveMenu()`.
