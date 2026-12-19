# src/main/gol_texture — GolTexture, the texture surface base

## Summary
- Purpose: `GolTexture` (Lego Racers name, tentative): a `GolSurface` with a colour key
  (`unk30`), flags (0x36) and 8 more bytes (`unk38`). `vfunc16(device, image)` asks the render
  device for a texture format matching the image file's, allocates (`vfunc14`) and has the
  image file blit itself in (`GolImgFile` slot 6), with the colour key when flag 0x20 is set.
- paperboy-n64's `BunyipScene` (vfunc16's second argument) is `GolImgFile`: same layout (format
  at 0x4C, size at 0x40/0x44, colour key at 0x9C, vptr at 0x5AC) and slot 6 is its blit.
- Data owned: `.rodata` `gZeroColorKey` (a zero `ColorRGBA`, the colour key stored when the device
  sets flag 0x200), `_vt.10GolTexture` (14/15 pure).
- Ported from paperboy-n64 `src/gol_texture.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `loadImage__10GolTextureP15GolRenderDeviceP10GolImgFile` | `vfunc16`: create from an image file | matching |
| `__10GolTexture` | | matching |
| `setParam__10GolTextureUs`…`getParam__10GolTexture` | accessors: `unk34`, flags, `unk38`, the colour key (setting it sets flag 0x800), flag tests | matching |
| `_._10GolTexture` | implicit destructor, emitted after the vtable | matching |

## Open questions
- `GolResourceName` (`unk38`, 8 bytes) is still a paperboy-n64 nickname: rename to
  `GolTexture_Sub` or a real type once its use is known.
