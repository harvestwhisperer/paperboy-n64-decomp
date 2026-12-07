# src/main/gdb_model_index_array_base — GdbModelIndexArrayBase, base of the index arrays

## Summary
- Purpose: `GdbModelIndexArrayBase` (Lego Racers name, tentative): an element count at 0x00 and a
  vptr; `vfunc2` (parse) is pure, `free__22GdbModelIndexArrayBase` (free) just clears the count. Its subclass is
  `GdbModelIndexArray` (`gdb_model_index_array`). Ported from paperboy-n64
  `src/gdb_model_index_array_base.cpp`.
- Data owned: `.rodata` `_vt.22GdbModelIndexArrayBase` (destructor, `__pure_virtual`,
  `free__22GdbModelIndexArrayBase`), compiler-emitted.
- Types: `include/types/gdb_model_index_array_base.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `free__22GdbModelIndexArrayBase` | virtual: count = 0 | vtable | matching | `free` (behaviour) |
| `_._22GdbModelIndexArrayBase` | destructor: calls `free__22GdbModelIndexArrayBase` | vtable | matching | |
| `__22GdbModelIndexArrayBase` | constructor | subclass ctor | matching | |
| `getCount__22GdbModelIndexArrayBase` | returns the count | | matching | |
| `isLoaded__22GdbModelIndexArrayBase` | count != 0 | | matching | |
