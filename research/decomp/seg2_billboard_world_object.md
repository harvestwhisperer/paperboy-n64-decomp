# src/seg2/src/seg2/billboard_world_object — BillboardWorldObject, drawn as a billboard

## Summary
- Purpose: an `WorldObject` (world_object) of one track object, loaded with resource mask
  0x106. Made by the factory `WorldObjectFactory` (world_object_factory).
- Data owned: `.rodata` the vtable `_vt.20BillboardWorldObject` (compiled).
- Types: `BillboardWorldObject` (`include/types/billboard_world_object.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `draw__20BillboardWorldObject` | vfunc4: `GolRenderDevice::vfunc45(obj->billboard)` | matching |
| `update__20BillboardWorldObjectl` | vfunc3: 0 | matching |
| `release__20BillboardWorldObject` | vfunc2: unloads the track object | matching |
| `load__20BillboardWorldObjectP10ObjectDescUcl` | vfunc6: loads it | matching |
| `_._20BillboardWorldObject`, `__20BillboardWorldObject` | destructor, constructor | matching |

## Reported to the coordinator
- Renames: `_vt.20BillboardWorldObject -> _vt.20BillboardWorldObject`, `_._20BillboardWorldObject -> _._20BillboardWorldObject`, `__20BillboardWorldObject -> __20BillboardWorldObject`.
