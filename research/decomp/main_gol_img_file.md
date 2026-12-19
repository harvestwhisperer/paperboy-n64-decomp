# src/main/gol_img_file — GolImgFile, the image file base class

## Summary
- Purpose: `GolImgFile` (Lego Racers name, tentative): an image file (embedded `RomFile` leaf
  `GolFile` at 0x10), its size, format (`GolSurfaceFormat` at 0x4C), 256-entry palette and
  colour key (`unk9C`, a `ColorRGBA`). Converts pixel rows between formats (4/8/16/24/32-bit
  sources to the destination format, with palette remapping and colour-key transparency),
  scales rows, maps a palette onto a destination palette (`mapPalette__10GolImgFileP14GolPaletteBasePUc`, nearest colour in
  `findOrAddColor__10GolImgFileP9ColorRGBA`). Subclasses: `GolBmpFile`, `GolTgaFile`; the font code's image files
  `gBmpReader`/`gTgaReader` (`gol_font_base`) are instances.
- Data owned: `.rodata` "\nFile: " (`D_80001620`), "" (`D_80001628`), ".img" (`D_800016A4`),
  two jump tables, `_vt.10GolImgFile`, and the compiler's local copy of `_vt.12Unk_80000AE0`
  (`D_80001778`: `_vt.7GolFile`, with its implicit destructor `func_8001EBD0`). `.data` `gImgBlackColor`, (8, 8, 8): the colour black palette entries get.
- Types: `GolImgFile` (`include/types/gol_img_file.h`).
- Built `-O3`, whole. The source order is the reverse of the tail (constructor, `open` first, whose "\nFile: " heads the
  `.rodata`); `getExtension` stands between `setupConversion` and `scaleRow` (".img" between their jump tables), and
  `setImage` .. `convertImageHalf` before `scaleRow`, `downsampleRows8` last (they call it).
- Ported from paperboy-n64 `src/gol_img_file.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `mapPalette__10GolImgFileP14GolPaletteBasePUc` / `findOrAddColor__10GolImgFileP9ColorRGBA` | map the palette onto a destination palette / find or add a colour | matching |
| `setupConversion__10GolImgFileP16GolSurfaceFormatPUc` | pick the conversion for a destination format | matching |
| `convertRow__10GolImgFilePUcT1P16GolSurfaceFormat` | convert one row (dispatch) | matching |
| `convertRowRgbTo8__10GolImgFilePUcT1`…`convertRowIdx8To24__10GolImgFilePUcT1` | row converters per source/destination depth | matching |
| `scaleRow__10GolImgFilePUclll` | scale a row horizontally | matching |
| `downsampleRows16__10GolImgFilePUcT1PUs` | 2x2 downsample to 16-bit | matching |
| `downsampleRows8__10GolImgFilePUcN21` | 2x downsample of 8-bit pairs | matching |
| `convertImageHalf__10GolImgFilePUcT1UlUllP16GolSurfaceFormatlT1` / `convertImage__10GolImgFilePUcT1UlUllP16GolSurfaceFormatP14GolPaletteBaselT1` / `setImage__10GolImgFileP16GolSurfaceFormatUlUlUlPUcl` | decode from memory / with palette / set format | matching |
| `decodeToSurface__10GolImgFilePUcP10GolSurfacelT1`…`getExtension__10GolImgFile` | `vfunc9`/`8`/`1`/`7`/`6`: empty; `vfunc5`: ".img" | matching |
| `convertRowIdx8To32__10GolImgFilePUcPUl`…`remapRowIdx4Alt__10GolImgFilePUcT1` | more row converters | matching |
| `close__10GolImgFile` / `open__10GolImgFilePCc` | `vfunc4` close / `vfunc3` open (asserts with the stream's error message) | matching |
| `_._10GolImgFile`, `__10GolImgFile` | | matching |
| `disableBlackRemap__10GolImgFile`…`isOpen__10GolImgFile` | flag setters, colour key/palette setters, format accessors | matching |
| `func_8001EBD0` | the compiler's local copy of `_._7GolFile` | matching |
