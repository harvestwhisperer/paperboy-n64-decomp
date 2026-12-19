# src/main/gol_surface_format — GolSurfaceFormat, a pixel format's channel masks

## Summary
- Purpose: `GolSurfaceFormat` (Lego Racers name, tentative): red/green/blue/alpha masks, a
  second mask (`unk10`), a palette mask and the bit depth. Packs RGBA bytes into a pixel and back;
  per-mask trailing-zero counts (`ctz*`, 32 for an empty mask) and widths (`bitWidth*`).
- Data owned: none. Types: `include/types/gol_surface_format.h`. Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `packColor__16GolSurfaceFormatPCUc` | RGBA bytes to a pixel | `packColor__10GolSurfacePCUc` | matching | |
| `unpackColor__16GolSurfaceFormatUlPUc` | pixel to RGBA bytes | | matching | |
| `ctzPaletteMask`…`ctzMaskRed` | shift of each mask | `gol_surface` wrappers | matching | |
| `bitWidthPaletteMask`…`bitWidthMaskRed` | width of each mask | `gol_surface`, `GolRenderDevice::vfunc4` | matching | |
