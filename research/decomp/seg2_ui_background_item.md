# src/seg2/ui_background_item — Unk_800B5968, a screen's backdrop UI element

## Summary
- Purpose: a subclass of ui_element's `UiElement` (vtable `D_800B5968`, constructor
  `func_800D7214`, made by ui_manager's `func_800DF504` with `new` of 0x184 bytes): a screen's
  backdrop model. `render` sets the track manager's clear colour from its properties (type 7,
  `ObjectRecord_Props7::color2`, passed by value as a `ColorRGBA`) before drawing; it takes no
  focus and ignores the pad (empty actions, the presses return 1).
- Strings: "NULL" (`D_800B5960`, a header's inline literal).
- Data owned: `.rodata` "NULL", the vtable (`D_800B5968`, 77 slots).
- Types: `Unk_800B5968` (`include/types/unk_800B5968.h`, `#pragma interface`: the vtable stays an
  `INCLUDE_RODATA`; `asm(".set _vt.12Unk_800B5968, D_800B5968")` gives the constructor's vptr
  store its symbol).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800D71E0` | empty | vtable | matching | `focusOut__12Unk_800B5968` |
| `func_800D71E8` | empty | vtable | matching | `focusIn__12Unk_800B5968` |
| `func_800D71F0` | destructor: vtable, `_._9UiElement` | vtable | NON_MATCHING tier 1: matches, needs its atlas name (no asm label on a destructor) | `_._12Unk_800B5968` |
| `func_800D7214` | constructor | ui_manager `func_800DF504` | matching | `__12Unk_800B5968` |
| `func_800D7248` | `UiElement::release` | vtable | matching | `release__12Unk_800B5968` |
| `func_800D7264` | `obj->update(steps)` | vtable | matching | `advance__12Unk_800B5968l` |
| `func_800D7294` | clear colour from props, `UiElement::render` | vtable | matching | `render__12Unk_800B5968` |
| `func_800D7318` | `UiElement::reset`, flag 0x10000 on the model, animation 0 | vtable | matching | `reset__12Unk_800B5968` |
| `func_800D736C`..`func_800D73CC` | empty actions (`vfunc74`..`vfunc71`, release*/press*, `select`); presses return 1 | vtable | matching | the slot names with `__12Unk_800B5968` |

## Reported to the coordinator
- Renames (status auto, the compiler's names for the class's members): `D_800B5968 ->
  _vt.12Unk_800B5968`, `func_800D71F0 -> _._12Unk_800B5968`, `func_800D7214 -> __12Unk_800B5968`; the
  slots as in the table. After the vtable and destructor renames, drop the `.set` and the
  destructor's `NON_MATCHING`.
