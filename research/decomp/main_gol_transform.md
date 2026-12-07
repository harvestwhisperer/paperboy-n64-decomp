# src/main/gol_transform — GolTransform

## Summary
- Purpose: `GolTransform` (Lego Racers name, tentative; paperboy-n64
  `src/camera/gol_transform.cpp`), the concrete transform node: a local 3×4 matrix (rows at
  0x10/0x20/0x30, translation at 0x40) and a world 4×4 (0x50..0x8C) that `vfunc1`/
  `updateWorldScaled__12GolTransformf` (scaled) recompute and push down the child tree (`updateFromParent__12GolTransformP12GolTransform`, recursive,
  `mat4_mul` = 4×4 product). Implements `GolTransformBase`'s 19 pure virtuals.
- Data owned: `.rodata` `_vt.12GolTransform`, then three literals (`2.0f`, `1.0f`, `1.0f`;
  scope `literal`), then junk (`pad/main_800028FC`).
- Types: `GolTransform` in `include/types/camera/gol_transform.h`.
- Versions: identical.
- Emission: the vtable precedes the literals of `vfunc12` and the constructor, so the first
  nine bodies (`vfunc3`…`vfunc13`) are ordinary and the rest `inline` in reverse ROM order.
  `updateFromParent__12GolTransformP12GolTransform` is then defined before `vfunc1` and `updateWorldScaled__12GolTransformf`, and the compiler
  inlines it once into each: their source is a plain loop calling it per child (paperboy-n64
  wrote the inlined level out by hand and kept `vfunc1`, `vfunc12` and the vtable as asm).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `inverseTransformPoint__12GolTransformPfT1` | `vfunc3`: world point → local | vtable | matching | |
| `copyFrom__12GolTransformP16GolTransformBase` | `vfunc19`: copies another transform's local matrix | vtable | matching | |
| `getRotation__12GolTransformPf` | `vfunc6`: rotation → quaternion (`mat3_to_quat`) | vtable | matching | |
| `setPosition__12GolTransformPf`…`getRight__12GolTransformPf` | `vfunc18`…`vfunc13`: translation set/get, squared distance, row getters | vtable | matching | |
| `setRotation__12GolTransformPf` | `vfunc12`: quaternion → rotation | vtable | matching | |
| `updateWorldScaled__12GolTransformf` | scaled world matrix, then children | | matching | |
| `updateWorld__12GolTransform` | `vfunc1`: world matrix, then children | vtable | matching | |
| `updateFromParent__12GolTransformP12GolTransform` | child's world = local × parent's world, recursively | | matching | |
| `inverseTransformVector__12GolTransformPfT1`…`transformPoint__12GolTransformPfT1` | `vfunc5`/`vfunc4`/`vfunc2`: vector and point transforms | vtable | matching | |
| `setRightForward__12GolTransformPfT1`, `setForwardUp__12GolTransformPfT1` | `vfunc11`/`vfunc10`: rotation from two vectors (`vec3_normalize` normalize) | vtable | matching | |
| `getRightForward__12GolTransformPfT1`…`getAxes__12GolTransformPfN21` | `vfunc9`/`vfunc8`/`vfunc7`: row getters | vtable | matching | |
| `__12GolTransform` | constructor: identity | | matching | |
| `getWorldPosition__12GolTransformPf`…`getLocalMatrix__12GolTransform` | world translation, world and local matrix pointers | | matching | |
