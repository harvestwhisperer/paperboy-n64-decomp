# src/seg2/screen_table — the front end's screen-name table

## Summary
- Purpose: `ScreenTable`, a 4-byte singleton the front-end state (`front_end_state`,
  `FrontEndState::unk24`) makes: its constructor zeroes the count and publishes itself in
  `gScreenTable`, the destructor clears that pointer. `countScreens__11ScreenTable` counts the screen table
  (`gScreenEntries` -> `gScreenTableEntries`: `{id, name}` pairs ending with id 0x39), `getScreenName__11ScreenTablel(id)`
  returns a screen's four-letter name (or NULL). `release__11ScreenTable`/`init__11ScreenTable` are empty
  (called before deletion and after construction).
- Strings: `D_800B6DA0`, the screen names the table points at ("NCE0", "TOP", "TT1", "GMWM",
  "AA00", ... "EL00"); kept as an `INCLUDE_RODATA` stub because only the `.data` table uses them.
- Data owned: `.rodata` `D_800B6DA0`; `.data` `gScreenTable` (the instance), `gScreenEntries` (the
  table pointer and two zero words). The table itself, `gScreenTableEntries`, belongs here too (its
  entries point at this TU's strings) but its atlas `tu` is blank, so it sits in `route_map`'s
  `.data` piece (reported).
- Types: `include/types/screen_table.h` (`ScreenTable`, `ScreenTable_Entry`).
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `release__11ScreenTable` | empty | `FrontEndState::vfunc4` | matching | |
| `init__11ScreenTable` | empty | `FrontEndState::vfunc3` | matching | |
| `countScreens__11ScreenTable` | count the screen table | none in C yet | matching | |
| `getScreenName__11ScreenTablel` | screen name by id | `showScreenById__9UiManagerl` (ui_manager) | matching | |
| `_._11ScreenTable` | deleting destructor: clears `gScreenTable` | `FrontEndState::vfunc4` | matching (alias keeps the atlas name) | `_._11ScreenTable` |
| `__11ScreenTable` | constructor | `FrontEndState::vfunc3` | matching (asm label) | `__11ScreenTable` |

## Reported to the coordinator
- Renames: `_._11ScreenTable _._11ScreenTable` (auto; the deleting destructor, then delete the
  `.set` alias in `screen_table.cpp`), `__11ScreenTable __11ScreenTable` (auto; constructor).
- `gScreenTableEntries`: atlas `tu` -> `src/seg2/screen_table` (then `tools/sect_split.py`).
- `front_end_state.cpp`: the calls `init__11ScreenTable(unk24)`, `release__11ScreenTable(unk24)` and
  `_._11ScreenTable(unk24, 3)` became `unk24->init__11ScreenTable()`, `unk24->release__11ScreenTable()` and
  `delete unk24` (same code).
