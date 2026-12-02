# src/main/tu_29ED0 — frustum tests and GdbVertexArray, a model's vertex positions

## Summary
- Purpose: two free frustum tests (box and sphere against the six planes of a camera's
  `FrustumData`, returning 0 outside / 1 crossing / 2 inside) and `GdbVertexArray` (Lego Racers
  name, tentative): a count (u16 0x00), a vertex format/stride hint (u16 0x02, 5) and a heap
  array of `Vec3f` (0x04), parsed from a `GolFileParser` array of float triples. Most virtuals
  are empty or return zeros here; subclasses (`tu_2EEA0`..`tu_3BEB0`, W7) add normals, colours
  and texture coordinates. Ported from paperboy-n64 `src/29ED0.cpp` and
  `src/gdb_vertex_array.cpp` (one TU here).
- Data owned: `.rodata` the assert's empty string (`D_800024C0`, literal) and
  `_vt.14GdbVertexArray`, then junk (`pad/main_80002548`, stale text `e: %s\nmi`); `.data`
  `D_80070B90` (heap id for the arrays, initially -1), then `pad/main_80070B94`: 0x200C zero bytes
  nothing references by address (12 bytes of padding, then a 0x2000-byte object whose owner is
  unknown).
- Types: `GdbVertexArray`, `PotorooTruffle` (`include/types/gdb_vertex_array.h`); the frustum
  tests take `FrustumData` (`include/types/gol_camera_base.h`) and plain float arrays.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800292D0` | box (min, max) vs frustum planes | | matching | |
| `func_80029480` | sphere vs frustum planes | camera, world entity, billboard, model entity | matching | |
| `func_80029520` | `vfunc2`: parse float triples | vtable | matching | |
| `func_80029654` | static: sets `D_80070B90` | | matching | |
| `func_80029660`…`func_80029688` | empty virtuals (`vfunc5`, `vfunc15`..`vfunc11`) | vtable | matching | |
| `func_80029690` | `vfunc10`: set vertex i | vtable | matching | |
| `func_800296D0`…`func_800296F4` | `vfunc9`..`vfunc7`: zero colour/normal/uv | vtable | matching | |
| `func_80029700` | `vfunc6`: get vertex i | vtable | matching | |
| `func_80029740` | `vfunc4`: free the array | vtable | matching | |
| `func_80029778` | `vfunc3`: allocate `n` vertices | vtable | matching | |
| `_._14GdbVertexArray`, `__14GdbVertexArray` | destructor, constructor | | matching | |
| `func_8002986C`…`func_80029890` | accessors | | matching | |

## Open questions
- The 0x2000-byte zero block at 0x80070BA0 (us): unreferenced by any `%hi/%lo` or pointer word;
  it may belong to this TU (after `D_80070B90`) or to `tu_2A4A0`/`tu_2A500`. Kept as bytes in
  `pad/main_80070B94` until an owner is found.

## Reported to the coordinator
- The TU is complete, so `sect_split.py` takes its `.data` from the object: `D_80070B90` is
  defined in the C; the zero block after it is a hand-made pad piece (above).
