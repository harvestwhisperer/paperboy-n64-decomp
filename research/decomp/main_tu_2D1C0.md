# src/main/tu_2D1C0 — Unk_80002A08, the N64 font (RDP texture rectangles)

## Summary
- Purpose: `Unk_80002A08`, the `GolFontBase` (`tu_18120`) that draws on the N64: its glyph
  strips are `Unk_800037A8` textures (`vfunc2` creates them on the font heap `D_8006F620`: the
  first `unk00 - 1` strips `unk04` x `unk08`, the last `unk0C` x `unk10`). Drawing a string:
  `vfunc4(device, numChars)` reserves `unk00 * 19 + numChars * 3 + 40` commands in the device's
  current display list and sets the RDP up (pipe sync, no perspective, point filtering, flat
  shading, combine `MODULATE*_PRIM` with the font colour `unk38` as primitive colour; with font
  flag 0x20 an alpha-compare `TEX_EDGE` mode, else an opaque mode, anti-aliased and/or
  z-buffered after the device flags 0x40/0x20), tracking the device's cached RDP state word at
  +0x130; `vfunc5(i)` selects strip i (loads its 16- or 256-colour TLUT, then the texture through
  `func_80033528`); `vfunc6(src, dst)` draws one glyph as a texture rectangle (scaled);
  `vfunc7` restores perspective and closes the reservation (`Unk_8002BD80::func_8002BC14`).
- Strings: `""` (assert).
- Data owned: `.rodata` `""` (literal), the vtable `_vt.12Unk_80002A08`, junk (`pad/main_80002A58`).
- Types: `Unk_80002A08` (`include/types/unk_80002A08.h`). `GolFontBase`'s pure virtuals now
  have their argument types (`include/types/gol_font_base.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8002C5C0` | `vfunc2(device, format)`: create the glyph strips | vtable | matching | |
| `func_8002C778` | `vfunc4(device, numChars)`: begin a string | vtable | matching | |
| `func_8002CABC` | `vfunc5(i)`: select strip i | vtable | matching | |
| `func_8002CCD8` | `vfunc7`: end a string | vtable | matching | |
| `func_8002CD78` | `vfunc6(src, dst)`: draw a glyph | vtable | NON_MATCHING tier 1: two scheduling differences | |
| `func_8002CEC0` | `vfunc3(i)`: strip i | vtable | matching | |
| `func_8002CEE0` | `vfunc9`: free the strips | vtable, dtor | matching | |
| `_._12Unk_80002A08`, `__12Unk_80002A08` | destructor, constructor (asm label) | `tu_2CD50`, `tu_39890` | matching | `_._12Unk_80002A08` (rename pending) |

## Open questions
- The N64RenderContext fields this TU uses are reached through casts (`ctxRenderState` etc.):
  +0x130 cached RDP state bits, +0x140, +0x14C, +0x204 `Unk_8002BD80[]` display lists (stride
  0x18), +0x308 the current list's index.

## Reported to the coordinator
- Renames: `_vt.12Unk_80002A08 _vt.12Unk_80002A08`, `_._12Unk_80002A08 _._12Unk_80002A08`; optionally
  `__12Unk_80002A08 __12Unk_80002A08` (called from `tu_39890`'s asm).
- `N64RenderContext` (W4): the fields above.
- `func_80033528` (`tu_318E0`) declared in `tu_318E0.h` as
  `(GolRenderDevice* device, Gfx** dl, GolTexture* tex)`: loads a texture into the list.
