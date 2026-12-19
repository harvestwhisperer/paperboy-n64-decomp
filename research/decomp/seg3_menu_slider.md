# src/seg3/menu_slider — MenuSlider, a slider menu item

## Summary
- Purpose: a menu item (ui_element's `UiElement`, 0x190 bytes) that is a slider: `value`
  (0..100, 50 at first) moves by `step` every update (`applyStep__10MenuSlider`, clamped) and poses the
  model at that share of its animation 0x4D (`stepAndPose__10MenuSlider`: frame = value / 100 * (length - 1)
  * 33, set with flag 0x10000 on, then `vfunc24(0)`). Focus (slot 60) plays sound 0xEC; the
  caption is drawn at (3, 1.5) in colour 5 and scale 1.1 while focused, colour 1 and 1.0
  otherwise. No factory makes it directly: sound_menu_slider and ui_vertical_slider derive from it (their
  actions set `step` to -1/0/+1 and report the value).
- Strings: "NULL" (unreferenced; stays a stub).
- Data owned: `.rodata` "NULL", the literals of `stepAndPose__10MenuSlider` and `render__10MenuSlider`, the vtable
  `_vt.10MenuSlider` (76 slots; stub). The linker's junk after the last literal (1.5f) is
  `pad/seg3_8012A1D4`.
- Types: `include/types/menu_slider.h` (`#pragma interface`: the vtable stays a stub).
- Emission: overrides and helpers in ROM order around the vtable stub; the slots after it are
  ordinary bodies (an inline tail in the original).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `stepAndPose__10MenuSlider` | steps the value; poses animation 0x4D at value% | slot 26 | matching | |
| `getSliderValue__10MenuSlider` | the value (u8) | ui_vertical_slider, slot 26 | matching | |
| `setSliderValue__10MenuSliderUc` | sets the value and `changed` | (none in us) | matching | |
| `applyStep__10MenuSlider` | value += step, clamped to 0..100 | `stepAndPose__10MenuSlider` | matching | |
| `select__10MenuSlider`, `focusOut__10MenuSlider`, `focusIn__10MenuSlider` | slots 62 (empty), 61 (focus off), 60 (focus on, sound 0xEC) | vtable, ui_vertical_slider | matching | |
| `_._10MenuSlider` | destructor | derived destructors | NON_MATCHING tier 1: needs its atlas name | `_._10MenuSlider` |
| `__10MenuSlider` | constructor (value 50) | derived constructors | NON_MATCHING tier 1: needs the vtable's name | `__10MenuSlider` |
| `release__10MenuSlider` | slot 24: the base's | vtable, derived | matching | |
| `advance__10MenuSliderl` | slot 26: `stepAndPose__10MenuSlider`, then the model's vfunc3(dt) | vtable, derived | matching | |
| `reset__10MenuSlider` | slot 57: the base's, then clears flag 0x10000 | vtable, derived | matching | |
| `render__10MenuSlider` | slot 27: draws the caption | vtable, derived | matching | |
| `getStep__10MenuSlider` | the step | | matching | |
| `func_801360D0`..`pressRight__10MenuSlider` | slots 74..63: empty or `return 1` | vtable | matching | |
| `setStep__10MenuSliderSc` | sets the step | | matching | |

## Open questions
- `stepAndPose__10MenuSlider` compares the animation index with a local 0 (`s32 first = 0;`): the ROM's
  `slti`/`bnel` needs the comparison against a register at expansion.

## Reported to the coordinator
- Renames: `_._10MenuSlider -> _._10MenuSlider`, `__10MenuSlider -> __10MenuSlider`,
  `_vt.10MenuSlider -> _vt.10MenuSlider` (auto).
