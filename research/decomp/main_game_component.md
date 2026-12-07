# src/main/game_component — twelve empty virtuals of a base class

## Summary
- Purpose: the out-of-line bodies of `GameComponent`'s twelve virtuals, all empty (`jr $ra`).
  The class is the base of `GameSessionBase` (`game_session_base`, paperboy-n64's `StructTT`).
- Data owned: `.rodata` `_vt.13GameComponent` (0x68), then the linker's junk (`pad/main_80000A58`).
- Types: `GameComponent` in `include/types/game_session_base.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8000C660`…`func_8000C6B8` | empty virtuals `vfunc12`…`vfunc1` (slot order reversed in ROM) | vtables only | matching | — |

## Open questions
- No constructor stores `_vt.13GameComponent` (it is inlined away), so no instance of the base
  itself is seen.
