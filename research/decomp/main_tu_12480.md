# src/main/tu_12480 — GolBmpFile, .bmp image reader

## Summary
- Purpose: `GolBmpFile` (Lego Racers name, tentative), the `GolImgFile` for .bmp files: parses
  the header ('BM', or the game's own compact header whose first byte holds the depth), reads
  the palette, decodes rows (optionally LZSS-compressed, `lzss_decompress`) into a surface, a
  tiled surface or a buffer; appends ".bmp" to names without it (into `pathBuf` when it fits).
- Data owned: `.rodata` the literals ".bmp" (`D_80000FE0`) and "" (`D_80000FE8`), a jump table,
  `_vt.10GolBmpFile`, then junk (`pad/main_800010B8`). `.data` `D_8006F610`: pointer to ".bmp"
  (the extension, also returned by `vfunc5`); junk after it (`pad/main_8006F614`).
- Types: `GolBmpFile`, `BmpHeader` (`include/types/gol_bmp_file.h`).
- Ported from paperboy-n64 `src/gol_bmp_file.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80011880` | `vfunc1`: parse header and palette | matching |
| `func_80012384` | `vfunc6`: decode into a surface (scaled, flipped) | matching |
| `func_80012954` | `vfunc9`: decode from a memory buffer | matching |
| `func_80012CE8` | `vfunc8`: decode into a buffer | matching |
| `func_80012F8C` | `vfunc7`: decode into a tiled surface | matching |
| `func_8001393C` | `vfunc3`: open, adding ".bmp" | matching |
| `func_80013A60` | `vfunc5`: the extension | matching |
| `__10GolBmpFile`, `_._10GolBmpFile` | | matching |
