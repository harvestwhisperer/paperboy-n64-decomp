# src/main/gol_bmp_file — GolBmpFile, .bmp image reader

## Summary
- Purpose: `GolBmpFile` (Lego Racers name, tentative), the `GolImgFile` for .bmp files: parses
  the header ('BM', or the game's own compact header whose first byte holds the depth), reads
  the palette, decodes rows (optionally LZSS-compressed, `lzss_decompress`) into a surface, a
  tiled surface or a buffer; appends ".bmp" to names without it (into `pathBuf` when it fits).
- Data owned: `.rodata` the literals ".bmp" (`D_80000FE0`) and "" (`D_80000FE8`), a jump table,
  `_vt.10GolBmpFile`, then junk (`pad/main_800010B8`). `.data` `gBmpExtension`: pointer to ".bmp"
  (the extension, also returned by `vfunc5`); junk after it (`pad/main_8006F614`).
- Types: `GolBmpFile`, `BmpHeader` (`include/types/gol_bmp_file.h`).
- Ported from paperboy-n64 `src/gol_bmp_file.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `readHeader__10GolBmpFile` | `vfunc1`: parse header and palette | matching |
| `readToSurface__10GolBmpFileP10GolSurfacelPUc` | `vfunc6`: decode into a surface (scaled, flipped) | matching |
| `decodeToSurface__10GolBmpFilePUcP10GolSurfacelT1` | `vfunc9`: decode from a memory buffer | matching |
| `readToBuffer__10GolBmpFilePUc` | `vfunc8`: decode into a buffer | matching |
| `readToTiledSurface__10GolBmpFileP12TiledSurfacelPUc` | `vfunc7`: decode into a tiled surface | matching |
| `open__10GolBmpFilePCc` | `vfunc3`: open, adding ".bmp" | matching |
| `getExtension__10GolBmpFile` | `vfunc5`: the extension | matching |
| `__10GolBmpFile`, `_._10GolBmpFile` | | matching |
