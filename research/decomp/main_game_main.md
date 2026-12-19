# src/main/game_main — heap setup, the GameContext global, the error handlers, main

## Summary
- Purpose: (paperboy-n64 `8260.cpp`) `Game_InitHeaps` carves the main heap pool `gHeapPool`
  into the game's heaps (sizes from the frame dimensions `D_8006AAF0..F8`) and hands each id
  to its subsystem; the static constructor/destructor of the global `GameContext`
  `gGameContext`; the fatal-error handler `Error_Halt` (error code → message) and the
  assertion handler `__assert`, both `sprintf` into `sErrorText` and `break 7`;
  `Game_Main` is the game's main (setup, create, run, destroy).
- Strings: `"<NO PRETTYMSG>"`, `"%s,\nfile %s, line %d, (%s)"`, the error messages
  (`"Invalid error condition"`... `"Assertion Failed"`).
- Data owned: `.rodata` the strings and `Error_Halt`'s jump table, then 8 bytes of linker
  junk (`pad/main_800005B8`); `.data` `gGameContext` (`GameContext`, 0x650: a C++ global without
  initialiser lands in `.data`), the heap ids `D_8006AAD0..AAEC`; `.bss` `sErrorText` (error
  text).
- Types: `GameContext` (`include/types/game.h`).
- Versions: identical.
- Built `-O3` (Makefile `O3_SRCS`): every function small enough to inline is deferred to the end of the TU, in
  reverse order of definition, after the static pair; `Game_InitHeaps` is too large and stays in place. The TU
  matches whole, every section compiled.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Game_InitHeaps` | heap setup | `Game_Main` | matching | |
| `_GLOBAL_.I.gGameContext` | static constructor of `gGameContext` | `.ctors` | matching (compiler-made) | |
| `_GLOBAL_.D.gGameContext` | static destructor of `gGameContext` | `.dtors` | matching (compiler-made) | |
| `Error_Halt` | fatal error handler | many | matching | |
| `__assert` | assertion handler | many | matching | |
| `Game_Main` | main | boot | matching | |

## Notes
- The 8 bytes of junk after the jump table bring `"game.jam"` (`game_context`'s first literal, the target of its
  `.data` pointer `gArchiveName`) to a 16-byte boundary.
- `Game_InitHeaps`: one `size` variable for every heap, and `total = size = ...` for the first. Written as
  `size = ...; total = size;` the first call passes `total`, `size` loses its link to `$a1` and every constant goes to `$v1`.
