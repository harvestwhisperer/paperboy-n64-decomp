# src/main/tu_27D10 — GolTgaFile, .tga image reader

## Summary
- Purpose: `GolTgaFile` (Lego Racers name, tentative), the `GolImgFile` for Targa files:
  parses the 18-byte header and the colour map (15/16/24/32-bit), decodes raw or RLE rows
  (`decompressTgaRle`) into a surface or a tiled surface; appends ".tga" to names without it.
- Data owned: `.rodata` the literals ".tga" (`D_800021E0`) and "" (`D_800021E8`), a jump table,
  `_vt.10GolTgaFile`, then junk (`pad/main_800022B8`). `.data` `D_80070B60`: pointer to ".tga";
  junk after it (`pad/main_80070B64`).
- Types: `GolTgaFile` (`include/types/gol_tga_file.h`).
- Ported from paperboy-n64 `src/gol_tga_file.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80027110` | `vfunc1`: parse header and colour map | matching |
| `func_800275FC` | `vfunc6`: decode into a surface | matching |
| `decompressTgaRle__10GolTgaFilePUcT1` | one RLE row | matching |
| `func_80027AF8` | `vfunc7`: decode into a tiled surface | matching |
| `func_8002820C` | `vfunc3`: open, adding ".tga" | matching |
| `func_80028308` | `vfunc5`: the extension | matching |
| `__10GolTgaFile` | | matching |
| `func_80028354` / `func_8002835C` | `vfunc9`/`vfunc8`: empty | matching |
| `_._10GolTgaFile` | implicit destructor | matching |
