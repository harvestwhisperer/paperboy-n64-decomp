# src/main/tu_2C9A0 — Unk_80002918, the double-buffered frame buffer

## Summary
- Purpose: `Unk_80002918 : GolDisplaySurface` (paperboy-n64 `StructYYSubA8Inner1`): two 16-bit
  RGBA5551 buffers (`unk18` front, `unk38` back) allocated from the heap `D_80072BC0`; slot 14
  allocates both, clears them, unblanks the VI on the draw state's first swap and shows the front
  one; slot 6 swaps; slot 13 copies front to back.
- Data owned: `.data` `D_80072BC0` (the heap id, -1 = default, set by `func_8002BECC`); `.rodata`
  the `""` literal passed to the allocation assert, `_vt.12Unk_80002918`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8002BDA0` | fill both buffers with a colour | | matching | |
| `func_8002BE34` | `vfunc13`: copy front to back | vtable | matching | |
| `func_8002BE6C` | `vfunc2`: lock the back buffer | vtable | matching | |
| `func_8002BEB8` | `vfunc6`: swap | vtable | matching | |
| `func_8002BECC` | set the allocation heap | | matching | |
| `func_8002BED8` | `vfunc15`: free both buffers | vtable, dtor | matching | |
| `func_8002BF3C` | `vfunc14`: allocate and show | vtable | matching | |
| `_._12Unk_80002918`, `__12Unk_80002918` | destructor, constructor | | matching | |
