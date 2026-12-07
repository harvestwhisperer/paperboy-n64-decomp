# src/seg2/world_object_factory — WorldObjectFactory, the world-object factory

## Summary
- Purpose: `gWorldObjectFactory`, a `GolNameTable` that makes the world objects (`CollisionWorldObject`,
  `PlayerWorldObject`, `BspWorldObject`, `AnimWorldObject`, `StaticWorldObject`) and loads each from its
  description (vfunc6 with its binary flag), and deletes them.
- Data: `gWorldObjectFactory` (`.data`, defined here: `NULL`), the instance; 0x8C zero bytes follow it
  (`pad/seg2_801294E4`: no references, owner unknown).
- Types: `WorldObjectFactory` (`include/types/world_object_factory.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `destroy__18WorldObjectFactoryP11WorldObject` | deletes an object | matching |
| `_._18WorldObjectFactory`, `__18WorldObjectFactory` | destructor, constructor | matching (aliases) |
| `createCollision__18WorldObjectFactoryP10ObjectDescUc`..`createStatic__18WorldObjectFactoryP10ObjectDescUc` | make one kind each | matching |
| `detachDevice__18WorldObjectFactory`, `attachDevice__18WorldObjectFactory` | clear / take device, factory, binary flag | matching |
| `getInstance__18WorldObjectFactory` | the instance | matching |

## Reported to the coordinator
- Renames: `_vt.18WorldObjectFactory -> _vt.18WorldObjectFactory`, `_._18WorldObjectFactory -> _._18WorldObjectFactory`,
  `__18WorldObjectFactory -> __18WorldObjectFactory`. `gWorldObjectFactory`'s owner is probably world_object_factory.
