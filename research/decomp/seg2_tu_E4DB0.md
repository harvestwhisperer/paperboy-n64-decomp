# src/seg2/tu_E4DB0 — Unk_8011CB30, the effects' six resource lists

## Summary
- Purpose: `Unk_8011C9A4 lists[6]`, the one instance `D_80129590` (its `.data`, defined here;
  `pad/seg2_80129594` after it). List i's kind is i (`func_8011CA70`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011C9D0`, `func_8011CA24`, `func_8011CA2C`, `func_8011CA70` | per-list calls | tu_E1810 | matching |  |
| `_._12Unk_8011CB30` | destructor | tu_E1810 | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_8011CB30` |
| `func_8011CB30` | constructor | tu_E1810 | matching | `__12Unk_8011CB30` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
