# src/main/tu_2DC10 — Unk_80002A78, a tiled image drawn with texture rectangles (still asm)

## Summary
- Purpose: `Unk_80002A78`, a subclass of `tu_1AA60`'s tiled surface (`TiledSurface` in
  `include/types/surface/tiled_surface.h`, a paperboy-n64 view: vptr at 0x4C, constructor
  `__12TiledSurface`, destructor `_._12TiledSurface`, its slot 5 `func_80019E60` and slot 7
  `func_8001AEA4`) whose tiles are `Unk_800037A8` textures (`tiles` at 0x50, `rows * cols`
  of them, heap `D_80072BE0`). The big `func_8002D010` draws the image (or a source rectangle
  of it, `func_8002DBF8` passes the whole image) into the device's display list as texture
  rectangles, like `Unk_80002A08::vfunc4`-`vfunc7` (`tu_2D1C0`): reserve, TLUT load,
  `func_80033528`, `Unk_8002BD80::func_8002BC14`; float literals 1.0, 1024, 4, 32.
- Vtable `D_80002A78` (slots): 1 `func_8002DE34` allocate the row sizes (`unk0`, `rows`
  words), 2 `func_8002DDD0` allocate the column sizes (`unk4`), 3 `func_8002DCD0` allocate the
  tiles, 4 `func_8002DC40(row, col, format)` create tile (row, col) with the device at 0x20 and
  the sizes, 5 base `func_80019E60`, 6 destructor `func_8002DF60`, 7 `func_8002DE98` free all
  then the base's slot 7, 8 `func_8002DBC8(row, col)` tile (row, col).
- Data: `.rodata` `""`, floats, the vtable; `.data` `D_80072BE0` (-1; `func_8002DBBC` sets it).
- Callers: `tu_318E0` (`func_8002DBF8`, `func_8002D010`); constructor `func_8002DFA8` from
  `tu_2EBF0` and `tu_39890`.

## Status
All 11 functions still asm. The class can't be declared against `TiledSurface` as it stands:
its virtual order is wrong (the destructor is slot 6, not 1; slots 1-4 are the allocators and
the tile creator), and the device at +0x20 sits inside its `unk8[0x20]` pad. The constructor
and destructor also reference the base's (asm) constructor and destructor by placeholder
names, so this TU waits for `tu_1AA60`'s owner (W3) to settle the base class.

## Reported to the coordinator
- `TiledSurface` (W3): slot order as above; +0x20 is the `GolRenderDevice*`; `unk0`/`unk4` are
  the row/column size arrays (`tileWidths`/`tileHeights`: check which is which, `func_8002DC40`
  passes `unk0[row]` then `unk4[col]` as width, height).
