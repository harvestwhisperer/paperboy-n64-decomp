# src/main/tu_2B9C0 — GolTransform

## Summary
- Purpose: `GolTransform` (Lego Racers name, tentative; paperboy-n64
  `src/camera/gol_transform.cpp`), the concrete transform node: a local 3×4 matrix (rows at
  0x10/0x20/0x30, translation at 0x40) and a world 4×4 (0x50..0x8C) that `vfunc1`/
  `func_8002B1D0` (scaled) recompute and push down the child tree (`func_8002B3B0`, recursive,
  `func_8000D6C0` = 4×4 product). Implements `GolTransformBase`'s 19 pure virtuals.
- Data owned: `.rodata` `_vt.12GolTransform`, then three literals (`2.0f`, `1.0f`, `1.0f`;
  scope `literal`), then junk (`pad/main_800028FC`).
- Types: `GolTransform` in `include/types/camera/gol_transform.h`.
- Versions: identical.
- Emission: the vtable precedes the literals of `vfunc12` and the constructor, so the first
  nine bodies (`vfunc3`…`vfunc13`) are ordinary and the rest `inline` in reverse ROM order.
  `func_8002B3B0` is then defined before `vfunc1` and `func_8002B1D0`, and the compiler
  inlines it once into each: their source is a plain loop calling it per child (paperboy-n64
  wrote the inlined level out by hand and kept `vfunc1`, `vfunc12` and the vtable as asm).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8002ADC0` | `vfunc3`: world point → local | vtable | matching | |
| `func_8002AF2C` | `vfunc19`: copies another transform's local matrix | vtable | matching | |
| `func_8002AF90` | `vfunc6`: rotation → quaternion (`func_8000E130`) | vtable | matching | |
| `func_8002AFF4`…`func_8002B0A0` | `vfunc18`…`vfunc13`: translation set/get, squared distance, row getters | vtable | matching | |
| `func_8002B0BC` | `vfunc12`: quaternion → rotation | vtable | matching | |
| `func_8002B1D0` | scaled world matrix, then children | | matching | |
| `func_8002B2CC` | `vfunc1`: world matrix, then children | vtable | matching | |
| `func_8002B3B0` | child's world = local × parent's world, recursively | | matching | |
| `func_8002B408`…`func_8002B590` | `vfunc5`/`vfunc4`/`vfunc2`: vector and point transforms | vtable | matching | |
| `func_8002B684`, `func_8002B7C8` | `vfunc11`/`vfunc10`: rotation from two vectors (`func_8000FC48` normalize) | vtable | matching | |
| `func_8002B8FC`…`func_8002B964` | `vfunc9`/`vfunc8`/`vfunc7`: row getters | vtable | matching | |
| `__12GolTransform` | constructor: identity | | matching | |
| `func_8002BA6C`…`func_8002BA90` | world translation, world and local matrix pointers | | matching | |
