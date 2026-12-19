# src/main/n64_font — N64Font, the N64 font (RDP texture rectangles)

## Summary
- Purpose: `N64Font`, the `GolFontBase` (`gol_font_base`) that draws on the N64: its glyph
  strips are `N64Texture` textures (`vfunc2` creates them on the font heap `gFontHeap`: the
  first `unk00 - 1` strips `unk04` x `unk08`, the last `unk0C` x `unk10`). Drawing a string:
  `vfunc4(device, numChars)` reserves `unk00 * 19 + numChars * 3 + 40` commands in the device's
  current display list and sets the RDP up (pipe sync, no perspective, point filtering, flat
  shading, combine `MODULATE*_PRIM` with the font colour `unk38` as primitive colour; with font
  flag 0x20 an alpha-compare `TEX_EDGE` mode, else an opaque mode, anti-aliased and/or
  z-buffered after the device flags 0x40/0x20), tracking the device's cached RDP state word at
  +0x130; `vfunc5(i)` selects strip i (loads its 16- or 256-colour TLUT, then the texture through
  `emitTextureLoad__16N64RenderContextPP3GfxP10GolSurface`); `vfunc6(src, dst)` draws one glyph as a texture rectangle (scaled);
  `vfunc7` restores perspective and closes the reservation (`N64DisplayList::commit__14N64DisplayListl`).
- Strings: `""` (assert).
- Data owned: `.rodata` `""` (literal), the vtable `_vt.7N64Font`, junk (`pad/main_80002A58`).
- Types: `N64Font` (`include/types/n64_font.h`). `GolFontBase`'s pure virtuals now
  have their argument types (`include/types/gol_font_base.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `createStrips__7N64FontP15GolRenderDeviceP16GolSurfaceFormat` | `vfunc2(device, format)`: create the glyph strips | vtable | matching | |
| `beginDraw__7N64FontP15GolRenderDeviceUl` | `vfunc4(device, numChars)`: begin a string | vtable | matching | |
| `selectStrip__7N64Fontl` | `vfunc5(i)`: select strip i | vtable | matching | |
| `endDraw__7N64Font` | `vfunc7`: end a string | vtable | matching | |
| `drawGlyph__7N64FontP7GolRectT1` | `vfunc6(src, dst)`: draw a glyph | vtable | matching | |
| `getStrip__7N64Fontl` | `vfunc3(i)`: strip i | vtable | matching | |
| `free__7N64Font` | `vfunc9`: free the strips | vtable, dtor | matching | |
| `_._7N64Font`, `__7N64Font` | destructor, constructor (asm label) | `n64_font_set`, `n64_platform` | matching | `_._7N64Font` (rename pending) |

## Open questions
- The N64RenderContext fields this TU uses are reached through casts (`ctxRenderState` etc.):
  +0x130 cached RDP state bits, +0x140, +0x14C, +0x204 `N64DisplayList[]` display lists (stride
  0x18), +0x308 the current list's index.

## Reported to the coordinator
- Renames: `_vt.7N64Font _vt.7N64Font`, `_._7N64Font _._7N64Font`; optionally
  `__7N64Font __7N64Font` (called from `n64_platform`'s asm).
- `N64RenderContext` (W4): the fields above.
- `emitTextureLoad__16N64RenderContextPP3GfxP10GolSurface` (`n64_render_context`) declared in `n64_render_context.h` as
  `(GolRenderDevice* device, Gfx** dl, GolTexture* tex)`: loads a texture into the list.

## Compiler flag
- Whole at `-O2` (pass 15). The order says `-O3` (`getStrip`, `free`, destructor, constructor as the tail, the others in place),
  and the reversed source matches function by function, but `endDraw` is deferred there: 44 RTL instructions against a
  limit of 72, highest uid 122 against 216. Inline accessors for the display list and the current texture do not make up for it.
- `drawGlyph`: the steps and the four shifted coordinates are locals set before `gSPTextureRectangle`.
