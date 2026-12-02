# src/seg2/tu_E4630 — Unk_8011C26C and Unk_8011C2DC, the Master.EDB records of types 0x20000 and 0x10000

## Summary
- Purpose: two records (base `Unk_8011AFC4`), each destructor followed by its constructor. The
  TU's note (a possible cut before `_._12Unk_8011C2DC`) stands: two classes, no section evidence.
- Types: both in `include/types/unk_8011C26C.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_8011C26C`, `_._12Unk_8011C2DC` | destructors (unused) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_8011C26C`, `_._12Unk_8011C2DC` |
| `func_8011C26C`, `func_8011C2DC` | constructors | tu_E3450 | matching | `__12Unk_8011C26C`, `__12Unk_8011C2DC` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
