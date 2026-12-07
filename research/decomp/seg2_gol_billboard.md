# src/seg2/gol_billboard — GolBillboard

## Summary
- Purpose: `GolBillboard` (Lego Racers name, tentative; paperboy-n64
  `src/scene/gol_billboard.cpp`), a `GolWorldEntity` drawn as a camera-facing sprite: an image
  entry or an animation table (`unk38`, frame `unk56`), width/height, a visibility distance
  (`unk50`, default `9.999999934e+36f` = unlimited), flags at 0x54 (1 = set, 2 = has a facing
  vector, 4 = animated). Drawn through `GolRenderDevice::vfunc45`.
- Data owned: `.rodata` `_vt.12GolBillboard`, then four literals (scope `literal`); no junk.
- Types: `GolBillboard`, `FennecEntry`, `FennecAnimData` in `include/types/scene/gol_billboard.h`;
  `hasImage__12GolBillboard` returns `s32` (`unk54 & 1`; paperboy-n64 had `u16`, `return unk54`).
- Uses `sqrtf` through `include/ultra_gu.h` (libultra's `PR/gu.h` with C linkage).
- Versions: identical.
- Emission: paperboy-n64's arrangement (four ordinary bodies, the rest `inline` in reverse
  ROM order) gives the ROM's vtable-first `.rodata`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `isTranslucent__12GolBillboard` | `vfunc9`: current entry's `0x1100` flags | vtable | matching | |
| `draw__12GolBillboardP15GolRenderDevice` | `vfunc8`: draws itself | vtable | matching | |
| `getCurrentMaterial__12GolBillboard` | current entry (animated: the frame's) | | matching | |
| `testRange__12GolBillboardP5Vec3fP28GolWorldEntity_FrustumResult` | in-range test against the visibility distance | | matching | |
| `testFrustum__12GolBillboardP11FrustumDataP28GolWorldEntity_FrustumResult` | `vfunc6`: distance and frustum test | vtable | matching | |
| `clearImage__12GolBillboard`, `setImage__12GolBillboardP11GolMaterialfff` | `vfunc21`/`vfunc20`: clear / set image and size | vtable | matching | |
| `setAnimatedImage__12GolBillboardP21GolModelMaterialTablelfff` | sets an animated image | | matching | |
| `__12GolBillboard` | constructor | | matching | |
| `getFrames__12GolBillboard`…`hasImage__12GolBillboard` | accessors | | matching | |
