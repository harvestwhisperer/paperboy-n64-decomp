# src/seg2/gol_bsp_model_entity — GolBspModelEntity (vtable _vt.17GolBspModelEntity), a model entity with a node per model slot

## Summary
- Purpose: a `GolModelEntity` with `unk84[N_ANIM_SLOTS]` (nodes released through bsp_tree's
  `mirrorY__7BspTree`); drawn by `GolRenderDevice::vfunc36`; slot 25 (new) sets model, node, radius.
- Built `-O3`: the whole TU is the tail in reverse source order. Whole.
- Data owned: the vtable `_vt.17GolBspModelEntity` (25 slots).
- Types: `include/types/gol_bsp_model_entity.h` (apart from `gol_model_entity.h`, whose `#pragma interface` would keep the
  vtable from being emitted).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `mirrorWithTrees__17GolBspModelEntity` | release the nodes, then `mirrorY__17GolOrientedEntity` | seg3 world | matching |  |
| `draw__17GolBspModelEntityP15GolRenderDevice`, `reset__17GolBspModelEntity`, `setModelTree__17GolBspModelEntityP12GolModelBaseP7BspTreef` | slots 8, 22, 25 | vtable | matching |  |
| `setFirstSlot__17GolBspModelEntityP12GolModelBaseP7BspTreef` | set slot 0 |  | matching (a search loop over `N_ANIM_SLOTS - 1` slots, as `attachSkeleton`) |  |
| `__17GolBspModelEntity` | constructor | track_obj_manager, seg3 | matching | `__12Unk_800BCB00` |
| `getTree__17GolBspModelEntityl` | node of a slot |  | matching |  |
