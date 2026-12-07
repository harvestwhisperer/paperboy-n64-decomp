# src/seg2/src/seg2/static_world_object — StaticWorldObject, drawn as a model entity

## Summary
- Purpose: an `WorldObject` (world_object) of one track object, loaded with resource mask
  9 (0xF without flag 0x4000). Made by the factory `WorldObjectFactory` (world_object_factory).
- Data owned: `.rodata` the vtable `_vt.17StaticWorldObject` (compiled).
- Types: `StaticWorldObject` (`include/types/static_world_object.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `draw__17StaticWorldObject` | vfunc4: `GolRenderDevice::vfunc35(obj->entity)` | matching |
| `update__17StaticWorldObjectl` | vfunc3: 0 | matching |
| `release__17StaticWorldObject` | vfunc2: unloads the track object | matching |
| `load__17StaticWorldObjectP10ObjectDescUcl` | vfunc6: loads it | matching |
| `_._17StaticWorldObject`, `__17StaticWorldObject` | destructor, constructor | matching |

## Reported to the coordinator
- Renames: `_vt.17StaticWorldObject -> _vt.17StaticWorldObject`, `_._17StaticWorldObject -> _._17StaticWorldObject`, `__17StaticWorldObject -> __17StaticWorldObject`.
