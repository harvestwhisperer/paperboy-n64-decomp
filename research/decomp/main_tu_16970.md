# src/main/tu_16970 — GolSurface, the base 2D surface

## Summary
- Purpose: `GolSurface` (Lego Racers name, tentative): a `GolSurfaceFormat`, two buffers
  (`unk18`, `unk1C`) with lock/unlock virtuals (slots 2–5, flags in `unk22`/`unk24`), pitch
  (`unk20`), width/height (`unk26`/`unk28`); fill (slot 9), blit from a surface (slot 10) or
  from raw memory with a clip rectangle (slot 11), 4/8/16/24/32-bit. Then 37 one-line wrappers
  that read the format (free functions taking the surface, as in paperboy-n64).
- Data owned: `.rodata` `jtbl_800011E0` (slot 9's switch on the depth), `_vt.10GolSurface`, then
  junk (`pad/main_800012C8`, added by `obj_fit`).
- Types: `GolSurface`, `GolPaletteBase`, `Rect16970` in `include/types/gol_surface.h`; the
  wrappers' prototypes in `src/main/tu_16970.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80015D70` | `vfunc9`: fill with a pixel value | vtable | NON_MATCHING tier 1: row counter/end registers swapped | |
| `func_80015FD4` | `vfunc11`: copy a rectangle from memory | vtable | NON_MATCHING tier 1: regalloc, address order | |
| `func_800162D4` | `vfunc10`: copy from another surface (palette too) | vtable | matching | |
| `func_80016450`…`func_800164FC` | `vfunc13`…`vfunc2`: stubs, palette getter, lock/unlock | vtable | matching | |
| `_._10GolSurface`, `__10GolSurface` | destructor, constructor | | matching | |
| `func_800165C4`…`func_80016830` | format/flag/size accessors | | matching | |

## Open questions
- The free functions take the surface as their first argument; they are probably non-virtual
  methods (no evidence for names; paperboy-n64 kept them `extern "C"`).
