# src/main/tu_7FE0 — boot-time game setup: Controller Pak text, heaps, error handler, GameContext

## Summary
- Purpose: (paperboy-n64 `7FE0.cpp` + `8260.cpp`) Controller Pak character converters
  (`func_800073E0` N64 font → ASCII, `func_8000752C` ASCII → N64 font); `func_80007660` carves
  the main heap pool `D_800768F0` into the game's heaps (sizes from the frame buffer
  dimensions `D_8006AAF0..F8`) and hands each id to its subsystem; the static
  constructor/destructor of the global `GameContext` `D_8006A480`; the fatal-error handler
  `func_800078DC` (error code → message) and the assertion handler `__assert`, both
  `sprintf` into `D_80079360` and `break 7`; `func_800079F4` is the game's main
  (setup, create, run, destroy). `GameContext` (paperboy-n64's name, behaviour) creates the
  app (`Unk_80000B78`) with the title `Paperboy`, sets the display mode, starts the audio
  manager (`Unk_80000830`, dir `GAMEDATA\AUDIO`, 0x14 channels), DMAs seg2 in
  (`seg2_ROM_START`..`seg3_ROM_START` → `D_800B1700`..`D_80129690`), sets every subsystem's
  heap id, runs seg2's static constructors (`func_80007D14`), loops `func_800BFF50` (the game
  state machine, `tu_88330`) while `unk54.unkB4`, then runs seg2's (empty) destructor list.
- Strings: error messages (`"Invalid error condition"`... `"Assertion Failed"`),
  `"<NO PRETTYMSG>"`, `"%s,\nfile %s, line %d, (%s)"`, `"game.jam"` (unreferenced),
  `"Paperboy"`, `"GAMEDATA\\AUDIO"`, `"GAMEDATA"`.
- Data owned: `.rodata` the strings, `func_800078DC`'s jump table, `_vt.11GameContext`
  (compiled), the constructor's floats 80 and 4 (literals); `.data` the heap ids
  `D_8006AAD0..AAEC`, frame dimensions, `D_8006AB04` (the GameContext instance pointer),
  `D_8006AB10` (the GameSubContext one); `.bss` `D_8006A480`, `D_80079360` (error text).
- Types: `GameContext` in `include/types/game.h` (new; from paperboy-n64's `8260.cpp`).
- Versions: `func_80007DE0` calls `osViBlack(1)` in pal only.
- Emission: everything from `func_80007A60` on is ordinary except the constructor and the
  accessors after it, which are `inline` (reverse order) so the constructor's floats follow
  the vtable as in the ROM.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800073E0` | Pak font → ASCII | matching |
| `func_8000752C` | ASCII → Pak font | matching |
| `func_80007660` | heap setup | NON_MATCHING tier 2 |
| `func_80007898` | static constructor of `D_8006A480` | asm (compiler-made; TU cut) |
| `func_800078B8` | static destructor of `D_8006A480` | asm (compiler-made; TU cut) |
| `func_800078DC` | fatal error handler | NON_MATCHING tier 1 (code matches; linker padding) |
| `__assert` | assertion handler | matching |
| `func_800079F4` | main | matching |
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
- TU boundaries: GCC writes a TU's static constructor/destructor functions after its ordinary
  functions and before its deferred inline bodies. `func_80007898`/`func_800078B8` in the
  middle of this TU, and the 8 bytes of padding after `func_800078DC`'s jump table that bring
  `"game.jam"` (0x800005C0) to a 16-byte boundary, point to cuts before `func_80007660`
  (already suspected) and before `func_80007A60`, with `func_800078DC`/`__assert`/
  `func_800079F4` as inline bodies of the middle TU (their string order then needs no trick).
- Written out by hand, `new (&D_8006A480) GameContext;` and `D_8006A480.~GameContext();` (with
  an inline placement `operator new`) match `func_80007898`/`func_800078B8`; they stay asm because
  the compiler makes them from the global's definition, which belongs to the TU that ends here.
- `"game.jam"` is unreferenced: a string of an inline body never emitted.

## Reported to the coordinator
- Renames: `__assert -> __assert` (tentative: paperboy-n64, behaviour: formats
  msg/file/line and breaks).
- TU cuts above; `__assert`, `func_800079F4` split out of `func_800078DC` (new rows).
