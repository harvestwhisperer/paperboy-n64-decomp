# src/main/n64_color_vertex_array — N64ColorVertexArray, vertex array with position, UV and colour (paperboy-n64 `Bettong`)

## Summary
- Purpose: a `GdbVertexArray` subclass through `N64VertexArray` (`n64_vertex_array`) whose 16-byte
  vertices (`N64VertexArray_Vertex`) hold an s16 position, s16 UVs scaled by 127·32 and an RGBA
  colour; `vfunc2` parses `[count] { x y z u v r g b a ... }` with `GolFileParser`; the other
  virtuals get/set positions, UVs and colours; normals are not stored (`vfunc8` returns zero,
  `vfunc12` ignores them). `unk2 = 1` marks the format.
- Data owned: `.rodata` `""` and `vfunc2`'s floats, `_vt.19N64ColorVertexArray`, then the deferred
  functions' floats (all literals). No `.data`.
- Types: `N64ColorVertexArray` in `include/types/n64_color_vertex_array.h` (the destructor is implicit: its
  declaration was dropped from the header).
- Versions: identical.
- Emission: `vfunc2` is the only ordinary definition; the rest are `inline` in the .cpp, in
  reverse ROM order, so the compiler defers them after the vtable (their float literals follow
  the vtable in the ROM), and the implicit destructor comes last.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `read__19N64ColorVertexArrayP13GolFileParser` | `vfunc2`: parse | matching |
| `setColor__19N64ColorVertexArraylPUc` | `vfunc13`: set colour | matching |
| `setNormal__19N64ColorVertexArraylP5Vec3f` | `vfunc12`: set normal (ignored) | matching |
| `setTexCoord__19N64ColorVertexArraylP5Vec3f` | `vfunc11`: set UV | matching |
| `setPosition__19N64ColorVertexArraylP5Vec3f` | `vfunc10`: set position | matching |
| `getColor__19N64ColorVertexArraylPUc` | `vfunc9`: get colour | matching |
| `getNormal__19N64ColorVertexArraylP5Vec3f` | `vfunc8`: get normal (zero) | matching |
| `getTexCoord__19N64ColorVertexArraylP5Vec3f` | `vfunc7`: get UV | matching |
| `getPosition__19N64ColorVertexArraylP5Vec3f` | `vfunc6`: get position | matching |
| `free__19N64ColorVertexArray` | `vfunc4`: free | matching |
| `allocate__19N64ColorVertexArrayl` | `vfunc3`: allocate N vertices | matching |
| `__19N64ColorVertexArray` | constructor | matching |
| `_._19N64ColorVertexArray` | implicit destructor | matching |
