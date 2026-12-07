# src/main/math — matrix, quaternion and vector math

## Summary
- Purpose: free `extern "C"` math helpers: 4x4/4x3/3x3 matrix products, matrix <-> quaternion,
  quaternion slerp/nlerp, axis-angle rotations and matrices, reflections, a point-in-triangle
  test, a "move toward" step, `atanf` from a series, 2D/3D normalisation.
- Strings: none. `.rodata`: the float literals (`D_80000CF0`…`D_80000D9C`, all `literal` but
  `atanf`'s ten, which stay labels while it is asm).
- Data owned: `.data` `gCosTable` (an unreferenced 1024-step cosine table, moved here from
  `name_utils`'s piece) and `gAcosTable` (acos over [-1, 1] in 1024 steps, indexed
  `(int)((d + 1) * 511.5) & 0x3FF`; also read by `gol_render_device`). Both still asm (`.data` stays asm
  while `atanf`/`tri_contains_point` are drafts).
- Types: none new (`Vec3f`, `include/types/vector.h`).
- Versions: identical.
- Source: paperboy-n64 `src/E2C0.cpp` for 20 functions; the other 7 written here.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `mat4_mul` | 4x4 product | matching | |
| `mat4_mul_affine` | 4x4 affine product (rows 0-2 3x3, row 3 translation) | matching | |
| `mat43_mul` | the same on 4x3 matrices | matching | |
| `mat3_mul` | 3x3 product | matching | |
| `mat3_to_quat` | rotation matrix to quaternion | matching | |
| `mat4_to_quat` | the same from a 4x4 | matching | |
| `quat_slerp` | quaternion slerp (acos table; blends with the unflipped `b`: bug) | matching | |
| `vec3_rotate_axis_angle` | rotates a vector about an axis (builds the 3x3, `v * m`) | matching (new) | |
| `tri_contains_point` | point in triangle, projected on the plane dropping the normal's largest axis | NON_MATCHING tier 2 | |
| `vec3_move_toward` | moves `pos` toward `target` by `speed * dt`; returns 1 when within `sqrt(nearSq)` or past it | matching (new) | |
| `mat3_mul_transpose` | 3x3 product on flat arrays (`a * b^T`) | matching | |
| `vec4_reflect` | reflects v about n, negates w | matching | |
| `vec3_reflect` | reflects v about n | matching | |
| `vec4_reflect_swapyz`/`vec3_reflect_swapyz` | the same with y/z of n swapped | matching | |
| `vec3_reflect_plane` | reflects a point in a plane | matching | |
| `vec3_mul_mat3` | `v * m` (Vec3f by value) | matching | |
| `atanf` | atan from its series / pi/2 - atan(1/x) | NON_MATCHING tier 2 | |
| `quat_nlerp` | normalised-free lerp, sign-corrected | matching | |
| `quat_to_mat4` | quaternion to 4x4 | matching | |
| `quat_to_mat3` | quaternion to 3x3 | matching | |
| `quat_to_axis_angle` | quaternion to axis and angle | matching | |
| `quat_from_axis_angle` | axis and angle to quaternion | matching | |
| `mat4_from_axis_angle` | axis and angle to 4x4 (rotation part, zero translation) | matching (new) | |
| `mat43_from_axis_angle` | the same to 4x3 | matching (new) | |
| `vec3_normalize` | normalises (zero stays zero) | matching | |
| `vec2_normalize` | the 2D version | matching (new) | |

## Open questions
- `vec3_move_toward` inlines `vec3_normalize` and two small vector helpers (written as `static
  inline` copies before it); `vec3_rotate_axis_angle` keeps the input vector as a stack struct. The
  originals were probably a vector class with inline operators.
- `atanf`: the two branches use separate copies of 1.0, 1/3 and 0.2, so the |x| >= 1 part is an
  inlined helper (written so here; literals and blocks match, one register move differs).

## Reported to the coordinator
- Names: paperboy-n64's are nicknames (`mat4_mul_affine`, `quat_slerp`, ...); the existing
  `tentative` rows keep theirs. Behaviour is clear for all of them; renames are the
  coordinator's call (proposals: `quat_slerp quat_slerp`, `quat_to_mat4 quat_to_mat4`,
  `quat_from_axis_angle quat_from_axis_angle`, `quat_to_axis_angle quat_to_axis_angle`, `mat4_to_quat
  mat4_to_quat`, `vec3_rotate_axis_angle vec3_rotate_axis_angle`, `vec3_move_toward vec3_move_toward`,
  `mat4_from_axis_angle mat4_from_axis_angle`, `mat43_from_axis_angle mat4x3_from_axis_angle`, all `tentative`
  like the existing ones).
- `include/types/vector.h` declares four of these functions; their prototypes belong in
  `src/main/math.h` (all 27 are there now).
