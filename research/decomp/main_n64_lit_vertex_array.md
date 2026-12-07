# src/main/n64_lit_vertex_array — N64LitVertexArray, vertex array with position, UV and normal (paperboy-n64 `Wallaby`)

## Summary
- Purpose: like `N64ColorVertexArray` (`n64_color_vertex_array`) but the colour bytes hold a normal (s8 ·127, alpha
  0xFF): `vfunc2` parses `x y z u v nx ny nz`; colour accessors do nothing; `unk2 = 2`.
- Data owned: `.rodata` `""`, `vfunc2`'s floats, `_vt.17N64LitVertexArray`, deferred floats (all
  literals; junk after: `pad/main_800038D8`); `.data` `gN64VertexArrayHeapId` (heap id for vertex arrays,
  -1; set by `N64VertexArray::setVertexHeapId__14N64VertexArrayl`, used by every vertex-array TU), defined in C now that
  the TU is complete (junk after: `pad/main_800740B4`).
- Types: `N64LitVertexArray` in `include/types/n64_lit_vertex_array.h` (implicit destructor).
- Versions: identical.
- Emission: as `n64_color_vertex_array` (only `vfunc2` ordinary).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `read__17N64LitVertexArrayP13GolFileParser` | `vfunc2`: parse | matching |
| `setColor__17N64LitVertexArraylPUc` | `vfunc13`: set colour (ignored) | matching |
| `setNormal__17N64LitVertexArraylP5Vec3f` | `vfunc12`: set normal | matching |
| `setTexCoord__17N64LitVertexArraylP5Vec3f` | `vfunc11`: set UV | matching |
| `setPosition__17N64LitVertexArraylP5Vec3f` | `vfunc10`: set position | matching |
| `getColor__17N64LitVertexArraylPUc` | `vfunc9`: get colour (nothing) | matching |
| `getNormal__17N64LitVertexArraylP5Vec3f` | `vfunc8`: get normal | matching |
| `getTexCoord__17N64LitVertexArraylP5Vec3f` | `vfunc7`: get UV | matching |
| `getPosition__17N64LitVertexArraylP5Vec3f` | `vfunc6`: get position | matching |
| `free__17N64LitVertexArray` | `vfunc4`: free | matching |
| `allocate__17N64LitVertexArrayl` | `vfunc3`: allocate | matching |
| `__17N64LitVertexArray` | constructor | matching |
| `_._17N64LitVertexArray` | implicit destructor | matching |
