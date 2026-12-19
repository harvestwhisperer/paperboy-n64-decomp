# src/seg3/ui_vertical_slider — UiVerticalSlider, a slider driven by actions 5-8

## Summary
- Purpose: menu_slider's slider (`MenuSlider`, 0x190 bytes, made by the UI hub's
  `makeSlider__9UiManagerP12ObjectRecord`) moved by actions 5 (`step` +1) and 7 (-1); actions 6 and 8 stop it and
  report the value (events 0x5B and 0x5C to `gUiCommandRegistry`); focus on/off send events 0x7A/0x7B
  (losing the focus keeps `focused`, unlike the base).
- Strings: "NULL" (unreferenced).
- Data owned: `.rodata` "NULL", the vtable `_vt.16UiVerticalSlider`.
- Types: `include/types/ui_vertical_slider.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `focusOut__16UiVerticalSlider`, `focusIn__16UiVerticalSlider` | slots 61, 60 | vtable | matching | |
| `releaseUp__16UiVerticalSlider`, `releaseDown__16UiVerticalSlider` | slots 68, 70: stop, report (0x5B, 0x5C) | vtable | matching | |
| `pressUp__16UiVerticalSlider`, `pressDown__16UiVerticalSlider` | slots 67, 69: step +1 / -1 | vtable | matching | |
| `render__16UiVerticalSlider` | slot 27: the base's | vtable | matching | |
| `_._16UiVerticalSlider` | destructor | vtable | NON_MATCHING tier 1: needs atlas names | `_._16UiVerticalSlider` |
| `__16UiVerticalSlider` | constructor | `makeSlider__9UiManagerP12ObjectRecord` | NON_MATCHING tier 1: needs the vtable's name | `__16UiVerticalSlider` |
| `release__16UiVerticalSlider`, `advance__16UiVerticalSliderl`, `reset__16UiVerticalSlider` | slots 24, 26, 57: the base's | vtable | matching | |

## Reported to the coordinator
- Renames: `_._16UiVerticalSlider -> _._16UiVerticalSlider`, `__16UiVerticalSlider -> __16UiVerticalSlider`,
  `_vt.16UiVerticalSlider -> _vt.16UiVerticalSlider` (auto).
