# src/main/tu_D2C0 — GolApp, the application base class

## Summary
- Purpose: `GolApp` (Lego Racers name, tentative), the application object: flags at 0x00, an
  embedded file object (`io`, a `RomFile` leaf `Unk_80000AE0`), one archive (`GolFileSource`),
  pointers to the display/handler objects, timing fields (0x90/0x94: frame time and its cap).
  The game's subclass is `Unk_80000B78` (`tu_D730`).
- Data owned: `.rodata` `_vt.6GolApp` (14 virtuals: the destructor, 2 here, the rest pure) and
  the compiler's local copy of `_vt.12Unk_80000AE0` (`D_80000AE0`, emitted because the
  constructor builds the embedded file object), then junk (`pad/main_80000B68`).
- Types: `GolApp`, `Unk_8000C780`, `Unk_8000C74C` in `include/types/app.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8000C6C0` | closes every archive | | matching | |
| `func_8000C71C` | `vfunc8`: forwards to `vfunc9` | vtable | matching | |
| `func_8000C74C` | calls `unk88->vfunc1()` if set | | matching | |
| `func_8000C780` | `vfunc1`: `unk70->vfunc6()` | vtable | matching | |
| `func_8000C7AC` | calls `vfunc10()` | | matching | |
| `_._6GolApp` | destructor: clears the fields | vtable | matching | |
| `__6GolApp` | constructor | `Unk_80000B78`'s | matching | |
| `func_8000C9B8` | resets the fields (the destructor's body) | | matching | |
| `func_8000C9F8`…`func_8000CB08` | accessors: flags, archive i, counts, timings, pointers | | matching | |
| `func_8000CB14` | the compiler's local copy of `Unk_80000AE0`'s destructor | local vtable | matching | |

## Open questions
- What `Unk_8000C780` (`unk70`) and `Unk_8000C74C` (`unk88`) are: only virtual calls are seen.
