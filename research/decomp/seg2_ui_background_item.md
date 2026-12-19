# src/seg2/ui_background_item — UiBackgroundItem, a screen's backdrop UI element

## Summary
- Purpose: a subclass of ui_element's `UiElement` (vtable `_vt.16UiBackgroundItem`, constructor
  `__16UiBackgroundItem`, made by ui_manager's `makeBackgroundItem__9UiManagerP12ObjectRecord` with `new` of 0x184 bytes): a screen's
  backdrop model. `render` sets the track manager's clear colour from its properties (type 7,
  `ObjectRecord_Props7::color2`, passed by value as a `ColorRGBA`) before drawing; it takes no
  focus and ignores the pad (empty actions, the presses return 1).
- Strings: "NULL" (`D_800B5960`, a header's inline literal).
- Data owned: `.rodata` "NULL", the vtable (`_vt.16UiBackgroundItem`, 77 slots).
- Types: `UiBackgroundItem` (`include/types/ui_background_item.h`).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `focusOut__16UiBackgroundItem` | empty | vtable | matching | `focusOut__12Unk_800B5968` |
| `focusIn__16UiBackgroundItem` | empty | vtable | matching | `focusIn__12Unk_800B5968` |
| `_._16UiBackgroundItem` | destructor: vtable, `_._9UiElement` | vtable | matching | `_._16UiBackgroundItem` |
| `__16UiBackgroundItem` | constructor | ui_manager `makeBackgroundItem__9UiManagerP12ObjectRecord` | matching | `__16UiBackgroundItem` |
| `release__16UiBackgroundItem` | `UiElement::release` | vtable | matching | `release__12Unk_800B5968` |
| `advance__16UiBackgroundIteml` | `obj->update(steps)` | vtable | matching | `advance__12Unk_800B5968l` |
| `render__16UiBackgroundItem` | clear colour from props, `UiElement::render` | vtable | matching | `render__12Unk_800B5968` |
| `reset__16UiBackgroundItem` | `UiElement::reset`, flag 0x10000 on the model, animation 0 | vtable | matching | `reset__12Unk_800B5968` |
| `pressCRight__16UiBackgroundItem`..`select__16UiBackgroundItem` | empty actions (`vfunc74`..`vfunc71`, release*/press*, `select`); presses return 1 | vtable | matching | the slot names with `__16UiBackgroundItem` |

## Reported to the coordinator
- Renames applied in the pass 8 merge (`_vt.16UiBackgroundItem`, `_._16UiBackgroundItem`, `__16UiBackgroundItem` took the
  compiler's names); the slot overrides keep their placeholders (table above).
