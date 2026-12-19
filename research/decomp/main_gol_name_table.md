# src/main/gol_name_table — GolNameTable, an 8-character name hash table

## Summary
- Purpose: `GolNameTable` (Lego Racers name, tentative): open-addressing hash table of
  `{char name[8]; void* value}` entries (`GolNameTable_Entry`); `addName` asserts on a duplicate
  (": Duplicate name encountered") or a full table, `findByName`, `findByValue`.
- Data owned: `.rodata` the literals `""` and
  ": Duplicate name encountered" (`D_80001E54`), `_vt.12GolNameTable` (3 virtuals: destructor,
  `init__12GolNameTableUl` alloc, `clear__12GolNameTable` free); then junk (`pad/main_80001E98`, a stale vtable
  entry that the headers had taken for a fourth virtual). `.data` `gNameTableHeapId`: the heap id for
  the allocation (`-1`), set by `setHeapId__12GolNameTablel`.
- Types: `GolNameTable`, `GolNameTable_Entry` in `include/types/gol_name_table.h`.
- Ported from paperboy-n64 `src/gol_name_table.cpp`. Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `addName__12GolNameTablePCcPv` | insert | matching | |
| `setHeapId__12GolNameTablel` | static: set the heap id | matching | |
| `findByValue__12GolNameTablePvPc` / `findByName__12GolNameTablePCc` | lookups | matching | |
| `clear__12GolNameTable` | `vfunc3`: free the entries | matching | |
| `init__12GolNameTableUl` | `vfunc2(size)`: allocate and clear `size` entries | matching | |
| `_._12GolNameTable`, `__12GolNameTable`, `hasEntries`, `hash` | inline bodies emitted after the vtable | matching | |

## Emission
- Built `-O3` (`O3_SRCS`): only `addName__12GolNameTablePCcPv` is over the inlining limit; the rest follows in reverse source order,
  after the vtable. `init__12GolNameTableUl` is parsed before `addName__12GolNameTablePCcPv`, so `""` comes first. (paperboy-n64 gets the same order
  with `inline` on the last bodies.)
