# src/main/n64_palette — N64Palette, an RGBA5551 palette (paperboy-n64 `Dunnart`)

## Summary
- Purpose: `GolPaletteBase` implementation storing u16 RGBA5551 entries (`data`, `count`):
  converts to/from RGBA8 (`vfunc1`/`vfunc2` ranges, `vfunc3` one entry), copies another
  palette (`vfunc4`), finds a colour (`vfunc5`), allocates 2^depth entries (`allocate__10N64PaletteP16GolSurfaceFormat`).
  `setHeapId__10N64Palettel` sets its heap id `gN64PaletteHeapId`.
- Data owned: `.rodata` `""` (literal), `_vt.10N64Palette`, junk after (`pad/main_80002D48`);
  `.data` `gN64PaletteHeapId` (heap id, -1), defined in C now that the TU is complete (junk after:
  `pad/main_80072C14`).
- Types: `N64Palette` in `include/types/n64_palette.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `getEntries__10N64PalettePUclUl` | `vfunc1`: entries → RGBA8 | matching |
| `getCount__10N64Palette` | `vfunc8`: count | matching |
| `getFreeCount__10N64Palette` | `vfunc7`: count | matching |
| `getFirstFree__10N64Palette` | `vfunc6`: 0 | matching |
| `setHeapId__10N64Palettel` | static: set the heap id | matching |
| `findColor__10N64PalettePUc` | `vfunc5`: index of a colour, or -1 | matching (paperboy-n64's draft replaced by a plain loop) |
| `copyFrom__10N64PaletteP14GolPaletteBase` | `vfunc4`: copy another palette | matching |
| `getEntry__10N64PalettePUcl` | `vfunc3`: entry → RGBA8 | matching |
| `setEntries__10N64PaletteP9ColorRGBAlUl` | `vfunc2`: RGBA8 → entries | matching |
| `free__10N64Palette` | free | matching |
| `allocate__10N64PaletteP16GolSurfaceFormat` | allocate for a format | matching |
| `_._10N64Palette` | destructor | matching |
| `__10N64Palette` | constructor | matching |
| `getHeapId__10N64Palette` | static: get the heap id | matching |
| `getData__10N64Palette` | data | matching |
| `hasData__10N64Palette` | data != NULL | matching |
