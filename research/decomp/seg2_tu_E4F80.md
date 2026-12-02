# src/seg2/tu_E4F80 — Unk_800BC9F0, the effect of Master.EDB type 0x10000

## Summary
- Purpose: an effect that adds nothing: slots 2-4, 6, 9-12 call the base's (`Unk_800BC6D0::vfuncN`); slots 7/8 stay the base's.
- Data owned: `.rodata` vtable `_vt.12Unk_800BC9F0`.
- Types: `include/types/unk_800BC9F0.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011CBA0..func_8011CC68` | slots 12, 11, 10, 9, 4, 3, 2, 6 | vtable | matching |  |
| destructor, constructor |  | factory | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_800BC9F0`, `__12Unk_800BC9F0` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
