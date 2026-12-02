# src/main/tu_8260 — heap setup, the GameContext global, the error handlers, main

## Summary
- Purpose: (paperboy-n64 `8260.cpp`) `func_80007660` carves the main heap pool `D_800768F0`
  into the game's heaps (sizes from the frame dimensions `D_8006AAF0..F8`) and hands each id
  to its subsystem; the static constructor/destructor of the global `GameContext`
  `D_8006A480`; the fatal-error handler `func_800078DC` (error code → message) and the
  assertion handler `__assert`, both `sprintf` into `D_80079360` and `break 7`;
  `func_800079F4` is the game's main (setup, create, run, destroy).
- Strings: `"<NO PRETTYMSG>"`, `"%s,\nfile %s, line %d, (%s)"`, the error messages
  (`"Invalid error condition"`... `"Assertion Failed"`).
- Data owned: `.rodata` the strings and `func_800078DC`'s jump table, then 8 bytes of linker
  junk (`pad/main_800005B8`); `.data` `D_8006A480` (`GameContext`, 0x650: a C++ global without
  initialiser lands in `.data`), the heap ids `D_8006AAD0..AAEC`; `.bss` `D_80079360` (error
  text).
- Types: `GameContext` (`include/types/game.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80007660` | heap setup | `func_800079F4` | NON_MATCHING tier 2 | |
| `func_80007898` | static constructor of `D_8006A480` | `.ctors` | asm (see below) | `_GLOBAL_.I.D_8006A480` |
| `func_800078B8` | static destructor of `D_8006A480` | `.dtors` | asm (see below) | `_GLOBAL_.D.D_8006A480` |
| `func_800078DC` | fatal error handler | many | matching | |
| `__assert` | assertion handler | many | matching | |
| `func_800079F4` | main | boot | matching | |

## Open questions
- TU boundaries (pass 3): a static constructor/destructor pair is emitted after a TU's
  ordinary functions; the 8 bytes of junk after the jump table bring `"game.jam"`
  (`tu_8660`'s first literal, the target of its `.data` pointer `D_8006AAFC`) to a 16-byte
  boundary.
- The static constructor/destructor: defining `GameContext D_8006A480;` here makes the
  compiler emit `_GLOBAL_.D.D_8006A480` *before* `_GLOBAL_.I.D_8006A480` (checked with every
  `-O2` flag combination tried, `#pragma interface`/`implementation`, statics, class
  statics); the ROM has the constructor first, in all four TUs with such pairs
  (`tu_8260`, `tu_D730`, `tu_18120`, `tu_1AA60`). Only `-O3`/`-finline-functions` emits I
  before D, and it emits the whole TU in reverse order. So the pair stays asm and
  `D_8006A480` stays `extern`.
- `func_800078DC`/`__assert`/`func_800079F4` are ordinary functions: an unreferenced
  non-member `inline` function is never emitted.
