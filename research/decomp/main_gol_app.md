# src/main/gol_app — GolApp, the application base class

## Summary
- Purpose: `GolApp` (Lego Racers name, tentative), the application object: flags at 0x00, an
  embedded file object (`io`, a `RomFile` leaf `GolFile`), one archive (`GolFileSource`),
  pointers to the display/handler objects, timing fields (0x90/0x94: frame time and its cap).
  The game's subclass is `N64App` (`n64_app`).
- Data owned: `.rodata` `_vt.6GolApp` (14 virtuals: the destructor, 2 here, the rest pure) and
  the compiler's local copy of `_vt.12Unk_80000AE0` (`D_80000AE0`, emitted because the
  constructor builds the embedded file object), then junk (`pad/main_80000B68`).
- Types: `GolApp`, `Unk_8000C780`, `Unk_8000C74C` in `include/types/app.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `closeArchives__6GolApp` | closes every archive | | matching | |
| `setDisplayMode__6GolAppllll` | `vfunc8`: forwards to `vfunc9` | vtable | matching | |
| `func_8000C74C` | calls `unk88->vfunc1()` if set | | matching | |
| `swapBuffers__6GolApp` | `vfunc1`: `unk70->vfunc6()` | vtable | matching | |
| `releaseDisplay__6GolApp` | calls `vfunc10()` | | matching | |
| `_._6GolApp` | destructor: clears the fields | vtable | matching | |
| `__6GolApp` | constructor | `N64App`'s | matching | |
| `reset__6GolApp` | resets the fields (the destructor's body) | | matching | |
| `getFlags__6GolApp`…`isOpen__6GolApp` | accessors: flags, archive i, counts, timings, pointers | | matching | |
| `func_8000CB14` | the compiler's local copy of `GolFile`'s destructor | local vtable | matching | |

## Open questions
- What `Unk_8000C780` (`unk70`) and `Unk_8000C74C` (`unk88`) are: only virtual calls are seen.
