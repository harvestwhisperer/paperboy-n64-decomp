# src/seg3/sound_menu_slider — SoundMenuSlider, the sound menu's sliders

## Summary
- Purpose: menu_slider's slider (`MenuSlider`) as the sound menu's "SDSE" and "SDM" items
  (0x190 bytes, made by the UI hub's `makeSoundSlider__9UiManagerP12ObjectRecord`). Drawing (slot 27) places them on the
  skeleton root of the "SDRD" element (the ui_model_item placement: rotation, root scaled by the
  model's `unk40`, z + 0.1) and, for "SDM", draws "BACK" at (-1, -5.3) there. Action 3 sets
  `step` +1, action 1 -1; while it moves, every update sends event 0x5D (up) or 0x5E (down)
  with the value (slot 26). Actions 2, 4, 5 and 7 stop it and call the sound player's
  `stopAll__9SfxPlayer`; focus on/off send events 0x7A/0x7B.
- Strings: "NULL", "SDSE", "SDM", "SDRD", "BACK" (stubs while slot 27 is parked).
- Data owned: `.rodata` "NULL", slot 27's literals, the vtable `_vt.15SoundMenuSlider` (stub).
- Types: `include/types/sound_menu_slider.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `render__15SoundMenuSlider` | slot 27: placement on "SDRD", "BACK", the slider's draw | vtable | NON_MATCHING tier 1 (s0/s1) | |
| `focusOut__15SoundMenuSlider`, `focusIn__15SoundMenuSlider` | slots 61, 60: focus off/on, events 0x7B/0x7A | vtable | matching | |
| `releaseRight__15SoundMenuSlider`, `releaseLeft__15SoundMenuSlider`, `pressDown__15SoundMenuSlider`, `pressUp__15SoundMenuSlider` | slots 64, 66, 69, 67: stop | vtable | matching | |
| `pressRight__15SoundMenuSlider`, `pressLeft__15SoundMenuSlider` | slots 63, 65: step +1 / -1 | vtable | matching | |
| `_._15SoundMenuSlider` | destructor | vtable | NON_MATCHING tier 1: needs atlas names | `_._15SoundMenuSlider` |
| `__15SoundMenuSlider` | constructor | `makeSoundSlider__9UiManagerP12ObjectRecord` | NON_MATCHING tier 1: needs the vtable's name | `__15SoundMenuSlider` |
| `release__15SoundMenuSlider`, `advance__15SoundMenuSliderl`, `reset__15SoundMenuSlider` | slots 24, 26 (reports the value), 57 | vtable | matching | |

## Reported to the coordinator
- Renames: `_._15SoundMenuSlider -> _._15SoundMenuSlider`, `__15SoundMenuSlider -> __15SoundMenuSlider`,
  `_vt.15SoundMenuSlider -> _vt.15SoundMenuSlider` (auto).
