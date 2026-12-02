# src/main/tu_177B0 — GolDisplaySurface, a surface over an external buffer

## Summary
- Purpose: `GolDisplaySurface : GolSurface` (Lego Racers name, tentative): adds a buffer pointer
  (`unk30`) and flags (`unk34`); slot 14 sets buffer, size and depth, slot 15 clears them.
- Data owned: `.rodata` `_vt.17GolDisplaySurface`. Types: `include/types/gol_surface.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80016BB0` | `vfunc15`: clears buffer and flags | vtable, dtor | matching | |
| `func_80016BBC` | `vfunc14`: sets buffer, width, height, depth | vtable | matching | |
| `_._17GolDisplaySurface`, `__17GolDisplaySurface` | destructor, constructor | | matching | |
| `func_80016C58`, `func_80016C64`, `func_80016C70` | flag bits 2 and 1, the buffer | | matching | |
