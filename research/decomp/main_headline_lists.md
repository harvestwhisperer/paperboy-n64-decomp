# src/main/headline_lists — loader of named lists into gHeadlineDb's table

## Summary
- Purpose: one function, called by seg2's `load__10HeadlineDb` with a path: parses a binary token
  file (`GolBinParser`) of named lists. Token 0x27 opens a counted block of `{ 0x28 list }`
  items; a bare 0x28 is one list. A list is an 8-character name, an entry count, then per entry
  a kind (0x101..0x106) and operands: a value and a key token (0x31..0x3C -> 1..11, 0); kind
  0x103 a key, a value and a byte. Lists are created in `gHeadlineDb`'s table
  (`addList__10HeadlineDbPCcUc`) and filled through `getEntry__12HeadlineListUc`.
- Strings: none. `.rodata`: three jump tables (`jtbl_80005390`, `jtbl_800053B0`,
  `jtbl_800053E0`), still asm.
- Types: new `HeadlineList` (the list, constructor `__12HeadlineList`) and `HeadlineEntry` (its
  0x14-byte entry, constructor `__13HeadlineEntry`), `include/types/headline_list.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Headline_LoadLists` | loads the lists file | `load__10HeadlineDb` | NON_MATCHING tier 3 | |

## Open questions
- The bare 0x28 path jumps into the block loop's body (it shares the list code and the
  `}` checks), written as a `case 0x28:` label inside the `for`. The key switches are written
  as a mapping; the ROM has two jump tables (the second also takes 0x3B).
- What the lists are (kinds 0x101..0x106 with keys 1..11): the seg2 owner of `gHeadlineDb`
  (`ui_commands`/`headline_db`) should tell.

## Reported to the coordinator
- Declarations added to other TUs' headers: `addList__10HeadlineDbPCcUc`, `setPageName__10HeadlineDbPCc`, `setTitle__10HeadlineDbPCc`
  (`src/seg2/headline_db.h`), new `src/seg2/headline_list.h` with `getEntry__12HeadlineListUc`.
