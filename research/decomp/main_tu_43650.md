# src/main/tu_43650 — Unk_80004668, a string intern table

## Summary
- Purpose: `Unk_80004668`, a hash table of strings (ELF hash, `bucketCount` chains of 8-byte
  entries `{str, next}`) whose strings are copied into one pool; `func_80042A50` interns
  (find or add), `func_80042D68` finds, `func_80043188` interns into `unk14`. Buckets, pool and
  entries come from heap `D_80076380`, which `vfunc4` (free) resets to -1. `func_80042C90`
  returns an entry's string, `"\\"` for none: the table holds path names (`tu_43DD0`,
  `GolStream`, follows and uses `"\\"` as its separator), but nothing in the ROM refers to the
  class: its constructor, destructor and vtable are unreferenced (dead code linked in).
- Strings: `""` (`__assert`), `"\\"`.
- Data owned: `.rodata` `""`, `"\\"`, `_vt.12Unk_80004668` (compiled). `.data` `D_80076380`
  (heap id, `-1`; asm while `func_80042BB8` is a draft).
- Types: `Unk_80004668`, `Unk_80004668_Entry`, `Unk_80004668_Stats` in
  `include/types/util/unk_80004668.h`. The destructor is not virtual (the vtable has four
  slots, none of them the destructor).
- Versions: identical.
- Emission: all ordinary. The `""` precedes `"\\"` although its users follow
  `func_80042C90`: it comes from the `static inline` entry allocator, defined at the top of the
  file (string literals are emitted when parsed).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80042A50` | intern | `func_80043188` | matching | |
| `func_80042BB8` | statistics; steps through the first chain's entries as if they were buckets (bug) | | NON_MATCHING tier 1 | |
| `func_80042C90` | entry → string or `"\\"` | | matching | |
| `func_80042CAC` | `vfunc2`: add at a bucket's head, copy into the pool | vtable | matching | |
| `func_80042D68` | find | | matching | |
| `func_80042E3C` | bucket index | | matching | |
| `func_80042E9C` | `vfunc1`: free the entries | vtable | matching | |
| `func_80042F30` | `vfunc4`: free everything | vtable, destructor | matching | |
| `func_80042FCC` | `vfunc3`: allocate | vtable | matching | |
| `func_800430C8` | init | constructor | matching | |
| `_._12Unk_80004668`, `__12Unk_80004668` | destructor, constructor | (none) | matching | |
| `func_80043174`…`func_800431BC` | heap id setter, `unk14` accessors, intern into `unk14`, allocated | | matching | |

## Compiler patterns
- A `for` loop whose body declares locals is not rotated (test stays at the top, `j` back);
  declaring them at function scope gives the ROM's rotated loop (`func_80042E9C`).
- Separate early `return NULL`s for each precondition, not one nested `if`, keep the result in
  `$v0` (`func_80042D68`); the inline lookup returning its pointer gives the `move $v0, $s0`
  copy before the `NULL` test (`func_80042A50`).
