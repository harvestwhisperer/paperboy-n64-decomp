# src/main/n64_texture — N64Texture, a texture with an RGBA5551 palette (paperboy-n64 `Echidna`)

## Summary
- Purpose: `GolTexture` subclass with an embedded palette `N64Palette` (`n64_palette`) at 0x40:
  `vfunc14` allocates the pixel buffer (and the palette when the format has one), `vfunc15`
  frees both. `setHeapId__10N64Texturel` sets its heap id `gN64TextureHeapId`.
- Data owned: `.rodata` `""` (literal), `_vt.10N64Texture`. `.data` `gN64TextureHeapId` (`s32 = -1`,
  then 12 bytes of linker padding, `pad/main_800740A4`).
- Types: `N64Texture` in `include/types/n64_texture.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `setHeapId__10N64Texturel` | static: set the heap id | matching |
| `getPalette__10N64Texture` | `vfunc8`: the palette | matching |
| `destroy__10N64Texture` | `vfunc15`: free | matching |
| `create__10N64TextureP15GolRenderDeviceP16GolSurfaceFormatll` | `vfunc14`: allocate w×h at the format's depth | matching |
| `_._10N64Texture` | destructor | matching |
| `getHeapId__10N64Texture` | static: get the heap id | matching |
| `setTextureParam__10N64TextureUs` | stores a u16 at 0x34 (`GolTexture::unk34`) | matching |
| `setTextureFlags__10N64TextureUs` | stores a u16 at 0x36 (`GolTexture::flags`) | matching |

## Open questions
- `setTextureParam__10N64TextureUs`/`setTextureFlags__10N64TextureUs` have no callers: ordinary setters of this class (they follow
  `getHeapId__10N64Texture` in source order), duplicating `GolTexture::setParam__10GolTextureUs`/`setFlags__10GolTextureUs`.
