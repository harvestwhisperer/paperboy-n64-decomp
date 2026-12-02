# src/seg2/tu_E4500 — Unk_8011C13C, the Master.EDB record of type 0x60000

## Summary
- Purpose: a record (base `Unk_8011AFC4`). Fields: first, last, rate, texture index.
- Types: `include/types/unk_8011C13C.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_8011C13C` | destructor (unused) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_8011C13C` |
| `func_8011C13C` | constructor | tu_E3450 | matching | `__12Unk_8011C13C` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
