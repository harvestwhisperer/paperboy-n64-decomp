# src/seg2/tu_E33D0 — Unk_8011B00C, the Master.EDB record of type 0x40000

## Summary
- Purpose: a record (base `Unk_8011AFC4`, tu_E3380), made by `Unk_8011C070::func_8011BDB8`.
- Types: `include/types/unk_8011B00C.h` (also `Unk_8011B00C_Sub`, a vector the records hold,
  cleared z, y, x through an inline member: that order is the ROM's).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_8011B00C` | destructor (unused: the database deletes through the base) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_8011B00C` |
| `func_8011B00C` | constructor | tu_E3450 | matching | `__12Unk_8011B00C` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
