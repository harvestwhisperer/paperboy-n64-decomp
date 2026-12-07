# src/main/n64_vertex_array — N64VertexArray, the 16-byte-vertex array base (paperboy-n64 `Marsupial`)

## Summary
- Purpose: `GdbVertexArray` subclass with an array of `N64VertexArray_Vertex` (0x0C) and a saved
  copy of the colours (0x14, flag 0x10): `vfunc14` saves the colours once and writes them back
  shifted and offset per channel (a `VertexColorAdjust` adjustment, clamped at 255); `vfunc15`
  restores them. `setVertexHeapId__14N64VertexArrayl` sets the vertex arrays' heap id `gN64VertexArrayHeapId` (`n64_lit_vertex_array`).
- Data owned: `.rodata` `""` (literal), `_vt.14N64VertexArray`, junk after (`pad/main_800039F8`).
- Types: `N64VertexArray`, `N64VertexArray_Vertex` in `include/types/n64_vertex_array.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `adjustColors__14N64VertexArrayP17VertexColorAdjust` | `vfunc14`: apply a colour adjustment | matching |
| `restoreColors__14N64VertexArray` | `vfunc15`: restore the colours | matching |
| `setVertexHeapId__14N64VertexArrayl` | static: set the heap id | matching |
| `free__14N64VertexArray` | `vfunc4`: free the colour copy | matching |
| `_._14N64VertexArray` | destructor | matching |
| `__14N64VertexArray` | constructor | matching |
| `getVertex__14N64VertexArrayl` | vertex i | matching |
| `getNumVertices__14N64VertexArray` | count | matching |
| `isAllocated__14N64VertexArray` | count != 0 | matching |
