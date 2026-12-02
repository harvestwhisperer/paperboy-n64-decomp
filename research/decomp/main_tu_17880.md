# src/main/tu_17880 — GdbModelIndexArrayBase, base of the index arrays

## Summary
- Purpose: `GdbModelIndexArrayBase` (Lego Racers name, tentative): an element count at 0x00 and a
  vptr; `vfunc2` (parse) is pure, `func_80016C80` (free) just clears the count. Its subclass is
  `GdbModelIndexArray` (`tu_28F80`). Ported from paperboy-n64
  `src/gdb_model_index_array_base.cpp`.
- Data owned: `.rodata` `_vt.22GdbModelIndexArrayBase` (destructor, `__pure_virtual`,
  `func_80016C80`), compiler-emitted.
- Types: `include/types/gdb_model_index_array_base.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80016C80` | virtual: count = 0 | vtable | matching | `free` (behaviour) |
| `_._22GdbModelIndexArrayBase` | destructor: calls `func_80016C80` | vtable | matching | |
| `__22GdbModelIndexArrayBase` | constructor | subclass ctor | matching | |
| `func_80016CF0` | returns the count | | matching | |
| `func_80016CFC` | count != 0 | | matching | |
