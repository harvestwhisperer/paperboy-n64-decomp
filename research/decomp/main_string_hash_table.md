# src/main/string_hash_table — StringHashTable, a string intern table

## Summary
- Purpose: `StringHashTable`, a hash table of strings (ELF hash, `bucketCount` chains of 8-byte
  entries `{str, next}`) whose strings are copied into one pool; `intern__15StringHashTablePCc` interns
  (find or add), `find__15StringHashTablePCc` finds, `internCurrent__15StringHashTablePCc` interns into `unk14`. Buckets, pool and
  entries come from heap `gStringHashTableHeapId`, which `vfunc4` (free) resets to -1. `getEntryString__15StringHashTableP21StringHashTable_Entry`
  returns an entry's string, `"\\"` for none: the table holds path names (`gol_stream`,
  `GolStream`, follows and uses `"\\"` as its separator), but nothing in the ROM refers to the
  class: its constructor, destructor and vtable are unreferenced (dead code linked in).
- Strings: `""` (`__assert`), `"\\"`.
- Data owned: `.rodata` `""`, `"\\"`, `_vt.15StringHashTable` (compiled). `.data` `gStringHashTableHeapId`
  (heap id, `-1`; asm while `getStats__15StringHashTableP21StringHashTable_Stats` is a draft).
- Types: `StringHashTable`, `StringHashTable_Entry`, `StringHashTable_Stats` in
  `include/types/util/string_hash_table.h`. The destructor is not virtual (the vtable has four
  slots, none of them the destructor).
- Versions: identical.
- Emission: all ordinary. The `""` precedes `"\\"` although its users follow
  `getEntryString__15StringHashTableP21StringHashTable_Entry`: it comes from the `static inline` entry allocator, defined at the top of the
  file (string literals are emitted when parsed).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `intern__15StringHashTablePCc` | intern | `internCurrent__15StringHashTablePCc` | matching | |
| `getStats__15StringHashTableP21StringHashTable_Stats` | statistics; steps through the first chain's entries as if they were buckets (bug) | | NON_MATCHING tier 1 | |
| `getEntryString__15StringHashTableP21StringHashTable_Entry` | entry → string or `"\\"` | | matching | |
| `addToBucket__15StringHashTablePP21StringHashTable_EntryPCc` | `vfunc2`: add at a bucket's head, copy into the pool | vtable | matching | |
| `find__15StringHashTablePCc` | find | | matching | |
| `hash__15StringHashTablePCc` | bucket index | | matching | |
| `clear__15StringHashTable` | `vfunc1`: free the entries | vtable | matching | |
| `release__15StringHashTable` | `vfunc4`: free everything | vtable, destructor | matching | |
| `allocate__15StringHashTablelUl` | `vfunc3`: allocate | vtable | matching | |
| `init__15StringHashTable` | init | constructor | matching | |
| `_._15StringHashTable`, `__15StringHashTable` | destructor, constructor | (none) | matching | |
| `setHeapId__15StringHashTablel`…`isAllocated__15StringHashTable` | heap id setter, `unk14` accessors, intern into `unk14`, allocated | | matching | |

## Compiler patterns
- A `for` loop whose body declares locals is not rotated (test stays at the top, `j` back);
  declaring them at function scope gives the ROM's rotated loop (`clear__15StringHashTable`).
- Separate early `return NULL`s for each precondition, not one nested `if`, keep the result in
  `$v0` (`find__15StringHashTablePCc`); the inline lookup returning its pointer gives the `move $v0, $s0`
  copy before the `NULL` test (`intern__15StringHashTablePCc`).
