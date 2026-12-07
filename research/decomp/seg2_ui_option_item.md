# src/seg2/ui_option_item — UiOptionItem, an option item (the character choice)

## Summary
- Purpose: a menu item (ui_command_item's `UiCommandItem`, 0x188 bytes, made by the UI hub's
  `makeOptionItem__9UiManagerP12ObjectRecord`) that steps through its description's options (`count` at 0x54, `index` at
  0x55, 0x14-byte names from 0x56; `nextOption__19ObjectRecord_Props2` steps) when chosen (slot 62), sends event
  0x58 with the new index, and plays sound 0xEB or 0xED (slot 44). An option containing
  "Paperboy" or "Papergirl" sets the player's character (`setGirl__12GameSettingsl(gGameSettings, 0/1)`, then
  `blendCharacterAnims__12GameSettings`). Slot 27 draws the current option in colour 5 when the item is the hub's
  selected one (`gUiManager->unk4C`), else 1.
- Strings: "NULL" (unreferenced), "Paperboy", "Papergirl".
- Data owned: `.rodata` "NULL", the strings, the vtable `_vt.12UiOptionItem`, then `render__12UiOptionItem`'s
  literals (1.0, 0.5): that function comes after the vtable in the `.s`.
- Types: `include/types/ui_option_item.h`; stand-in `ui_command_item.h` (U2's).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `select__12UiOptionItem` | slot 62: next option, character choice | vtable | NON_MATCHING tier 2 | |
| `_._12UiOptionItem`, `__12UiOptionItem` | destructor, constructor | hub | NON_MATCHING tier 1: needs atlas names | `_._12UiOptionItem`, `__12UiOptionItem` |
| `reset__12UiOptionItem` | slot 57: `UiElement`'s (skips ui_command_item's) | vtable | matching | |
| `render__12UiOptionItem` | slot 27: `UiElement`'s draw, then the option | vtable | NON_MATCHING tier 2 | |
| `advance__12UiOptionIteml` | slot 26 (dt): the model's vfunc3 | vtable | matching | |
| `release__12UiOptionItem` | slot 24: ui_command_item's | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12UiOptionItem -> _._12UiOptionItem`, `__12UiOptionItem -> __12UiOptionItem`,
  `_vt.12UiOptionItem -> _vt.12UiOptionItem` (auto).
