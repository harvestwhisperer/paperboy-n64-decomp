# src/main/n64_color_normal_vertex_array — N64ColorNormalVertexArray, vertex array with a float normal array (paperboy-n64 `Currawong`)

## Summary
- Purpose: subclass of `N64ColorVertexArray` (`n64_color_vertex_array`) that adds a `Vec3f` array at 0x18 for
  normals: `vfunc2` parses `x y z u v nx ny nz` (colour white), `vfunc5` drops the normals,
  `vfunc8`/`vfunc12` get/set them; `unk2` is 3 with normals, 1 without.
- Data owned: `.rodata` `vfunc2`'s floats, `""`, `_vt.25N64ColorNormalVertexArray` (literals; all functions
  are ordinary definitions).
- Types: `N64ColorNormalVertexArray` in `include/types/n64_color_normal_vertex_array.h` (implicit destructor).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `read__25N64ColorNormalVertexArrayP13GolFileParser` | `vfunc2`: parse | matching |
| `freeNormals__25N64ColorNormalVertexArray` | `vfunc5`: free the normals | matching |
| `setNormal__25N64ColorNormalVertexArraylP5Vec3f` | `vfunc12`: set normal | matching |
| `getNormal__25N64ColorNormalVertexArraylP5Vec3f` | `vfunc8`: get normal | matching |
| `free__25N64ColorNormalVertexArray` | `vfunc4`: free | matching |
| `allocate__25N64ColorNormalVertexArrayl` | `vfunc3`: allocate (clears only the first word of each array) | matching |
| `__25N64ColorNormalVertexArray` | constructor | matching |
| `_._25N64ColorNormalVertexArray` | implicit destructor | matching |

## Open questions
- `vfunc3` clears 4 bytes of each new array, not the whole array: a bug or deliberate (also in
  paperboy-n64).
