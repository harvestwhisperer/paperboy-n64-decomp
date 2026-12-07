# src/seg2/effect_resources — EffectResources, the effects' six resource lists

## Summary
- Purpose: `EffectResourceList lists[6]`, the one instance `gEffectResources` (its `.data`, defined here;
  `pad/seg2_80129594` after it). List i's kind is i (`initKinds__15EffectResources`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__15EffectResourcesPv`, `beginLoad__15EffectResources`, `clear__15EffectResources`, `initKinds__15EffectResources` | per-list calls | effect_master | matching |  |
| `_._15EffectResources` | destructor | effect_master | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._15EffectResources` |
| `__15EffectResources` | constructor | effect_master | matching | `__15EffectResources` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
