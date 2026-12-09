# src/seg2/ui_command_item — UiCommandItem, a menu button

## Summary
- Purpose: a subclass of ui_element's `UiElement` (vtable `_vt.13UiCommandItem`, constructor
  `__13UiCommandItem`), the base of ui_option_item's: a named command button. Its actions run the
  UI commands of its name through ui_commands's registry (`gUiCommandRegistry->run(name, kind,
  arg)`: 0x58 select, 0x5D right, 0x5E left, 0x7A focus, 0x98 every frame with the step) and play
  menu sounds (0xD8 on a press, 0xEC on focus). Focus plays the model's highlight animations
  (0xC2 then a blend to 0xC3; select 0xB7, focus out 0xC4/0xC1); `focused` (0x184) gates select,
  which runs its command only for an item whose description kind (`desc->unk64`) is 2.
- Strings: "NULL" (`D_800B5BD0`, a header's inline literal), "NGN", "Name: "; floats 1.0, 0.1.
  The item named "NGN" (the high-score name entry) draws "Name: " before its text.
- Types: `UiCommandItem` (`include/types/ui_command_item.h`, now `#pragma interface`: the vtable
  stays an `INCLUDE_RODATA` after the literals, every body is ordinary in ROM order); field 0x184
  named `focused`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `render__13UiCommandItem` | draws the caption, colour 5 while it has the focus | NON_MATCHING tier 1: `this`/text drawer and the float constants swap registers |
| `focusIn__13UiCommandItem`, `select`, `pressDown`, `pressUp`, `pressLeft`, `pressRight`, `focusOut` | as above | matching |
| `_._13UiCommandItem`, `__13UiCommandItem`, `release`, `advance`, `reset` | | matching |
| `func_800D797C`..`func_800D7994`, `release{Up,Down,Left,Right}` | empty | matching |

## Open questions
- `func_800D797C`..`func_800D7994` are the empty `vfunc74`..`vfunc71` (actions 17..11); no name yet.
