# src/main/tu_8660 — GameContext, the game object

## Summary
- Purpose: `GameContext` (paperboy-n64's name, behaviour) creates the app (`Unk_80000B78`)
  with the title `Paperboy` and the archive name `D_8006AAFC` (`"game.jam"`), sets the display
  mode, starts the audio manager (`Unk_80000830`, dir `GAMEDATA\AUDIO`, 0x14 channels), DMAs
  seg2 in (`seg2_ROM_START`..`seg3_ROM_START` → `D_800B1700`..`D_80129690`), sets every
  subsystem's heap id, runs seg2's static constructors (`func_80007D14`), loops
  `func_800BFF50` (the game state machine, `tu_88330`) while `unk54.unkB4`, then runs seg2's
  (empty) destructor list.
- Strings: `"game.jam"` (first literal: `D_8006AAFC` is a global `char*` to it),
  `"Paperboy"`, `"GAMEDATA\\AUDIO"`, `"GAMEDATA"`.
- Data owned: `.rodata` the strings, `_vt.11GameContext` (compiled), the constructor's floats
  80 and 4 (literals); `.data` frame dimensions `D_8006AAF0..F8` (320, 240, 16),
  `D_8006AAFC` (`"game.jam"`), `D_8006AB00` (127.0f), `D_8006AB04` (the instance pointer),
  `D_8006AB10` (the `GameSubContext` pointer; it may be `tu_8DA0`/`tu_8EB0`'s first `.data`:
  16-aligned, set by `GameSubContext`'s constructor).
- Types: `GameContext` (`include/types/game.h`).
- Versions: `func_80007DE0` calls `osViBlack(1)` in pal only.
- Emission: everything is ordinary except the constructor and the accessors after it, which
  are `inline` (reverse order) so the constructor's floats follow the vtable as in the ROM.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80007A60` | load seg2, set heaps, run the game | matching |
| `func_80007CB8` | run seg2's static destructors | matching |
| `func_80007D14` | run seg2's static constructors | matching |
| `func_80007D70` | stop audio, release the display | matching |
| `func_80007DE0` | set the display mode, start audio | matching |
| `func_80007EC4` | run | matching |
| `func_80007F10` | delete the app | matching |
| `func_80007F54` | create the app | matching |
| `_._11GameContext`, `__11GameContext` | destructor, constructor | matching |
| `func_800080F8`…`func_80008194` | accessors | matching |

## Open questions
- `"game.jam"` was thought unreferenced: `D_8006AAFC` (`.data`) points to it, and
  `func_80007F54` passes it to the app's `vfunc2`. The C still reads `D_8006AAFC` as an
  `extern s32` until the TU's `.data` is defined in C (`D_800005C0`, `D_800005CC` are stubs).
