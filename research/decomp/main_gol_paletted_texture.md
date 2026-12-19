# src/main/gol_paletted_texture — GolPalettedTexture, a texture with its own palette

## Summary
- Purpose: `GolPalettedTexture` (Lego Racers name, tentative): `GolTexture` with an embedded
  `GolTexturePalette` at 0x40; `vfunc14` allocates the pixel buffer (and the palette for a
  paletted format), `vfunc15` frees them. The font code's draw surface `sFontTexture` is one.
- Data owned: `.rodata` the literal "" (`D_80002150`), `_vt.18GolPalettedTexture`. `.data`
  `gPalettedTextureHeapId`: heap id (`-1`), set by `setHeapId__18GolPalettedTexturel`; junk after it (`pad/main_80070B54`).
- Ported from paperboy-n64 `src/gol_paletted_texture.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `setHeapId__18GolPalettedTexturel` | static: set the heap id | matching |
| `getPalette__18GolPalettedTexture` | `vfunc8`: the palette | matching |
| `destroy__18GolPalettedTexture` | `vfunc15`: free palette and pixels | matching |
| `create__18GolPalettedTextureP15GolRenderDeviceP16GolSurfaceFormatll` | `vfunc14(device, format, w, h)`: allocate | matching |
| `_._18GolPalettedTexture` | | matching |
| `getHeapId__18GolPalettedTexture` / `getTexturePalette__18GolPalettedTexture` | heap id / palette | matching |
| `loadImage__18GolPalettedTextureP15GolRenderDeviceP10GolImgFile` | `vfunc16`: calls `GolTexture::vfunc16` | matching |
