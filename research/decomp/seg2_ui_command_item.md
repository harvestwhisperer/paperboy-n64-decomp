# src/seg2/ui_command_item — UiCommandItem, a UI item class (no C yet)

## Summary
- Purpose: another subclass of ui_element's `UiElement` (see `seg2_ui_background_item.md`), vtable
  `_vt.13UiCommandItem`; one field of its own at 0x184 (cleared by the constructor `__13UiCommandItem`).
  Its slots run UI commands through ui_commands's registry (`gUiCommandRegistry->run__17UiCommandRegistryPCcll(name,
  kind 0x5E.., 0)` with the item's name `getProps__9UiElement`) and play UI sound 0xD8 (slot at
  vtable offset 0x160).
- Own slots: 21 destructor `_._13UiCommandItem`; 24 `release__13UiCommandItem`; 26 `advance__13UiCommandIteml`; 27
  `render__13UiCommandItem` (draws the item's text: "Name: " + its +0x6C name unless "NGN", sprintf,
  `drawShadowed__12TextRendererPCcPvfff` on `gTextRenderer` with scale 1.0/0.1, colour 5 when it is the hub's current
  item); 57 `reset__13UiCommandItem`; 60 `focusIn__13UiCommandItem`; 61 `focusOut__13UiCommandItem`; 62 `select__13UiCommandItem`;
  63 `pressRight__13UiCommandItem`; 65 `pressLeft__13UiCommandItem`; 67 `pressUp__13UiCommandItem`; 69 `pressDown__13UiCommandItem`; 64, 66,
  68, 70..74 empty.
- Strings: "NGN", "Name: ", floats 1.0, 0.1, 0.
- Status: all 21 functions asm, for the same reason as ui_background_item.
