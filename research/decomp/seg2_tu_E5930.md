# src/seg2/tu_E5930 — Unk_800316E4 (vtable _vt.12Unk_800316E4), a model entity with a node per model slot

## Summary
- Purpose: a `GolModelEntity` with `unk84[N_ANIM_SLOTS]` (nodes released through tu_E5AB0's
  `func_8011EC74`); drawn by `GolRenderDevice::vfunc36`; slot 25 (new) sets model, node, radius.
  The class was named in main from that use; its vtable and constructor are here, so its
  placeholder name would be `Unk_800BCB00`.
- Data owned: the vtable `_vt.12Unk_800316E4` (25 slots).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011D550` | release the nodes, then `func_8002205C` | seg3 tu_10B520 | matching |  |
| `func_8011D5AC`, `func_8011D5FC`, `func_8011D630` | slots 8, 22, 25 | vtable | matching |  |
| `func_8011D5DC` | set slot 0 |  | NON_MATCHING tier 2: index computed at run time |  |
| `func_8011D668` | constructor | tu_90C10, seg3 | NON_MATCHING tier 1: rename pending (vtable) | `__12Unk_800BCB00` |
| `func_8011D6B4` | node of a slot |  | matching |  |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
