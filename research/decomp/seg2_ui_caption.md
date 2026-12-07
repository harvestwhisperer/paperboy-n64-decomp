# src/seg2/ui_caption — UiCaption, a blinking or scrolling caption

## Summary
- Purpose: a menu item (ui_element's `UiElement` plus 0x14 bytes; 0x198, made by the UI hub's
  `makeCaption__9UiManagerP12ObjectRecord`) that draws its description's caption (`ObjectRecord_Props5::caption` at 0x7C) in
  the description's colour (0..6) and scale (percent, 0xFF = 1.0). With `blinks` it shows for
  `onTime` and hides for `offTime`; with `scrolls` it moves up or down by `scrollStep` between
  `top` and `bottom`, wrapping to `start`; with neither it stands still. After `duration` it
  stops, marks the description hidden (`desc->setHidden__18ObjectRecord_Propsl(1)`) and hides the item; slot 60 starts it
  after `delay`.
- Strings: "NULL" (unreferenced, stays a stub).
- Data owned: `.rodata` "NULL", the literals of `render__9UiCaption` (still asm), the vtable
  `_vt.9UiCaption` (76 slots). The tutorial texts after the vtable belong to tutorial (its
  `gTutorialTexts` points at them); the `.rodata` cut is wrong there (see seg2_tutorial.md).
- Types: `include/types/ui_caption.h`; its properties block is type 5 (`ObjectRecord_Props5`,
  `UiCaption_Style` in `unk_800F1B78_props.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `render__9UiCaption` | slot 27: draws the caption (blinking, scrolling or still) | vtable | NON_MATCHING tier 2 | |
| `updateBlink__9UiCaptionlP19ObjectRecord_Props5` | blinks (dt, desc) | slot 26 | matching | |
| `focusIn__9UiCaption` | slot 60: delay from the description, event 0x7A | vtable | matching | |
| `_._9UiCaption`, `__9UiCaption` | destructor, constructor | hub | NON_MATCHING tier 1: needs atlas names | `_._9UiCaption`, `__9UiCaption` |
| `release__9UiCaption` | slot 24: base's | vtable | matching | |
| `updateScroll__9UiCaptionlP19ObjectRecord_Props5` | scrolls (dt, desc), using the text width (`getWidth__12TextRendererPCc`) | slot 26 | matching | |
| `advance__9UiCaptionl` | slot 26 (dt): model, blink, scroll | vtable | matching | |
| `reset__9UiCaption` | slot 57: base's, then resets the state (shown) | vtable | matching | |
| `setElapsed__9UiCaptionl` | sets the elapsed time | none in seg2 | matching | |
| `func_800E9DC4`..`focusOut__9UiCaption` | slots 74..61: empty or `return 1` | vtable | matching | |

## Reported to the coordinator
- Renames: `_._9UiCaption -> _._9UiCaption`, `__9UiCaption -> __9UiCaption`,
  `_vt.9UiCaption -> _vt.9UiCaption` (auto).
