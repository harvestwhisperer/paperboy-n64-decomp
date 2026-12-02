# src/seg2/tu_E4490 — Unk_8011C0CC, the Master.EDB record of type 0x50000

## Summary
- Purpose: a record (base `Unk_8011AFC4`). Its `unk20` names a resource loaded into list 1.
- Types: `include/types/unk_8011C0CC.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_8011C0CC` | destructor (unused) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_8011C0CC` |
| `func_8011C0CC` | constructor | tu_E3450 | matching | `__12Unk_8011C0CC` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
