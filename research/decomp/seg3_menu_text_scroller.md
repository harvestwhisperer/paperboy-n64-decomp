# src/seg3/menu_text_scroller — MenuTextScroller, scrolling text lines

## Summary
- Purpose: a menu item (ui_element's `UiElement`, 0x198 bytes, made by the UI hub's
  `makeScrollLines__9UiManagerP12ObjectRecord`) whose properties block (type 6, `ObjectRecord_Props6`) holds lines of text
  (0x20 bytes each) and their count: the credits-style scroller. Focus (slot 60) starts the
  lines at -10 with a line height of 1.2 and sends event 0x7A; every update (slot 26) moves them
  up by dt / 1000; once the last has passed (`end` = count * 1.2 + 12) they start again at -12 and
  the hub gets action 0 (`handleAction__9UiManagerUl(0)`). Drawing (slot 27) shows the lines between heights
  -8 and 12 at scale 0.8, fading those within 1 of either edge (render device vfunc46/47).
- Strings: "NULL" (unreferenced; stays a stub).
- Data owned: `.rodata` "NULL", the literals of slots 27, 60 and 26, the vtable `_vt.16MenuTextScroller`
  (stub, after `.align 3`: the 1.0f before it ends on a 4-byte boundary). The junk after the
  last literal (-12.0f) is `pad/seg3_8012A48C` (us 0xFFFFFFFF, pal 0).
- Types: `include/types/menu_text_scroller.h`.
- Emission: slot 60's literals come after the vtable, so the vtable stub sits before slot 60.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `render__16MenuTextScroller` | slot 27: draws the visible lines with fading | vtable | matching | |
| `pressLeft__16MenuTextScroller`, `pressRight__16MenuTextScroller`, `select__16MenuTextScroller`, `focusOut__16MenuTextScroller` | slots 65, 63 (`return 1`), 62, 61 (empty) | vtable | matching | |
| `focusIn__16MenuTextScroller` | slot 60: starts the scroll, event 0x7A | vtable | matching | |
| `_._16MenuTextScroller` | destructor | vtable | NON_MATCHING tier 1: needs its atlas name | `_._16MenuTextScroller` |
| `__16MenuTextScroller` | constructor | `makeScrollLines__9UiManagerP12ObjectRecord` | NON_MATCHING tier 1: needs the vtable's name | `__16MenuTextScroller` |
| `release__16MenuTextScroller` | slot 24: the base's | vtable | matching | |
| `advance__16MenuTextScrollerl` | slot 26: the model's vfunc3, scrolls, wraps | vtable | matching | |
| `reset__16MenuTextScroller` | slot 57: the base's | vtable | matching | |
| `func_801364F8`..`releaseRight__16MenuTextScroller` | slots 74..64: empty or `return 1` | vtable | matching | |

## Open questions
- `ObjectRecord_Props6::entries` are text lines (`char[0x20]`); the struct still calls them
  `ObjectRecord_Props6_Entry` with a `u8 unk0`, and `unk54` (their count) is read as unsigned.

## Reported to the coordinator
- Renames: `_._16MenuTextScroller -> _._16MenuTextScroller`, `__16MenuTextScroller -> __16MenuTextScroller`,
  `_vt.16MenuTextScroller -> _vt.16MenuTextScroller` (auto).
- Layout: `ObjectRecord_Props6::entries` as `char lines[0x8C][0x20]`, `unk54` as `u32 lineCount`
  (this TU's draw and focus code).
