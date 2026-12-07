# src/seg2/world_object — WorldObject, a world object of track objects

## Summary
- Purpose: the world object most of seg2's objects are: up to two track objects (`objs`, one
  shown: `obj`), the object description and variant it was loaded from. Collision: bounding
  spheres (entity vfunc7), then oriented boxes (`Obb_Make` builds one, `Obb_Intersect`
  tests two: the separating-axis test, depth and normal of the smallest face overlap), then
  for objects with a BBB file one box per skeleton part (`collideParts__11WorldObjectP11WorldObjectPfP5Vec3fG5Vec3fl`).
- Types: `WorldObject`, `OrientedBox` (box) (`include/types/world_object.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `collide__11WorldObjectP11WorldObjectPfP5Vec3fT3l` | vfunc8: collision with another object | matching |
| `collideParts__11WorldObjectP11WorldObjectPfP5Vec3fG5Vec3fl` | vfunc9: per-part boxes | NON_MATCHING tier 3 |
| `Obb_Intersect` | box-box test | NON_MATCHING tier 3 |
| `Obb_Make` | builds a box | matching |
| `collideSphere__11WorldObjectP14GolWorldEntityPfP5Vec3fT3` | vfunc7: bounding-sphere test | matching |
| `setMaterialTable__11WorldObjectPv` | sets every object's material table | matching |
| `showPart__11WorldObjectl` | vfunc11: shows objs[i] in place | matching |
| `draw__11WorldObject`..`load__11WorldObjectP10ObjectDescUcl` | vfunc4, 3, 2, 6 | matching |
| `_._11WorldObject`, `__11WorldObject` | destructor, constructor | matching |
| `isAnimated__11WorldObject` | vfunc10: 0 | matching |

## Reported to the coordinator
- Renames: `_vt.11WorldObject -> _vt.11WorldObject`, `_._11WorldObject -> _._11WorldObject`,
  `__11WorldObject -> __11WorldObject`.
