# src/main/n64_font_set — N64FontSet, the font table with its own fonts

## Summary
- Purpose: `N64FontSet`, the `GolFontTable` (`gol_font_table`) that owns its fonts (an array of
  `N64Font`, the N64 font of `n64_font`) and the per-font arrays: character set strings
  (`GolString`), character arrays and their lengths. All allocated on heap `gFontSetHeapId`.
- Strings: `""` (assert).
- Data owned: `.rodata` `""` (literal), the vtable (`_vt.10N64FontSet`); `.data` `gFontSetHeapId` (-1;
  `N64FontSet_SetHeapId` sets it), padding (`pad/main_80072BD4`).
- Types: `N64FontSet` (`include/types/n64_font_set.h`), `N64Font`
  (`include/types/n64_font.h`, declared here for the array; its methods are `n64_font`'s).
- Callers: constructed in `n64_platform` (`__10N64FontSet`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `allocArrays__10N64FontSet` | `vfunc4`: allocate the fonts and the arrays | vtable | matching | |
| `N64FontSet_SetHeapId` | set the heap id | | matching | |
| `getFont__10N64FontSetl` | `vfunc10(i)`: font i | vtable | matching | |
| `freeArrays__10N64FontSet` | `vfunc6`: free the arrays | vtable | matching | |
| `clear__10N64FontSet` | `vfunc3`: free the fonts and arrays, then the base reset | vtable, dtor | matching | |
| `allocCharSet__10N64FontSetl` | `vfunc5(i)`: allocate character array i | vtable | matching | |
| `_._10N64FontSet`, `__10N64FontSet` | destructor, constructor (asm label) | `n64_platform` | matching | `_._10N64FontSet` (rename pending) |

## Reported to the coordinator
- Renames: `_vt.10N64FontSet _vt.10N64FontSet`, `_._10N64FontSet _._10N64FontSet`; optionally
  `__10N64FontSet __10N64FontSet` (it is called from `n64_platform`'s asm, so the label stays until
  then).
