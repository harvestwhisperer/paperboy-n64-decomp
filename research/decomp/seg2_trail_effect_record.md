# src/seg2/trail_effect_record — TrailEffectRecord, the Master.EDB record of type 0x70000

## Summary
- Purpose: a record (base `EffectRecord`). `count` (16) handles of the resource `unk20` names go to list 5. Its two 1.0 literals are compiled (pad `pad/seg2_800BC9D8` after them).
- Types: `include/types/trail_effect_record.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._17TrailEffectRecord` | destructor (unused) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._17TrailEffectRecord` |
| `__17TrailEffectRecord` | constructor | effect_database | matching | `__17TrailEffectRecord` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
