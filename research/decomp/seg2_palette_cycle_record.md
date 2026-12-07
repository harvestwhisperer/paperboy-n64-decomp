# src/seg2/palette_cycle_record — PaletteCycleRecord, the Master.EDB record of type 0x60000

## Summary
- Purpose: a record (base `EffectRecord`). Fields: first, last, rate, texture index.
- Types: `include/types/palette_cycle_record.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._18PaletteCycleRecord` | destructor (unused) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._18PaletteCycleRecord` |
| `__18PaletteCycleRecord` | constructor | effect_database | matching | `__18PaletteCycleRecord` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
