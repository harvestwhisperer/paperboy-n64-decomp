# src/main/tu_465A0 — GolStringTable, a table of UTF-16 strings loaded from a file

## Summary
- Purpose: `GolStringTable` (Lego Racers name, tentative): `load` reads a little-endian file
  (count, data size, index table, u16 data) through a local `Unk_80000AE0` file object into
  buffers from heap `D_80076630`; lookups by index, by string (`func_8001091C`, `tu_10CC0`) and
  copying into a `GolString`.
- Strings: `""` (`D_800049C0`, the assert message).
- Data owned: `.rodata` `D_800049C0` (literal), `_vt.14GolStringTable`, the compiler's local
  copy of `_vt.12Unk_80000AE0` (atlas `_vt.12Unk_800049F0`), junk (`pad/main_80004A78`);
  `.data` `D_80076630` (heap id, -1), then padding (`pad/main_80076634`). The TU is all C, so
  its `.data` comes from the object: `D_80076630` is defined in the C.
- Types: `GolStringTable` in `include/types/gol_string_table.h` (asm labels added for the
  methods paperboy-n64 named but the atlas keeps as placeholders).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800459A0` | `load(path)` | vtable | matching | `load__14GolStringTablePCc` (tentative, paperboy-n64) |
| `func_80045C18` | `find(key)`: index of an equal string, or 0xFFFF | | matching | `find__14GolStringTablePUs` |
| `getEntry__14GolStringTableUs` | string at index | | matching | |
| `copyTo__14GolStringTableP9GolStringUs` | copies string i into a `GolString` | | matching | |
| `func_80045D3C` | `freeBuffers` | vtable | matching | `freeBuffers__14GolStringTable` |
| `func_80045D8C` | `cleanup` (frees with scalar delete) | vtable | matching | `cleanup__14GolStringTable` |
| `init__14GolStringTable` | | | matching | |
| `_._14GolStringTable`, `__14GolStringTable` | destructor, constructor | | matching | |
| `func_80045ED0` | `setHeapId` (static) | | matching | `setHeapId__14GolStringTablel` |
| `func_80045EDC` | `getCount` | | matching | `getCount__14GolStringTable` |
| `func_80045EE8` | `findIndirect(key*)` | | matching | `findIndirect__14GolStringTablePPUs` |
| `func_80045F0C` | `isLoaded` | | matching | `isLoaded__14GolStringTable` |
| `_._12Unk_800049F0` | the compiler's local copy of `Unk_80000AE0`'s destructor | local vtable | matching | `func_80045F18` (placeholder) |

## Reported to the coordinator
- `_vt.12Unk_800049F0` → `D_800049F0`, `_._12Unk_800049F0` → `func_80045F18`: paperboy-n64's
  `Frogmouth` is not a class; these are the compiler's local copies of `Unk_80000AE0`'s
  vtable and destructor (as `D_80000AE0`/`func_8000CB14` in `tu_D2C0`). Scope set `static`.
