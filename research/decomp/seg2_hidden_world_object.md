# src/seg2/src/seg2/hidden_world_object — HiddenWorldObject, not drawn

## Summary
- Purpose: an `WorldObject` (world_object) of one track object, loaded with resource mask
  0x4F. Made by the factory `WorldObjectFactory` (world_object_factory).
- Data owned: `.rodata` the vtable `_vt.17HiddenWorldObject` (compiled).
- Types: `HiddenWorldObject` (`include/types/hidden_world_object.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `draw__17HiddenWorldObject` | vfunc4: 0 | matching |
| `update__17HiddenWorldObjectl` | vfunc3: 0 | matching |
| `release__17HiddenWorldObject` | vfunc2: unloads the track object | matching |
| `load__17HiddenWorldObjectP10ObjectDescUcl` | vfunc6: loads it | matching |
| `_._17HiddenWorldObject`, `__17HiddenWorldObject` | destructor, constructor | matching |

## Reported to the coordinator
- Renames: `_vt.17HiddenWorldObject -> _vt.17HiddenWorldObject`, `_._17HiddenWorldObject -> _._17HiddenWorldObject`, `__17HiddenWorldObject -> __17HiddenWorldObject`.
