# src/seg2/gol_bsp_model_entity — GolBspModelEntity (vtable _vt.17GolBspModelEntity), a model entity with a node per model slot

## Summary
- Purpose: a `GolModelEntity` with `unk84[N_ANIM_SLOTS]` (nodes released through bsp_tree's
  `mirrorY__7BspTree`); drawn by `GolRenderDevice::vfunc36`; slot 25 (new) sets model, node, radius.
  The class was named in main from that use; its vtable and constructor are here, so its
  placeholder name would be `Unk_800BCB00`.
- Data owned: the vtable `_vt.17GolBspModelEntity` (25 slots).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `mirrorWithTrees__17GolBspModelEntity` | release the nodes, then `mirrorY__17GolOrientedEntity` | seg3 world | matching |  |
| `draw__17GolBspModelEntityP15GolRenderDevice`, `reset__17GolBspModelEntity`, `setModelTree__17GolBspModelEntityP12GolModelBasePvf` | slots 8, 22, 25 | vtable | matching |  |
| `setFirstSlot__17GolBspModelEntityP12GolModelBasePvf` | set slot 0 |  | NON_MATCHING tier 2: index computed at run time |  |
| `__17GolBspModelEntity` | constructor | track_obj_manager, seg3 | NON_MATCHING tier 1: rename pending (vtable) | `__12Unk_800BCB00` |
| `getTree__17GolBspModelEntityl` | node of a slot |  | matching |  |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
