# src/main/tu_8E30 — Unk_80000680, a small flag-holding base (paperboy-n64 `StructTT`)

## Summary
- Purpose: `Unk_80000680` derives from `Unk_800009F0` (twelve empty virtuals, `tu_D260`) and adds
  a word flag at 0x08 and a byte at 0x0C, with set/clear accessors. `GameContext` (`tu_7FE0`)
  derives from it.
- Data owned: `.rodata` `_vt.12Unk_80000680`, then junk (`pad/main_80000718`).
- Types: `Unk_80000680` in `include/types/unk_80000680.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_80000680` | destructor (empty) | vtable | matching | |
| `func_80008260` | `unk8 = 0; unkC = 0` | | matching | |
| `func_8000826C` | `unk8 = 1; unkC = 0` | | matching | |
| `__12Unk_80000680` | constructor: `unk8 = 0` | `GameContext` | matching | |
| `func_80008294` | `unkC = 0` | | matching | |
| `func_8000829C` | returns `unk8` | | matching | |

## Open questions
- Vtable slots 13, 14, 16–18 are pure here; `GameContext` fills two of them.
