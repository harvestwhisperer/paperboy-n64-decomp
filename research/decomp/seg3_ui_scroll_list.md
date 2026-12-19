# src/seg3/ui_scroll_list — UiScrollList, a scrolling list of captions

## Summary
- Purpose: a UI element (ui_element's `UiElement` plus 8 bytes; 0x18C, made by the screen
  manager's `makeCaptionList__9UiManagerP12ObjectRecord`) that shows the element chain under its `links[UI_LINK_CHILD]` as a
  list, `rows` items at a time (`top`..`bottom`), `spacing` apart. Up/down (slots 67/69) move the
  selection (`selected`), scroll the list when the selection leaves the shown rows, play sound
  0xD8 and set the "SCUA"/"SCDA" arrows' animations (0xB7 moving, 0xC1 still). It is the kind-8
  element (`UiElement::isList__9UiElement`): the screen manager lays it out again
  (`UiScrollList_Relayout`) whenever it shows one. `insertItem__12UiScrollListUclPCcN23`/`removeItem__12UiScrollListSc` insert/remove an item
  (a new object-list record "UI Static" for kind 0x11, else "UI BUTTON", linked to its
  neighbours through link names 1/4/5 and the kind-8 parent's names[3]); nothing in the ROM calls
  them.
- Strings: "NULL" (an unused helper's literal, first in `.rodata`), "SCUA", "SCDA",
  "UI Static", "UI BUTTON".
- Emission: built `-O3` (`O3_SRCS`): the six large functions (`pressUp` to `removeItem`) in place, the rest
  after the vtable in reverse source order. `pressUp` is in place only because it reads `selected` through
  `getSelected` (73 RTL instructions, limit 72).
- Data owned: `.rodata` the literals above, two direction vectors (local aggregate copies), the
  vtable `_vt.12UiScrollList` (76 slots), then `render__12UiScrollList`'s float literals. No `.data`. The 8 bytes after
  the literals are linker junk: `pad/seg3_8012B198`.
- Types: `include/types/ui_scroll_list.h`. Its properties block is type 3
  (`ObjectRecord_Props3`): 0x54 is the spacing (a float; ui_manager's "TIME" element uses the
  same word as an `s32`), 0x58 the rows shown.
- Versions: identical code; pal's literals carry other junk after them.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `pressUp__12UiScrollList` | slot 67 (action 5): up | vtable | matching | |
| `updateScrollArrows__12UiScrollList` | sets the scroll arrows' animations | slot 60, `scrollItems__12UiScrollListSc` | matching | |
| `pressDown__12UiScrollList` | slot 69 (action 7): down | vtable | matching | |
| `scrollItems__12UiScrollListSc` | moves the items by `dir` rows, shows the rows top..bottom | slots 67/69, `UiScrollList_Relayout` | matching | |
| `insertItem__12UiScrollListUclPCcN23` | inserts an item | none | matching | |
| `removeItem__12UiScrollListSc` | removes an item | none | matching | |
| `getItem__12UiScrollListSc` | the item at `index` | `insertItem__12UiScrollListUclPCcN23` (inlined in `removeItem__12UiScrollListSc`) | matching | |
| `placeItems__12UiScrollListf` | places the items down from height `y` | `insertItem__12UiScrollListUclPCcN23` (inlined in `removeItem__12UiScrollListSc`) | matching | |
| `isItemShown__12UiScrollListUc` | whether item `index` is shown | `scrollItems__12UiScrollListSc` | matching | |
| `pressLeft__12UiScrollList`, `pressRight__12UiScrollList` | slots 65, 63: sound 0xD8, return 1 | vtable | matching | |
| `focusOut__12UiScrollList` | slot 61: nothing | vtable | matching | |
| `focusIn__12UiScrollList` | slot 60: arrows, focus to the first item (`moveFocus__9UiManagerP9UiElement`) | vtable | matching | |
| `render__12UiScrollList` | slot 27: draws the caption | vtable | matching | |
| `_._12UiScrollList` | destructor | vtable | matching | `_._12UiScrollList` |
| `__12UiScrollList` | constructor (asm label) | `makeCaptionList__9UiManagerP12ObjectRecord` | matching | `__12UiScrollList` |
| `release__12UiScrollList`, `advance__12UiScrollListl` | slots 24, 26: base's, `obj->vfunc3` | vtable | matching | |
| `getRowsShown__12UiScrollList`, `getRowSpacing__12UiScrollList` | the properties' rows, spacing | slot 57 | matching | |
| `UiScrollList_Relayout` | lays out a kind-8 element again | ui_manager | matching | |
| `getItemCount__12UiScrollList` | counts the items with a caption | none | matching | |
| `reset__12UiScrollList` | slot 57: starts: rows and spacing from the properties | vtable | matching | |
| `getSelected__12UiScrollList` | `selected` | none | matching | |
| `pressCRight__12UiScrollList`..`select__12UiScrollList` | slots 74..62: nothing | vtable | matching | |

## Open questions
- The item walks peel their first item (`i = 0`, then a loop from 1) and test the item at the
  top of every turn (`while (1) { if (e == NULL) break; ... }`): written so here because that is
  what matched; the original may have used an iteration macro.

## Reported to the coordinator
- `ObjectRecord_Props3::unk54` is an `s32` for "TIME" and an `f32` for the list: a union
  (`getRowSpacing__12UiScrollList` reads it through a cast).
