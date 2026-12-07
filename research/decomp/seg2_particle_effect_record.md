# src/seg2/particle_effect_record — ParticleEffectRecord, the Master.EDB record of type 0x30000

## Summary
- Purpose: a record (base `EffectRecord`). Floats at 0x28..0x38 and 0x84/0x88 (copied by `ParticleEffect::vfunc6`); `unk6C` names a list-2 resource.
- Types: `include/types/particle_effect_record.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._20ParticleEffectRecord` | destructor (unused) |  | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._20ParticleEffectRecord` |
| `__20ParticleEffectRecord` | constructor | effect_database | matching | `__20ParticleEffectRecord` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
