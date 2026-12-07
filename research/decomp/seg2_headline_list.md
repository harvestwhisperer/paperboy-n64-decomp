# src/seg2/headline_list — headline lists (HeadlineList) and their entries (HeadlineEntry)

## Summary
- Purpose: the named lists of `headline.hdb` (read by headline_lists's `Headline_LoadLists`, one list per
  level, kept in headline_db's `HeadlineDb`) and the picking of the next headline from a list.
- An entry (`HeadlineEntry`, 0x14 bytes): a kind (0x101..0x107), a value (the headline's
  number), a used flag, a condition key (0..11) and an operand (`value2`, s8).
- A list (`HeadlineList`, 0x14 bytes): the entries (`new[]`), their count (u8), the kind it
  picks next (0x101 when built; headline_db moves it on), an 8-character name.
- Strings: none. Data: the three jump tables of the two pickers; `D_800B612C` (us only) is a
  junk word ("TARG") after the last one.
- Types: `include/types/headline_list.h`.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `testCondition__12HeadlineListUc` | whether entry i's condition holds: key 0 always; 1..11 test the save/progress object `gGameSettings` (+4 mode 1/2, +0x18, +0x20[] per-item flags, a block at +0x90) and the headlines' unk84 (kind 0x102); key 9 asks `gRoute` (`updateStats__5Route`, then its +0xB14 < 50) | `pick__12HeadlineListl` | asm: needs fields of `gGameSettings`'s class (L's `GameSettings`), see below | |
| `pick__12HeadlineListl` | picks the first unused entry of a kind whose condition holds, marks it used, returns its value; kinds 0x105/0x106 only one time in four (random table); 0x102 only the one whose value is the headlines' unk84; 0x107: a random general headline (`randomGeneral__10HeadlineDb`) | `HeadlineDb::pickNext__10HeadlineDbPcPl` | NON_MATCHING tier 2: the constant 1 of the stores is not kept in a saved register | |
| `_._13HeadlineEntry`, `__13HeadlineEntry` | entry destructor (empty), constructor (kind 0x100, value2 -1) | `new[]`/`delete[]` below | NON_MATCHING tier 1: match, need their atlas names | `_._13HeadlineEntry`, `__13HeadlineEntry` |
| `getEntry__12HeadlineListUc` | entry i | headline_lists, headline_db | matching | |
| `freeEntries__12HeadlineList` | frees the entries | `HeadlineDb::freeLists__10HeadlineDb` | matching | |
| `func_800D9FAC` | empty | none | matching | |
| `allocEntries__12HeadlineListUc` | allocates count entries | `HeadlineDb::addList__10HeadlineDbPCcUc` | matching | |
| `_._12HeadlineList`, `__12HeadlineList` | list destructor (empty), constructor | headline_db | NON_MATCHING tier 1: match, need their atlas names | `_._12HeadlineList`, `__12HeadlineList` |

## Open questions
- The fields of `gGameSettings` that `testCondition__12HeadlineListUc` reads: +0x04 (s32, 1 or 2), +0x18 (s32, 0/1),
  +0x20 (u32 per item, indexed by the u8 at +0x91), and a block at +0x90: +0x91 (u8, compared
  with `value2`), +0x92 (u8, == 3), +0x94 (s32), +0x98 (s32), +0x9C (s32), +0xA0 (u8, == 100).
  The class is L's (`Unk_801274A0`, merged into `GameSettings` this pass).

## Reported to the coordinator
- Renames: `_._13HeadlineEntry -> _._13HeadlineEntry`, `__13HeadlineEntry -> __13HeadlineEntry`,
  `_._12HeadlineList -> _._12HeadlineList`, `__12HeadlineList -> __12HeadlineList` (auto; the
  compiler's names). Then the four drafts become plain C++ and the `.set` aliases go.
- Fields of `gGameSettings`'s class needed by `testCondition__12HeadlineListUc` (above).
