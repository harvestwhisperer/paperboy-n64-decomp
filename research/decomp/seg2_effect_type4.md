# src/seg2/effect_type4 — EffectType4, the effect of Master.EDB type 0x40000

## Summary
- Purpose: an effect that adds nothing: slots 2-4, 6, 9-12 call the base's (`Effect::vfuncN`); slots 7/8 stay the base's.
- Data owned: `.rodata` vtable `_vt.11EffectType4`.
- Types: `include/types/effect_type4.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801192F0..func_801193B8` | slots 12, 11, 10, 9, 4, 3, 2, 6 | vtable | matching |  |
| destructor, constructor |  | factory | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._11EffectType4`, `__11EffectType4` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
