# src/main/tu_27B10 — GolPalettedTexture, a texture with its own palette

## Summary
- Purpose: `GolPalettedTexture` (Lego Racers name, tentative): `GolTexture` with an embedded
  `GolTexturePalette` at 0x40; `vfunc14` allocates the pixel buffer (and the palette for a
  paletted format), `vfunc15` frees them. The font code's draw surface `D_8008CA40` is one.
- Data owned: `.rodata` the literal "" (`D_80002150`), `_vt.18GolPalettedTexture`. `.data`
  `D_80070B50`: heap id (`-1`), set by `func_80026F10`; junk after it (`pad/main_80070B54`).
- Ported from paperboy-n64 `src/gol_paletted_texture.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80026F10` | static: set the heap id | matching |
| `func_80026F1C` | `vfunc8`: the palette | matching |
| `func_80026F24` | `vfunc15`: free palette and pixels | matching |
| `func_80026F68` | `vfunc14(device, format, w, h)`: allocate | matching |
| `_._18GolPalettedTexture` | | matching |
| `func_800270D8` / `func_800270E8` | heap id / palette | matching |
| `func_800270F0` | `vfunc16`: calls `GolTexture::vfunc16` | matching |
