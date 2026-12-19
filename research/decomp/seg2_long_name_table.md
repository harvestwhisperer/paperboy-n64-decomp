# src/seg2/long_name_table — LongNameTable, seg2's 12-character name table

## Summary
- Purpose: `LongNameTable`, main's `GolNameTable` (gol_name_table) again with 12-character names
  (16-byte entries) and the capacity rounded up to the next of 16 primes: open addressing,
  ": Duplicate name encountered" / full-table asserts, find by name, find by value. Base of the
  tables in track_obj_manager (constructor `__15TrackObjManager`, 15 readers add and find names), ui_manager,
  object_table and game_object_manager.
- Strings: ": Duplicate name encountered".
- Data owned: `.rodata` `D_800B4880` (`""`, the asserts' message; an unused inline function's literal here), `D_800B4884` (literal), the vtable
  `_vt.13LongNameTable` (`_vt.13LongNameTable`, key function `vfunc2`), `sPrimeCapacities` (the primes, a
  static const array after the vtable), then junk (`pad/seg2_800B4908`).
- Types: `include/types/long_name_table.h` (`#pragma interface`; this TU its implementation): the
  hash, `hasEntries`, constructor and destructor are inline, emitted after the vtable in
  reverse order.
- Probably built `-O3` like `gol_name_table`: with `init`, `clear`, `addName` first in the source and no inline keyword the `.rodata` is the
  ROM's without a helper, but `addName` counts 89 to 91 RTL instructions (486 wordings tried) and the tail takes at most 88.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `findByValue__13LongNameTablePvPc` | find by value (copies the name out) | none | matching | `findByValue` (tentative: gol_name_table) |
| `findByName__13LongNameTablePCc` | find by name | track_obj_manager, game_object_manager | matching | `findByName` (tentative) |
| `addName__13LongNameTablePCcPv` | add a name | track_obj_manager, game_object_manager | matching | `addName` (tentative) |
| `clear__13LongNameTable` | `vfunc3`: free the entries | vtables | matching | |
| `init__13LongNameTableUl` | `vfunc2(size)`: allocate a prime capacity >= size and clear | vtables, game_object_manager | matching | `init` (tentative) |
| `_._13LongNameTable` | destructor | track_obj_manager, object_table | matching (alias) | `_._13LongNameTable` |
| `__13LongNameTable` | constructor (asm label) | track_obj_manager, object_table | matching | `__13LongNameTable` |
| `hasEntries__13LongNameTable` | has entries | inlined | matching | |
| `hash__13LongNameTablePCc` | hash | inlined | matching | |

## Reported to the coordinator
- Renames: `_._13LongNameTable _._13LongNameTable`, `_vt.13LongNameTable _vt.13LongNameTable` (then drop the
  `.set` aliases); the method names above if GolNameTable's are confirmed.
