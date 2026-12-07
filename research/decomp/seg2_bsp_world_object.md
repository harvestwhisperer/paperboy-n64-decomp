# src/seg2/src/seg2/bsp_world_object — BspWorldObject, drawn as the track object's `GolBspModelEntity`

## Summary
- Purpose: an `WorldObject` (world_object) of one track object, loaded with resource mask
  0x4F. Made by the factory `WorldObjectFactory` (world_object_factory).
- Data owned: `.rodata` the vtable `_vt.14BspWorldObject` (compiled).
- Types: `BspWorldObject` (`include/types/bsp_world_object.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `draw__14BspWorldObject` | vfunc4: `GolRenderDevice::vfunc36(obj->unk24)` | matching |
| `update__14BspWorldObjectl` | vfunc3: 0 | matching |
| `release__14BspWorldObject` | vfunc2: unloads the track object | matching |
| `load__14BspWorldObjectP10ObjectDescUcl` | vfunc6: loads it | matching |
| `_._14BspWorldObject`, `__14BspWorldObject` | destructor, constructor | matching |

## Reported to the coordinator
- Renames: `_vt.14BspWorldObject -> _vt.14BspWorldObject`, `_._14BspWorldObject -> _._14BspWorldObject`, `__14BspWorldObject -> __14BspWorldObject`.
