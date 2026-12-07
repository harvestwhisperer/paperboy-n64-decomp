# src/seg2/src/seg2/collision_world_object — CollisionWorldObject, not drawn

## Summary
- Purpose: an `WorldObject` (world_object) of one track object, loaded with resource mask
  0x606; links each material to its `gGroundTable` entry by name. Made by the factory `WorldObjectFactory` (world_object_factory).
- Data owned: `.rodata` the vtable `_vt.20CollisionWorldObject` (compiled).
- Types: `CollisionWorldObject` (`include/types/collision_world_object.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `draw__20CollisionWorldObject` | vfunc4: 0 | matching |
| `update__20CollisionWorldObjectl` | vfunc3: 0 | matching |
| `release__20CollisionWorldObject` | vfunc2: unloads the track object | matching |
| `load__20CollisionWorldObjectP10ObjectDescUcl` | vfunc6: loads it | matching |
| `_._20CollisionWorldObject`, `__20CollisionWorldObject` | destructor, constructor | matching |

## Reported to the coordinator
- Renames: `_vt.20CollisionWorldObject -> _vt.20CollisionWorldObject`, `_._20CollisionWorldObject -> _._20CollisionWorldObject`, `__20CollisionWorldObject -> __20CollisionWorldObject`.
