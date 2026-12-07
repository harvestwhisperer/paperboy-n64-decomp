# src/main/gol_string_table — GolStringTable, a table of UTF-16 strings loaded from a file

## Summary
- Purpose: `GolStringTable` (Lego Racers name, tentative): `load` reads a little-endian file
  (count, data size, index table, u16 data) through a local `GolFile` file object into
  buffers from heap `gGolStringTableHeapId`; lookups by index, by string (`WStr_Equals`, `gol_string`) and
  copying into a `GolString`.
- Strings: `""` (`D_800049C0`, the assert message).
- Data owned: `.rodata` `D_800049C0` (literal), `_vt.14GolStringTable`, the compiler's local
  copy of `_vt.12Unk_80000AE0` (atlas `D_800049F0`), junk (`pad/main_80004A78`);
  `.data` `gGolStringTableHeapId` (heap id, -1), then padding (`pad/main_80076634`). The TU is all C, so
  its `.data` comes from the object: `gGolStringTableHeapId` is defined in the C.
- Types: `GolStringTable` in `include/types/gol_string_table.h` (asm labels added for the
  methods paperboy-n64 named but the atlas keeps as placeholders).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__14GolStringTablePCc` | `load(path)` | vtable | matching | `load__14GolStringTablePCc` (tentative, paperboy-n64) |
| `find__14GolStringTablePUs` | `find(key)`: index of an equal string, or 0xFFFF | | matching | `find__14GolStringTablePUs` |
| `getEntry__14GolStringTableUs` | string at index | | matching | |
| `copyTo__14GolStringTableP9GolStringUs` | copies string i into a `GolString` | | matching | |
| `freeBuffers__14GolStringTable` | `freeBuffers` | vtable | matching | `freeBuffers__14GolStringTable` |
| `cleanup__14GolStringTable` | `cleanup` (frees with scalar delete) | vtable | matching | `cleanup__14GolStringTable` |
| `init__14GolStringTable` | | | matching | |
| `_._14GolStringTable`, `__14GolStringTable` | destructor, constructor | | matching | |
| `setHeapId__14GolStringTablel` | `setHeapId` (static) | | matching | `setHeapId__14GolStringTablel` |
| `getCount__14GolStringTable` | `getCount` | | matching | `getCount__14GolStringTable` |
| `findIndirect__14GolStringTablePPUs` | `findIndirect(key*)` | | matching | `findIndirect__14GolStringTablePPUs` |
| `isLoaded__14GolStringTable` | `isLoaded` | | matching | `isLoaded__14GolStringTable` |
| `func_80045F18` | the compiler's local copy of `GolFile`'s destructor | local vtable | matching | `func_80045F18` (placeholder) |

## Reported to the coordinator
- `D_800049F0` → `D_800049F0`, `func_80045F18` → `func_80045F18`: paperboy-n64's
  `Frogmouth` is not a class; these are the compiler's local copies of `GolFile`'s
  vtable and destructor (as `D_80000AE0`/`func_8000CB14` in `gol_app`). Scope set `static`.
