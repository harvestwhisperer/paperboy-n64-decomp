# src/main/tu_E2C0 — matrix, quaternion and vector math

## Summary
- Purpose: free `extern "C"` math helpers: 4x4/4x3/3x3 matrix products, matrix <-> quaternion,
  quaternion slerp/nlerp, axis-angle rotations and matrices, reflections, a point-in-triangle
  test, a "move toward" step, `atanf` from a series, 2D/3D normalisation.
- Strings: none. `.rodata`: the float literals (`D_80000CF0`…`D_80000D9C`, all `literal` but
  `atanf`'s ten, which stay labels while it is asm).
- Data owned: `.data` `D_8006B5F0` (an unreferenced 1024-step cosine table, moved here from
  `tu_DD50`'s piece) and `D_8006C5F0` (acos over [-1, 1] in 1024 steps, indexed
  `(int)((d + 1) * 511.5) & 0x3FF`; also read by `tu_25B30`). Both still asm (`.data` stays asm
  while `atanf`/`tri_contains_point` are drafts).
- Types: none new (`Vec3f`, `include/types/vector.h`).
- Versions: identical.
- Source: paperboy-n64 `src/E2C0.cpp` for 20 functions; the other 7 written here.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `mat4_mul` | 4x4 product | matching | |
| `func_8000DAC4` | 4x4 affine product (rows 0-2 3x3, row 3 translation) | matching | |
| `func_8000DD20` | the same on 4x3 matrices | matching | |
| `mat3_mul` | 3x3 product | matching | |
| `mat3_to_quat` | rotation matrix to quaternion | matching | |
| `func_8000E3E4` | the same from a 4x4 | matching | |
| `func_8000E6A0` | quaternion slerp (acos table; blends with the unflipped `b`: bug) | matching | |
| `func_8000E884` | rotates a vector about an axis (builds the 3x3, `v * m`) | matching (new) | |
| `tri_contains_point` | point in triangle, projected on the plane dropping the normal's largest axis | NON_MATCHING tier 2 | |
| `func_8000ED38` | moves `pos` toward `target` by `speed * dt`; returns 1 when within `sqrt(nearSq)` or past it | matching (new) | |
| `func_8000EF44` | 3x3 product on flat arrays (`a * b^T`) | matching | |
| `func_8000F0F8` | reflects v about n, negates w | matching | |
| `func_8000F18C` | reflects v about n | matching | |
| `func_8000F214`/`func_8000F288` | the same with y/z of n swapped | matching | |
| `func_8000F2F0` | reflects a point in a plane | matching | |
| `func_8000F380` | `v * m` (Vec3f by value) | matching | |
| `atanf` | atan from its series / pi/2 - atan(1/x) | NON_MATCHING tier 2 | |
| `quat_nlerp` | normalised-free lerp, sign-corrected | matching | |
| `func_8000F620` | quaternion to 4x4 | matching | |
| `quat_to_mat3` | quaternion to 3x3 | matching | |
| `func_8000F858` | quaternion to axis and angle | matching | |
| `func_8000F95C` | axis and angle to quaternion | matching | |
| `func_8000F9D8` | axis and angle to 4x4 (rotation part, zero translation) | matching (new) | |
| `func_8000FB10` | the same to 4x3 | matching (new) | |
| `vec3_normalize` | normalises (zero stays zero) | matching | |
| `vec2_normalize` | the 2D version | matching (new) | |

## Open questions
- `func_8000ED38` inlines `vec3_normalize` and two small vector helpers (written as `static
  inline` copies before it); `func_8000E884` keeps the input vector as a stack struct. The
  originals were probably a vector class with inline operators.
- `atanf`: the two branches use separate copies of 1.0, 1/3 and 0.2, so the |x| >= 1 part is an
  inlined helper (written so here; literals and blocks match, one register move differs).

## Reported to the coordinator
- Names: paperboy-n64's are nicknames (`mat4_mul_affine`, `quat_slerp`, ...); the existing
  `tentative` rows keep theirs. Behaviour is clear for all of them; renames are the
  coordinator's call (proposals: `func_8000E6A0 quat_slerp`, `func_8000F620 quat_to_mat4`,
  `func_8000F95C quat_from_axis_angle`, `func_8000F858 quat_to_axis_angle`, `func_8000E3E4
  mat4_to_quat`, `func_8000E884 vec3_rotate_axis_angle`, `func_8000ED38 vec3_move_toward`,
  `func_8000F9D8 mat4_from_axis_angle`, `func_8000FB10 mat4x3_from_axis_angle`, all `tentative`
  like the existing ones).
- `include/types/vector.h` declares four of these functions; their prototypes belong in
  `src/main/tu_E2C0.h` (all 27 are there now).
