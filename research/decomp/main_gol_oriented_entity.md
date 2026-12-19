# src/main/gol_oriented_entity — GolOrientedEntity

## Summary
- Purpose: `GolOrientedEntity` (Lego Racers name, tentative; paperboy-n64
  `src/gol_oriented_entity.cpp`), a `GolWorldEntity` with a 3×3 rotation (0x34) and a
  translation (0x58): builds the rotation from a direction and an up vector (three axis
  conventions), local↔world point and vector transforms, matrix/quaternion get/set, copies
  from another oriented entity.
- Data owned: `.rodata` `_vt.17GolOrientedEntity`, then four literals (`-1.0f`, `1.0f`,
  `-1.0f`, `-1.0f`; scope `literal`); no junk.
- Types: `GolOrientedEntity` in `include/types/gol_oriented_entity.h`. Its in-class bodies
  (paperboy-n64) are now labelled declarations plus `inline` definitions after the class
  (asm labels keep the atlas names; same deferred order).
- Calls the math helpers in `math` (`src/main/math.h`): `vec3_normalize` (normalize),
  `mat3_mul` (3×3 product), `mat3_to_quat`/`quat_to_mat3` (matrix↔quaternion).
- Emission: `-O3`. The three `setOrientation*` use the vector helpers (dot, scale, sub, cross), which keeps them in place.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `setOrientation__17GolOrientedEntityP5Vec3fT1` | `vfunc16`: rotation from direction and up (rows: fwd, up×…, side) | vtable | matching | |
| `setOrientationYUp__17GolOrientedEntityP5Vec3fT1`, `setOrientationFixedUp__17GolOrientedEntityP5Vec3fT1` | the same with other axis orders | | matching | |
| `worldToLocal__17GolOrientedEntityP5Vec3fT1` | `vfunc13`: world point → local | vtable | matching | |
| `toLocalMatrix__17GolOrientedEntityP5Mat3fPA3_f` | `Rᵀ·M·R` into `out` | | matching | |
| `mirrorY__17GolOrientedEntity` | mirrors the orientation and translation in y | | matching | |
| `getScaledMatrix__17GolOrientedEntityP5Mat4ff` | scaled rotation into a 4×4 | | matching | |
| `setHalfExtent__17GolOrientedEntityf`, `setPos__17GolOrientedEntityP5Vec3f` | set radius / set `pos` with the x bounds | | matching | |
| `setPosition__17GolOrientedEntityP5Vec3f`, `getPosition__17GolOrientedEntityP5Vec3f` | `vfunc3`/`vfunc2`: set/get translation | vtable | matching | |
| `localToWorld__17GolOrientedEntityP5Vec3fT1`…`localToWorldDir__17GolOrientedEntityP5Vec3fT1` | `vfunc12`/`vfunc15`/`vfunc14`: local→world point, world→local and local→world vectors | vtable | matching | |
| `setRotation__17GolOrientedEntityP5Mat3f`, `getRotation__17GolOrientedEntityP5Mat3f` | `vfunc19`/`vfunc18`: set/get rotation | vtable | matching | |
| `getMatrix4__17GolOrientedEntityP5Mat4f` | rotation into a 4×4 | | matching | |
| `resetTransform__17GolOrientedEntity` | resets velocity, rotation, translation | constructor | matching | |
| `__17GolOrientedEntity` | constructor | subclasses | matching | |
| `getRotationRows__17GolOrientedEntityP5Vec3fN21`…`copyTranslation__17GolOrientedEntityP17GolOrientedEntity` | accessors and copies (rows, quaternion, 3×4, copy rotation/translation) | | matching | |

## Reported to the coordinator
- `include/types/vector.h` declares paperboy-n64 names that are not atlas names
  (`vec3_normalize` = `vec3_normalize`, `mat3_mul` = `mat3_mul`, `mat3_to_quat` =
  `mat3_to_quat`, `quat_to_mat3` = `quat_to_mat3`): calls through them do not link.
