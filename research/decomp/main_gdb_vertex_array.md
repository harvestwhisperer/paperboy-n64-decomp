# src/main/gdb_vertex_array — frustum tests and GdbVertexArray, a model's vertex positions

## Summary
- Purpose: two free frustum tests (box and sphere against the six planes of a camera's
  `FrustumData`, returning 0 outside / 1 crossing / 2 inside) and `GdbVertexArray` (Lego Racers
  name, tentative): a count (u16 0x00), a vertex format/stride hint (u16 0x02, 5) and a heap
  array of `Vec3f` (0x04), parsed from a `GolFileParser` array of float triples. Most virtuals
  are empty or return zeros here; subclasses (`n64_color_vertex_array`..`n64_zbuffer`, W7) add normals, colours
  and texture coordinates. Ported from paperboy-n64 `src/29ED0.cpp` and
  `src/gdb_vertex_array.cpp` (one TU here).
- Data owned: `.rodata` the assert's empty string (`D_800024C0`, literal) and
  `_vt.14GdbVertexArray`, then junk (`pad/main_80002548`, stale text `e: %s\nmi`); `.data`
  `gVertexArrayHeapId` (heap id for the arrays, initially -1), then `pad/main_80070B94`: 0x200C zero bytes
  nothing references by address (12 bytes of padding, then a 0x2000-byte object whose owner is
  unknown).
- Types: `GdbVertexArray`, `VertexColorAdjust` (`include/types/gdb_vertex_array.h`); the frustum
  tests take `FrustumData` (`include/types/gol_camera_base.h`) and plain float arrays.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Frustum_TestBox` | box (min, max) vs frustum planes | | matching | |
| `Frustum_TestSphere` | sphere vs frustum planes | camera, world entity, billboard, model entity | matching | |
| `read__14GdbVertexArrayP13GolFileParser` | `vfunc2`: parse float triples | vtable | matching | |
| `setHeapId__14GdbVertexArrayl` | static: sets `gVertexArrayHeapId` | | matching | |
| `freeNormals__14GdbVertexArray`…`setTexCoord__14GdbVertexArraylP5Vec3f` | empty virtuals (`vfunc5`, `vfunc15`..`vfunc11`) | vtable | matching | |
| `setPosition__14GdbVertexArraylP5Vec3f` | `vfunc10`: set vertex i | vtable | matching | |
| `getColor__14GdbVertexArraylPUc`…`getTexCoord__14GdbVertexArraylP5Vec3f` | `vfunc9`..`vfunc7`: zero colour/normal/uv | vtable | matching | |
| `getPosition__14GdbVertexArraylP5Vec3f` | `vfunc6`: get vertex i | vtable | matching | |
| `free__14GdbVertexArray` | `vfunc4`: free the array | vtable | matching | |
| `allocate__14GdbVertexArrayl` | `vfunc3`: allocate `n` vertices | vtable | matching | |
| `_._14GdbVertexArray`, `__14GdbVertexArray` | destructor, constructor | | matching | |
| `getType__14GdbVertexArray`…`getPositions__14GdbVertexArray` | accessors | | matching | |

## Open questions
- The 0x2000-byte zero block at 0x80070BA0 (us): unreferenced by any `%hi/%lo` or pointer word;
  it may belong to this TU (after `gVertexArrayHeapId`) or to `gol_attached_surface`/`n64_draw_state`. Kept as bytes in
  `pad/main_80070B94` until an owner is found.

## Reported to the coordinator
- The TU is complete, so `sect_split.py` takes its `.data` from the object: `gVertexArrayHeapId` is
  defined in the C; the zero block after it is a hand-made pad piece (above).
