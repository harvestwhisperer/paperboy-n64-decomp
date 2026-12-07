# src/main/n64_tex_vertex_array — N64TexVertexArray, vertex array with position and UV (paperboy-n64 `Wombat`)

## Summary
- Purpose: like `N64ColorVertexArray` (`n64_color_vertex_array`) but the file holds no colours: `vfunc2` parses
  `x y z u v` and sets the colour to white; `unk2 = 1`.
- Data owned: `.rodata` `""`, `vfunc2`'s floats, `_vt.17N64TexVertexArray`, the deferred functions'
  floats (all literals).
- Types: `N64TexVertexArray` in `include/types/n64_tex_vertex_array.h` (implicit destructor).
- Versions: identical.
- Emission: as `n64_color_vertex_array` (only `vfunc2` ordinary).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `read__17N64TexVertexArrayP13GolFileParser` | `vfunc2`: parse | matching |
| `setColor__17N64TexVertexArraylPUc` | `vfunc13`: set colour | matching |
| `setNormal__17N64TexVertexArraylP5Vec3f` | `vfunc12`: set normal (ignored) | matching |
| `setTexCoord__17N64TexVertexArraylP5Vec3f` | `vfunc11`: set UV | matching |
| `setPosition__17N64TexVertexArraylP5Vec3f` | `vfunc10`: set position | matching |
| `getColor__17N64TexVertexArraylPUc` | `vfunc9`: get colour | matching |
| `getNormal__17N64TexVertexArraylP5Vec3f` | `vfunc8`: get normal (zero) | matching |
| `getTexCoord__17N64TexVertexArraylP5Vec3f` | `vfunc7`: get UV | matching |
| `getPosition__17N64TexVertexArraylP5Vec3f` | `vfunc6`: get position | matching |
| `allocate__17N64TexVertexArrayl` | `vfunc3`: allocate | matching |
| `free__17N64TexVertexArray` | `vfunc4`: free | matching |
| `__17N64TexVertexArray` | constructor | matching |
| `_._17N64TexVertexArray` | implicit destructor | matching |
