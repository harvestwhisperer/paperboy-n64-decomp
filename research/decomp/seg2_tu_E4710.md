# src/seg2/tu_E4710 — Unk_8011C34C, the Master.EDB record of type 0x70000

## Summary
- Purpose: a record (base `Unk_8011AFC4`). `count` (16) handles of the resource `unk20` names go to list 5. Its two 1.0 literals are compiled (pad `pad/seg2_800BC9D8` after them).
- Types: `include/types/unk_8011C34C.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_8011C34C` | destructor (unused) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_8011C34C` |
| `func_8011C34C` | constructor | tu_E3450 | matching | `__12Unk_8011C34C` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
