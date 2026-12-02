# src/main/tu_2CD50 — Unk_800029A8, the font table with its own fonts

## Summary
- Purpose: `Unk_800029A8`, the `Unk_80001498` (`tu_17910`) that owns its fonts (an array of
  `Unk_80002A08`, the N64 font of `tu_2D1C0`) and the per-font arrays: character set strings
  (`GolString`), character arrays and their lengths. All allocated on heap `D_80072BD0`.
- Strings: `""` (assert).
- Data owned: `.rodata` `""` (literal), the vtable (`_vt.12Unk_800029A8`); `.data` `D_80072BD0` (-1;
  `func_8002C2CC` sets it), padding (`pad/main_80072BD4`).
- Types: `Unk_800029A8` (`include/types/unk_800029A8.h`), `Unk_80002A08`
  (`include/types/unk_80002A08.h`, declared here for the array; its methods are `tu_2D1C0`'s).
- Callers: constructed in `tu_39890` (`__12Unk_800029A8`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8002C150` | `vfunc4`: allocate the fonts and the arrays | vtable | matching | |
| `func_8002C2CC` | set the heap id | | matching | |
| `func_8002C2D8` | `vfunc10(i)`: font i | vtable | matching | |
| `func_8002C2F0` | `vfunc6`: free the arrays | vtable | matching | |
| `func_8002C3FC` | `vfunc3`: free the fonts and arrays, then the base reset | vtable, dtor | matching | |
| `func_8002C49C` | `vfunc5(i)`: allocate character array i | vtable | matching | |
| `_._12Unk_800029A8`, `__12Unk_800029A8` | destructor, constructor (asm label) | `tu_39890` | matching | `_._12Unk_800029A8` (rename pending) |

## Reported to the coordinator
- Renames: `_vt.12Unk_800029A8 _vt.12Unk_800029A8`, `_._12Unk_800029A8 _._12Unk_800029A8`; optionally
  `__12Unk_800029A8 __12Unk_800029A8` (it is called from `tu_39890`'s asm, so the label stays until
  then).
