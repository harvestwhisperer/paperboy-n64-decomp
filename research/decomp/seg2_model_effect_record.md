# src/seg2/model_effect_record — ModelEffectRecord, the Master.EDB record of type 0x50000

## Summary
- Purpose: a record (base `EffectRecord`). Its `unk20` names a resource loaded into list 1.
- Types: `include/types/model_effect_record.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._17ModelEffectRecord` | destructor (unused) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._17ModelEffectRecord` |
| `__17ModelEffectRecord` | constructor | effect_database | matching | `__17ModelEffectRecord` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
