# src/seg2/effect_resource_list — EffectResourceList, a list of named resource slots

## Summary
- Purpose: entries {effect, handle, name[8]}; the first `active` are in use, ordered by their
  effects' `priority`. `claimSlot__18EffectResourceListP6EffectUl` hands slot i to an effect (stopping the previous holder
  through the master) and sorts it in; `claimByName__18EffectResourceListPCcP6Effect` does so by name, `claimAny__18EffectResourceListP6Effect` with
  the last free slot or slot 0; `addNamed__18EffectResourceListPCcP12Unk_800CAA20`/`add__18EffectResourceListP12Unk_800CAA20` add a handle (name or "").
- Data owned: the literal "" (`D_800BC9E0`, compiled; `RODATA_JUNK` and a pad after it).
- Versions: identical code (the junk after "" differs).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `claimSlot__18EffectResourceListP6EffectUl` | assign a slot |  | matching |  |
| `removeHandle__18EffectResourceListP12Unk_800CAA20` | remove a handle, release it |  | matching |  |
| `claimByName__18EffectResourceListPCcP6Effect`, `claimAny__18EffectResourceListP6Effect` | take by name / any | model_effect, particle_effect, trail_effect | matching |  |
| `canClaim__18EffectResourceListSc`, `addNamed__18EffectResourceListPCcP12Unk_800CAA20`, `add__18EffectResourceListP12Unk_800CAA20` | has room for a priority; add | effect_database | matching |  |
| `update__18EffectResourceListPv`, `clear__18EffectResourceList`, `setKind__18EffectResourceListl` | empty; clear; set kind | effect_resources | matching |  |
| `_._18EffectResourceList` | destructor | effect_resources | matching | `_._18EffectResourceList` |
| `__18EffectResourceList` | constructor | effect_resources | matching | `__18EffectResourceList` |

## Structure
Built `-O3`, the whole TU matches: constructor first in the source, `claimSlot` last.
