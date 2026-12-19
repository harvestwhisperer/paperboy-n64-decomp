# src/seg2/ui_model_item — UiModelItem, a menu item on another object's skeleton

## Summary
- Purpose: a menu item (ui_element's `UiElement`, 0x184 bytes, made by the UI hub's
  `makeModelItem__9UiManagerP12ObjectRecord`) that places itself on the skeleton root of its object 9 (`getLink__9UiElementl(9)`)
  every draw (slot 27), then draws its caption at the item: "EOVAL" items (the shape name in
  `unk70`) write it one word per line in colour 5 (`drawTextLines__9UiElementPCcf`), others in colour 1. Its
  "BY", "SBBY" and "BYWV" objects play the boy's (0xBD) or the girl's (0xBF) animation from
  their object database (`indexOf__9TokenListl`), chosen by `gGameSettings->unk18` (the character).
  Slots 60-62 send events 0x7A, 0x7B, 0x58 to `gUiCommandRegistry` (`run__17UiCommandRegistryPCcll`).
- Built `-O3`: `render` and `playCharacterAnim` in place, the rest is the tail in reverse source order. Whole.
- Strings: "NULL" (unreferenced), "EOVAL", "BY", "SBBY", "BYWV".
- Data owned: `.rodata` "NULL", the literals of `render__11UiModelItem`/`playCharacterAnim__11UiModelItem`,
  the vtable `_vt.11UiModelItem` (77 words: the slot after 76 is junk).
- Types: `include/types/ui_model_item.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `render__11UiModelItem` | slot 27: place on object 9's skeleton root (offset 0 turned by its rotation, root scaled by the model's unk40, z + 0.1), base draw, caption | vtable | matching | |
| `playCharacterAnim__11UiModelItem` | the character animation of "BY"/"SBBY"/"BYWV" items | slot 57 | matching | |
| `select__11UiModelItem` | slot 62: animations 0xB7 (play) and 0x4D (blend), event 0x58 | vtable | matching | |
| `focusOut__11UiModelItem`, `focusIn__11UiModelItem` | slots 61/60: events 0x7B/0x7A | vtable | matching | |
| `_._11UiModelItem`, `__11UiModelItem` | destructor, constructor (sets flags bit 0) | hub | matching | |
| `release__11UiModelItem` | slot 24: base's | vtable | matching | |
| `advance__11UiModelIteml` | slot 26 (dt): the model's vfunc3(dt) | vtable | matching | |
| `reset__11UiModelItem` | slot 57: base's, then the model's animation 0 (flag 0x10000) and the character animation | vtable | matching | |
| `pressCRight__11UiModelItem`..`pressRight__11UiModelItem` | slots 74..63: empty or `return 1` | vtable | matching | |
