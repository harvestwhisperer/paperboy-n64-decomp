# src/seg2/tu_E4DB0 — EffectResources, the effects' six resource lists

## Summary
- Purpose: `EffectResourceList lists[6]`, the one instance `gEffectResources` (its `.data`, defined here;
  `pad/seg2_80129594` after it). List i's kind is i (`initKinds__15EffectResources`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__15EffectResourcesPv`, `beginLoad__15EffectResources`, `clear__15EffectResources`, `initKinds__15EffectResources` | per-list calls | tu_E1810 | matching |  |
| `_._15EffectResources` | destructor | tu_E1810 | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._15EffectResources` |
| `__15EffectResources` | constructor | tu_E1810 | matching | `__15EffectResources` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
