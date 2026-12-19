# src/main/gol_surface — GolSurface, the base 2D surface

## Summary
- Purpose: `GolSurface` (Lego Racers name, tentative): a `GolSurfaceFormat`, two buffers
  (`unk18`, `unk1C`) with lock/unlock virtuals (slots 2–5, flags in `unk22`/`unk24`), pitch
  (`unk20`), width/height (`unk26`/`unk28`); fill (slot 9), blit from a surface (slot 10) or
  from raw memory with a clip rectangle (slot 11), 4/8/16/24/32-bit. Then 37 one-line wrappers
  that read the format (free functions taking the surface, as in paperboy-n64).
- Data owned: `.rodata` `jtbl_800011E0` (slot 9's switch on the depth), `_vt.10GolSurface`, then
  junk (`pad/main_800012C8`, added by `obj_fit`).
- Types: `GolSurface`, `GolPaletteBase`, `GolRect` in `include/types/gol_surface.h`; the
  wrappers' prototypes in `src/main/gol_surface.h`.
- Built `-O3`, whole: `fill` and `blitRaw` in place, the rest is the tail in reverse source order.
- `fill`'s loops are written with labels: the row counter (`$a0`) is allocated before the row's end (`$a2`) in every case, which
  fits the references counted without loop weight only (counter 16/81, end 3/7; with loops 28/81 against 7/7). Every `do`/`for`
  wording tried gives the end the lower register. `blitRaw`'s loops are real ones.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `fill__10GolSurfaceUl` | `vfunc9`: fill with a pixel value | vtable | matching | |
| `blitRaw__10GolSurfacellPUclP7GolRect` | `vfunc11`: copy a rectangle from memory | vtable | matching | |
| `blit__10GolSurfacellP10GolSurfaceP7GolRect` | `vfunc10`: copy from another surface (palette too) | vtable | matching | |
| `copyFrontToBack__10GolSurfacePvssl`…`lock__10GolSurfacePPUcPll` | `vfunc13`…`vfunc2`: stubs, palette getter, lock/unlock | vtable | matching | |
| `_._10GolSurface`, `__10GolSurface` | destructor, constructor | | matching | |
| `packColor__10GolSurfacePCUc`…`getNumColumns__10GolSurface` | format/flag/size accessors | | matching | |

## Open questions
- The free functions take the surface as their first argument; they are probably non-virtual
  methods (no evidence for names; paperboy-n64 kept them `extern "C"`).
