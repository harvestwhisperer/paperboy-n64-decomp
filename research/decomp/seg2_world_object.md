# src/seg2/world_object — WorldObject, a world object of track objects

## Summary
- Purpose: the world object most of seg2's objects are: up to two track objects (`objs`, one
  shown: `obj`), the object description and variant it was loaded from. Collision: bounding
  spheres (entity vfunc7), then oriented boxes (`Obb_Make` builds one, `Obb_Intersect`
  tests two: the separating-axis test, depth and normal of the smallest face overlap), then
  for objects with a BBB file one box per skeleton part (`collideParts__11WorldObjectP11WorldObjectPfP5Vec3fG5Vec3fl`).
- Types: `WorldObject`, `OrientedBox` (box) (`include/types/world_object.h`).

## Functions (ROM order)
Built `-O3`, whole: `collide`, `collideParts`, `Obb_Intersect` in place, the rest the tail in reverse source order
(`isAnimated` and the constructor first in the source, `Obb_Make` last, behind its callers).
| Function | What | Status |
|---|---|---|
| `collide__11WorldObjectP11WorldObjectPfP5Vec3fT3l` | vfunc8: collision with another object | matching |
| `collideParts__11WorldObjectP11WorldObjectPfP5Vec3fG5Vec3fl` | vfunc9: per-part boxes | matching |
| `Obb_Intersect` | box-box test | matching |
| `Obb_Make` | builds a box | matching |
| `collideSphere__11WorldObjectP14GolWorldEntityPfP5Vec3fT3` | vfunc7: bounding-sphere test | matching |
| `setMaterialTable__11WorldObjectPv` | sets every object's material table | matching |
| `showPart__11WorldObjectl` | vfunc11: shows objs[i] in place | matching |
| `draw__11WorldObject`..`load__11WorldObjectP10ObjectDescUcl` | vfunc4, 3, 2, 6 | matching |
| `_._11WorldObject`, `__11WorldObject` | destructor, constructor | matching |
| `isAnimated__11WorldObject` | vfunc10: 0 | matching |

## Notes
- `Obb_Intersect` has a slip of the original: along `a`'s third axis the reach of `b` is summed from `abs_r[6], [7], [8]` (`b`'s
  third axis) where the other two axes take the columns `[0], [3], [6]` and `[1], [4], [7]`; the draft had `[2], [5], [8]`.
- `collideParts` poses and moves its boxes like `GameObject::showDebugBoxes` (the same inlined helpers).
- `Obb_Intersect`'s face tests: the distance goes through a local of its own block into `overlap`, which then takes `reach -
  overlap`; the edge tests share one `dist`.

## Reported to the coordinator
- Renames: `_vt.11WorldObject -> _vt.11WorldObject`, `_._11WorldObject -> _._11WorldObject`,
  `__11WorldObject -> __11WorldObject`.
