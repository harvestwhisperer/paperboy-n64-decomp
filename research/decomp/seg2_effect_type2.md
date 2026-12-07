# src/seg2/effect_type2 — EffectType2, the effect of Master.EDB type 0x20000

## Summary
- Purpose: an effect that adds nothing: slots 2-4, 6, 9-12 call the base's (`Effect::vfuncN`); slots 7/8 stay the base's.
- Data owned: `.rodata` vtable `_vt.11EffectType2`.
- Types: `include/types/effect_type2.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011AE60..func_8011AF28` | slots 12, 11, 10, 9, 4, 3, 2, 6 | vtable | matching |  |
| destructor, constructor |  | factory | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._11EffectType2`, `__11EffectType2` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
