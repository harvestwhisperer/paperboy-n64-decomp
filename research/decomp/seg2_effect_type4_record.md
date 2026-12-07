# src/seg2/effect_type4_record — EffectType4Record, the Master.EDB record of type 0x40000

## Summary
- Purpose: a record (base `EffectRecord`, effect_record), made by `EffectDatabase::addType4__14EffectDatabasePCc`.
- Types: `include/types/effect_type4_record.h` (also `EffectRecordVec3`, a vector the records hold,
  cleared z, y, x through an inline member: that order is the ROM's).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._17EffectType4Record` | destructor (unused: the database deletes through the base) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._17EffectType4Record` |
| `__17EffectType4Record` | constructor | effect_database | matching | `__17EffectType4Record` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
