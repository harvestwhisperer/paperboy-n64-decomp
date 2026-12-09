# src/main/game_main — heap setup, the GameContext global, the error handlers, main

## Summary
- Purpose: (paperboy-n64 `8260.cpp`) `Game_InitHeaps` carves the main heap pool `gHeapPool`
  into the game's heaps (sizes from the frame dimensions `D_8006AAF0..F8`) and hands each id
  to its subsystem; the static constructor/destructor of the global `GameContext`
  `gGameContext`; the fatal-error handler `Error_Halt` (error code → message) and the
  assertion handler `__assert`, both `sprintf` into `gErrorText` and `break 7`;
  `Game_Main` is the game's main (setup, create, run, destroy).
- Strings: `"<NO PRETTYMSG>"`, `"%s,\nfile %s, line %d, (%s)"`, the error messages
  (`"Invalid error condition"`... `"Assertion Failed"`).
- Data owned: `.rodata` the strings and `Error_Halt`'s jump table, then 8 bytes of linker
  junk (`pad/main_800005B8`); `.data` `gGameContext` (`GameContext`, 0x650: a C++ global without
  initialiser lands in `.data`), the heap ids `D_8006AAD0..AAEC`; `.bss` `gErrorText` (error
  text).
- Types: `GameContext` (`include/types/game.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Game_InitHeaps` | heap setup | `Game_Main` | NON_MATCHING tier 2 | |
| `_GLOBAL_.I.gGameContext` | static constructor of `gGameContext` | `.ctors` | NON_MATCHING tier 1 (order only; see below) | `_GLOBAL_.I.Game_InitHeaps` (the compiler's name) |
| `_GLOBAL_.D.gGameContext` | static destructor of `gGameContext` | `.dtors` | NON_MATCHING tier 1 (order only) | `_GLOBAL_.D.Game_InitHeaps` |
| `Error_Halt` | fatal error handler | many | matching | |
| `__assert` | assertion handler | many | matching | |
| `Game_Main` | main | boot | matching | |

## Open questions
- TU boundaries (pass 3): a static constructor/destructor pair is emitted after a TU's
  ordinary functions; the 8 bytes of junk after the jump table bring `"game.jam"`
  (`game_context`'s first literal, the target of its `.data` pointer `gArchiveName`) to a 16-byte
  boundary.
- The static constructor/destructor: defining `GameContext gGameContext;` here makes the
  compiler emit `_GLOBAL_.D.D_8006A480` *before* `_GLOBAL_.I.D_8006A480` (checked with every
  `-O2` flag combination tried, `#pragma interface`/`implementation`, statics, class
  statics); the ROM has the constructor first, in all four TUs with such pairs
  (`game_main`, `n64_app`, `gol_font_base`, `tiled_surface`). Only `-O3`/`-finline-functions` emits I
  before D, and it emits the whole TU in reverse order. So the pair stays asm and
  `gGameContext` stays `extern`.
- Pass 8: the TU was compiled with `-O3` (GCC 2.8.1: `-O2 -finline-functions`). Under it every
  function small enough to inline (`Error_Halt`, `__assert`, `Game_Main`, the static pair) is
  deferred and written at the end of the TU in reverse order of definition, the static pair
  first (it is created last); `Game_InitHeaps` is too large and comes out in place. Source
  order `Game_InitHeaps`, `GameContext gGameContext;`, `Game_Main`, `__assert`, `Error_Halt`
  gives the ROM's order, and `_GLOBAL_.I`/`_GLOBAL_.D`, `Error_Halt`, `__assert`, `Game_Main`
  all match (`build/scratch` experiment). Needs a per-file `-O3` in the Makefile (reported).
  Until then the global is defined under `NON_MATCHING` (tier 1: same code, other order). The
  compiler names the pair after the TU's first global definition: `_GLOBAL_.I.Game_InitHeaps`.
- `Error_Halt`/`__assert`/`Game_Main` are ordinary functions: an unreferenced
  non-member `inline` function is never emitted.
