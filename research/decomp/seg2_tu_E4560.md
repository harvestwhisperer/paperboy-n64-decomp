# src/seg2/tu_E4560 — Unk_8011C19C, the Master.EDB record of type 0x30000

## Summary
- Purpose: a record (base `Unk_8011AFC4`). Floats at 0x28..0x38 and 0x84/0x88 (copied by `Unk_800BC8F8::vfunc6`); `unk6C` names a list-2 resource.
- Types: `include/types/unk_8011C19C.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_8011C19C` | destructor (unused) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_8011C19C` |
| `func_8011C19C` | constructor | tu_E3450 | matching | `__12Unk_8011C19C` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
