# src/main/headline_lists — loader of named lists into gHeadlineDb's table

## Summary
- Purpose: one function, called by seg2's `load__10HeadlineDb` with a path: parses a binary token
  file (`GolBinParser`) of named lists. Token 0x27 opens a counted block of `{ 0x28 list }`
  items; a bare 0x28 is one list. A list is an 8-character name, an entry count, then per entry
  a kind (0x101..0x106) and operands: a value and a key token (0x31..0x3C -> 1..11, 0); kind
  0x103 a key, a value and a byte. Lists are created in `gHeadlineDb`'s table
  (`addList__10HeadlineDbPCcUc`) and filled through `getEntry__12HeadlineListUc`.
- Strings: none. `.rodata`: three jump tables (`jtbl_80005390`, `jtbl_800053B0`,
  `jtbl_800053E0`).
- Types: new `HeadlineList` (the list, constructor `__12HeadlineList`) and `HeadlineEntry` (its
  0x14-byte entry, constructor `__13HeadlineEntry`), `include/types/headline_list.h`.
- Versions: identical.
- The bare List path jumps into the block loop's body: a `case HDB_List:` label inside the `for`. Each key is a `case` with an
  inline setter (the constants are hoisted as its arguments); in a Conditional entry each case reads the value too, so an
  unknown key reads only the operand. General (0x107) entries have no operands.
- The one function compiles to the same code at `-O2` and `-O3`; built `-O2`. The nested `do { } while (0)` around the entry's fetch give
  `list` the references that put it ahead of `i` in the allocator.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Headline_LoadLists` | loads the lists file | `load__10HeadlineDb` | matching | |

## Open questions
- What the lists are (kinds 0x101..0x106 with keys 1..11): the seg2 owner of `gHeadlineDb`
  (`ui_commands`/`headline_db`) should tell.

## Reported to the coordinator
- Declarations added to other TUs' headers: `addList__10HeadlineDbPCcUc`, `setPageName__10HeadlineDbPCc`, `setTitle__10HeadlineDbPCc`
  (`src/seg2/headline_db.h`), new `src/seg2/headline_list.h` with `getEntry__12HeadlineListUc`.
