# src/main/tu_48AD0 — ControllerDevice: one N64 controller port

## Summary
- Purpose: the `InputDevice` for one controller port: reads its `OSContPad` (buttons, stick with
  a dead zone, normalised to [-1, 1] over 75 units), reports button and stick changes to the
  callback, and forwards Rumble Pak / Controller Pak requests to its `N64ControllerSystem`
  (`pakCheck`, `pakInit`, `func_800483C4`, `func_80048414`, which map the libultra result to
  0-3 through `func_8004836C`).
- Strings: none.
- Data owned: .rodata `D_80004E10`-`D_80004E3C` (75.0, 1.0, -1.0 of each inlined
  `stickValue`, two per function; scope `literal`), `_vt.16ControllerDevice` (still `INCLUDE_RODATA`: `#pragma interface`
  in `input_device.h`), `D_80004F78`-`D_80004F80` (75.0, 1.0, -1.0 of `func_80048758`; scope
  `literal`; the junk after them is `pad/main_80004F84`).
- Types: `ControllerDevice` (`include/types/input/input_device.h`): the previous pad state at
  0x9C is one `OSContPad prev` (was four fields): `vfunc6` copies it as a 6-byte struct
  (`lwl/lwr` + `lh`).
- Versions: pal has 0x10 more bytes at the end, kept as the stubs `func_pal_80048A54` /
  `func_pal_80048A5C`: copies of `func_8004836C`'s tail and of a `lui` (linker junk, not code).
- Source: paperboy-n64 `src/48AD0.cpp`; its parked `init` matches here, and its drafts of
  `func_80047ED0` and `vfunc6` match with the stick scaling as a `static inline` helper
  (`stickValue`, the body of `func_80048758`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80047ED0` | sends stick movement as axis press/release codes | matching |
| `func_80048024` (`vfunc6`) | per-frame update: buttons, sticks, then `InputDevice` update | matching |
| `func_80048250` .. `func_80048298` | empty / zero virtuals | matching |
| `getAxisRaw`, `pakCheck` | | matching |
| `func_8004836C` | libultra Pak result → 0 ok / 1 none / 3 / 2 | matching |
| `func_800483C4`, `func_80048414`, `pakInit` | motor stop / start / init through the system | matching |
| `onRepeat__16ControllerDevicelf` | sets a stick value | matching |
| `onInput__16ControllerDevicelll` | updates the button state and calls the callback | NON_MATCHING tier 1: value and index in other registers |
| `getAxisValue`, `getButtonState`, `func_8004869C`, `func_80048758` | | matching |
| `disconnect`, `func_8004880C`, `init`, `_._16ControllerDevice`, `__16ControllerDevice` | lifecycle, bind to a port | matching |
| `func_800489A8` .. `func_80048A00`, `setDeadzone`, `getAxisCount`, `getButtonCount` | accessors | matching |

## Atlas
- Deleted `func_800483BC` and `func_80048694`: `j` targets inside `func_8004836C` (its
  `return 2`) and `getButtonState` (its `return 0`), not functions; the C emits them as part of
  those functions.

## Open questions
- `func_80048024` is `vfunc6` (slot 6, the per-frame update) and the others keep paperboy-n64's
  slot names; no names with evidence yet.

## Reported to the coordinator (pass 3)
- `func_pal_80048A54`/`func_pal_80048A5C` are linker junk, not functions: cut them as a pal-only
  `pad/` textbin after `tu_48AD0` and delete the two rows (needs config/tus edits outside M1's list).
