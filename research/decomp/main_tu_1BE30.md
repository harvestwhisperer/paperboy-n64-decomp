# src/main/tu_1BE30 — GolImgFile, the image file base class

## Summary
- Purpose: `GolImgFile` (Lego Racers name, tentative): an image file (embedded `RomFile` leaf
  `Unk_80000AE0` at 0x10), its size, format (`GolSurfaceFormat` at 0x4C), 256-entry palette and
  colour key (`unk9C`, a `ColorRGBA`). Converts pixel rows between formats (4/8/16/24/32-bit
  sources to the destination format, with palette remapping and colour-key transparency),
  scales rows, maps a palette onto a destination palette (`func_8001B230`, nearest colour in
  `func_8001B5C8`). Subclasses: `GolBmpFile`, `GolTgaFile`; the font code's image files
  `D_8006F630`/`D_80070508` (`tu_18120`) are instances.
- Data owned: `.rodata` "\nFile: " (`D_80001620`), "" (`D_80001628`), ".img" (`D_800016A4`),
  two jump tables, `_vt.10GolImgFile`, and the compiler's local copy of `_vt.12Unk_80000AE0`
  (`D_80001778`, with its inline destructor `func_8001EBD0`). The three strings stay
  `INCLUDE_RODATA`: no literal order puts "\nFile: " before "" or ".img" between the jump
  tables. `.data` `D_80070AF0`: a `ColorRGBA` used for black palette entries.
- Types: `GolImgFile` (`include/types/gol_img_file.h`).
- Ported from paperboy-n64 `src/gol_img_file.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8001B230` / `func_8001B5C8` | map the palette onto a destination palette / find or add a colour | matching |
| `func_8001B794` | pick the conversion for a destination format | matching |
| `func_8001BAE0` | convert one row (dispatch) | matching |
| `func_8001BD54`…`func_8001D378` | row converters per source/destination depth | matching |
| `func_8001D500` | scale a row horizontally | NON_MATCHING tier 3 (jump-table load, loops) |
| `func_8001D738` | 2x2 downsample to 16-bit | matching |
| `func_8001DCFC` | 2x downsample of 8-bit pairs | NON_MATCHING tier 2 (branch layout) |
| `func_8001DD90` / `func_8001DEC0` / `func_8001E0BC` | decode from memory / with palette / set format | matching |
| `func_8001E1A8`…`func_8001E1D0` | `vfunc9`/`8`/`1`/`7`/`6`: empty; `vfunc5`: ".img" | matching |
| `func_8001E1DC`…`func_8001E6C0` | more row converters | matching |
| `func_8001E724` / `func_8001E764` | `vfunc4` close / `vfunc3` open (asserts with the stream's error message) | matching |
| `_._10GolImgFile`, `__10GolImgFile` | | matching |
| `func_8001E94C`…`func_8001EBC4` | flag setters, colour key/palette setters, format accessors | matching |
| `func_8001EBD0` | the compiler's local copy of `_._12Unk_80000AE0` | matching |
