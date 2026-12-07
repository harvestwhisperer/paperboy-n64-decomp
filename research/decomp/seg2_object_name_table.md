# src/seg2/object_name_table — ObjectNameTable, the name table

## Summary
- Purpose: `ObjectNameTable` (0xC bytes): (hash, value) pairs kept sorted by hash in a growable
  array of pointers (capacity 200, then +20), found by bisection. A name's hash is its bytes,
  last first, shifted in 8 bits at a time (so names of four characters or fewer are exact).
  Built with ("NULL", 0) by six game states (cinema_state, level_state, pregame_state, front_end_state, memcard_state,
  paper_state), which also delete it; `find__15ObjectNameTablePCc` (value by name) is called all over seg3
  (ui_scroll_list, ui_level_intro, ui_round_results); ui_manager inserts.
- Strings: `"NULL"`.
- Data owned: `.rodata` `D_800B47F0` (`"NULL"`, scope `literal`; its word's tail is junk,
  `RODATA_JUNK` per version; then `pad/seg2_800B47F8`); `.data` `gObjectNameTable`, `gObjectNameTableAlt`
  (both the instance; then `pad/seg2_80127318`).
- Types: `include/types/object_name_table.h` (`#pragma interface`, this TU its implementation): the
  constructor, destructor, hash (`hash__15ObjectNameTablePCc`) and grow (`grow__15ObjectNameTable`) are inline, inlined
  where used and emitted at the end in reverse order. `insertSorted__15ObjectNameTablePP20ObjectNameTable_PairP20ObjectNameTable_Pairl` (insert into a sorted
  array) is emitted in place yet also inlined into the two inserts before it: the TU has its
  body twice (a static inline helper and the member).
- Versions: only the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `add__15ObjectNameTablePCcP10GameObject` | insert (name, value) | ctor, ui_manager | matching | |
| `addHash__15ObjectNameTablelP10GameObject` | insert (hash, value) | none | matching | |
| `insertSorted__15ObjectNameTablePP20ObjectNameTable_PairP20ObjectNameTable_Pairl` | static: insert a pair into a sorted array of n | inlined only | matching | |
| `findPair__15ObjectNameTablePCc` | find by name | none | matching | |
| `findPairByHash__15ObjectNameTablel` | find by hash | here | matching | |
| `find__15ObjectNameTablePCc` | value by name | seg3 (many) | matching | |
| `findByHash__15ObjectNameTablel` | value by hash | none | matching | |
| `grow__15ObjectNameTable` | grow by 20 | inlined | matching | |
| `hash__15ObjectNameTablePCc` | hash of a name | inlined | matching | |
| `_._15ObjectNameTable` | destructor | game states | matching (alias) | `_._15ObjectNameTable` |
| `__15ObjectNameTable` | constructor (asm label) | game states | matching | `__15ObjectNameTable` |

## Open questions
- A missing name returns the last pair the bisection looked at, not NULL.

## Reported to the coordinator
- Renames: `_._15ObjectNameTable _._15ObjectNameTable` (then drop the `.set` alias).
