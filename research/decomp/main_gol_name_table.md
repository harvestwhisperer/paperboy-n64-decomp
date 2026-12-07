# src/main/gol_name_table — GolNameTable, an 8-character name hash table

## Summary
- Purpose: `GolNameTable` (Lego Racers name, tentative): open-addressing hash table of
  `{char name[8]; void* value}` entries (`GolNameTable_Entry`); `addName` asserts on a duplicate
  (": Duplicate name encountered") or a full table, `findByName`, `findByValue`.
- Data owned: `.rodata` `D_80001E50` ("", kept as `INCLUDE_RODATA`: see below), the literal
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
| `init__12GolNameTableUl` | `vfunc2(size)`: allocate and clear `size` entries | NON_MATCHING tier 1 (same code; see below) | `init__12GolNameTableUl` (tentative, behaviour) |
| `_._12GolNameTable`, `__12GolNameTable`, `hasEntries`, `hash` | inline bodies emitted after the vtable | matching | |

## Open questions
- paperboy-n64 defines `vfunc2` `inline` in the `.cpp`; the ROM order (after `vfunc3`, before the
  other inline bodies, and its "" literal before addName's) needs exactly that. cc1pln64 never
  emits an inline method that carries an asm label, so while it is a placeholder it stays asm,
  declared `virtual inline` in the class so `vfunc3` stays the vtable's key method. A real name
  lets it compile here as paperboy-n64 wrote it (and "" become a literal).

## Reported to the coordinator
- Renames: `init__12GolNameTableUl -> init__12GolNameTableUl` (tentative, behaviour), or any real name.
