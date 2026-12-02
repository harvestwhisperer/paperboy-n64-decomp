# src/seg2/tu_ED560 — GolBillboard

## Summary
- Purpose: `GolBillboard` (Lego Racers name, tentative; paperboy-n64
  `src/scene/gol_billboard.cpp`), a `GolWorldEntity` drawn as a camera-facing sprite: an image
  entry or an animation table (`unk38`, frame `unk56`), width/height, a visibility distance
  (`unk50`, default `9.999999934e+36f` = unlimited), flags at 0x54 (1 = set, 2 = has a facing
  vector, 4 = animated). Drawn through `GolRenderDevice::vfunc45`.
- Data owned: `.rodata` `_vt.12GolBillboard`, then four literals (scope `literal`); no junk.
- Types: `GolBillboard`, `FennecEntry`, `FennecAnimData` in `include/types/scene/gol_billboard.h`;
  `func_80125600` returns `s32` (`unk54 & 1`; paperboy-n64 had `u16`, `return unk54`).
- Uses `sqrtf` through `include/ultra_gu.h` (libultra's `PR/gu.h` with C linkage).
- Versions: identical.
- Emission: paperboy-n64's arrangement (four ordinary bodies, the rest `inline` in reverse
  ROM order) gives the ROM's vtable-first `.rodata`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80125180` | `vfunc9`: current entry's `0x1100` flags | vtable | matching | |
| `func_801251BC` | `vfunc8`: draws itself | vtable | matching | |
| `func_801251EC` | current entry (animated: the frame's) | | matching | |
| `func_80125224` | in-range test against the visibility distance | | matching | |
| `func_801252D8` | `vfunc6`: distance and frustum test | vtable | matching | |
| `func_801253B8`, `func_80125434` | `vfunc21`/`vfunc20`: clear / set image and size | vtable | matching | |
| `func_801253CC` | sets an animated image | | matching | |
| `__12GolBillboard` | constructor | | matching | |
| `func_80125524`…`func_80125600` | accessors | | matching | |
