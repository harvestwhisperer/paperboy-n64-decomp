# src/seg2/tu_B13E0 — Unk_800B78B0, an option item (the character choice)

## Summary
- Purpose: a menu item (tu_9F7C0's `Unk_800B5BF0`, 0x188 bytes, made by the UI hub's
  `func_800DF3F4`) that steps through its description's options (`count` at 0x54, `index` at
  0x55, 0x14-byte names from 0x56; `func_800E7A18` steps) when chosen (slot 62), sends event
  0x58 with the new index, and plays sound 0xEB or 0xED (slot 44). An option containing
  "Paperboy" or "Papergirl" sets the player's character (`func_800CE8AC(D_801274A0, 0/1)`, then
  `func_800CE538`). Slot 27 draws the current option in colour 5 when the item is the hub's
  selected one (`D_80128010->unk4C`), else 1.
- Strings: "NULL" (unreferenced), "Paperboy", "Papergirl".
- Data owned: `.rodata` "NULL", the strings, the vtable `_vt.12Unk_800B78B0`, then `func_800E91AC`'s
  literals (1.0, 0.5): that function comes after the vtable in the `.s`.
- Types: `include/types/unk_800B78B0.h`; stand-in `unk_800B5BF0.h` (U2's).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800E9000` | slot 62: next option, character choice | vtable | NON_MATCHING tier 2 | |
| `_._12Unk_800B78B0`, `__12Unk_800B78B0` | destructor, constructor | hub | NON_MATCHING tier 1: needs atlas names | `_._12Unk_800B78B0`, `__12Unk_800B78B0` |
| `func_800E9190` | slot 57: `Unk_800B7570`'s (skips tu_9F7C0's) | vtable | matching | |
| `func_800E91AC` | slot 27: `Unk_800B7570`'s draw, then the option | vtable | NON_MATCHING tier 2 | |
| `func_800E9248` | slot 26 (dt): the model's vfunc3 | vtable | matching | |
| `func_800E9278` | slot 24: tu_9F7C0's | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B78B0 -> _._12Unk_800B78B0`, `__12Unk_800B78B0 -> __12Unk_800B78B0`,
  `_vt.12Unk_800B78B0 -> _vt.12Unk_800B78B0` (auto).
