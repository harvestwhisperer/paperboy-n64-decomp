# src/main/gol_tga_file — GolTgaFile, .tga image reader

## Summary
- Purpose: `GolTgaFile` (Lego Racers name, tentative), the `GolImgFile` for Targa files:
  parses the 18-byte header and the colour map (15/16/24/32-bit), decodes raw or RLE rows
  (`decompressTgaRle`) into a surface or a tiled surface; appends ".tga" to names without it.
- Data owned: `.rodata` the literals ".tga" (`D_800021E0`) and "" (`D_800021E8`), a jump table,
  `_vt.10GolTgaFile`, then junk (`pad/main_800022B8`). `.data` `gTgaExtension`: pointer to ".tga";
  junk after it (`pad/main_80070B64`).
- Types: `GolTgaFile` (`include/types/gol_tga_file.h`).
- Ported from paperboy-n64 `src/gol_tga_file.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `readHeader__10GolTgaFile` | `vfunc1`: parse header and colour map | matching |
| `readToSurface__10GolTgaFileP10GolSurfacelPUc` | `vfunc6`: decode into a surface | matching |
| `decompressTgaRle__10GolTgaFilePUcT1` | one RLE row | matching |
| `readToTiledSurface__10GolTgaFileP12TiledSurfacelPUc` | `vfunc7`: decode into a tiled surface | matching |
| `open__10GolTgaFilePCc` | `vfunc3`: open, adding ".tga" | matching |
| `getExtension__10GolTgaFile` | `vfunc5`: the extension | matching |
| `__10GolTgaFile` | | matching |
| `decodeToSurface__10GolTgaFilePUcP10GolSurfacelT1` / `readToBuffer__10GolTgaFilePUc` | `vfunc9`/`vfunc8`: empty | matching |
| `_._10GolTgaFile` | implicit destructor | matching |
