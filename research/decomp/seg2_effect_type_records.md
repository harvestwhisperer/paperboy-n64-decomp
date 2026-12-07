# src/seg2/effect_type_records — EffectType2Record and EffectType1Record, the Master.EDB records of types 0x20000 and 0x10000

## Summary
- Purpose: two records (base `EffectRecord`), each destructor followed by its constructor. The
  TU's note (a possible cut before `_._17EffectType1Record`) stands: two classes, no section evidence.
- Types: both in `include/types/effect_type2_record.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._17EffectType2Record`, `_._17EffectType1Record` | destructors (unused) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._17EffectType2Record`, `_._17EffectType1Record` |
| `__17EffectType2Record`, `__17EffectType1Record` | constructors | effect_database | matching | `__17EffectType2Record`, `__17EffectType1Record` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
