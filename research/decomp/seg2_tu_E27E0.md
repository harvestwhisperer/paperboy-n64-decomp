# src/seg2/tu_E27E0 — Unk_800BC8F8, the effect of Master.EDB type 0x30000

## Summary
- Purpose: takes a resource from list 2 of `D_80129590` (the record `Unk_8011C19C` names it
  in `unk6C`), steps it (`func_801234F4`) and moves it to the owner's position plus an offset
  (`func_80123654`); every record period while `enabled` it calls `func_8011A760(0, NULL, -1)`.
  `func_8011A580` lays out a string one character at a time along the owner's facing
  (`strlen`, owner slot 30, `func_8011562C` on `D_80129060`) through `func_8011A760`.
- Data owned: two literals (1.0, 32.0) in the asm functions, the vtable.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011A400` | slot 3: update | vtable | NON_MATCHING tier 1: v0/v1 swapped in the offset add |  |
| `func_8011A580` | lay out a string |  | asm (not drafted) |  |
| `func_8011A760` | emit one character |  | asm (not drafted) |  |
| `func_8011ABD8`, `func_8011AC7C`, `func_8011AC98`, `func_8011AD0C` | slots 12, 10, 9, 2 | vtable | matching |  |
| `func_8011ABF4` | slot 11: sets the handle, sets the resource up (`func_801245C4`) | vtable | NON_MATCHING tier 2: argument load order |  |
| `func_8011ACB4`, `func_8011AD28` | slot 4: draw (`func_801238E8`); slot 6: copies the record | vtable | matching |  |
| destructor, constructor |  | factory | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_800BC8F8`, `__12Unk_800BC8F8` |
| `func_8011AE1C`..`func_8011AE50` | slots 8/7, float accessors (unused) |  | matching |  |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
