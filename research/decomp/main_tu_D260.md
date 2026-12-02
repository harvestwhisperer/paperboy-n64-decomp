# src/main/tu_D260 — twelve empty virtuals of a base class

## Summary
- Purpose: the out-of-line bodies of `Unk_800009F0`'s twelve virtuals, all empty (`jr $ra`).
  The class is the base of `Unk_80000680` (`tu_8E30`, paperboy-n64's `StructTT`).
- Data owned: `.rodata` `_vt.12Unk_800009F0` (0x68), then the linker's junk (`pad/main_80000A58`).
- Types: `Unk_800009F0` in `include/types/unk_80000680.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8000C660`…`func_8000C6B8` | empty virtuals `vfunc12`…`vfunc1` (slot order reversed in ROM) | vtables only | matching | — |

## Open questions
- No constructor stores `_vt.12Unk_800009F0` (it is inlined away), so no instance of the base
  itself is seen.
