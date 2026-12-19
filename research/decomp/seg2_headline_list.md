# src/seg2/headline_list — headline lists (HeadlineList) and their entries (HeadlineEntry)

## Summary
- Purpose: the named lists of `headline.hdb` (read by headline_lists's `Headline_LoadLists`, one list per
  level, kept in headline_db's `HeadlineDb`) and the picking of the next headline from a list.
- An entry (`HeadlineEntry`, 0x14 bytes): a kind (0x101..0x107), a value (the headline's
  number), a used flag, a condition key (0..11) and an operand (`value2`, s8).
- A list (`HeadlineList`, 0x14 bytes): the entries (`new[]`), their count (u8), the kind it
  picks next (0x101 when built; headline_db moves it on), an 8-character name.
- Strings: none. Data: the three jump tables of the two pickers; the words after the last one are
  the linker's padding (us "TARG").
- Types: `include/types/headline_list.h`.
- Built `-O3`, whole: the two pickers in place, the rest is the tail in reverse source order.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `testCondition__12HeadlineListUc` | whether entry i's condition holds: kind 0x102 needs `gHeadlineDb->unk84`; the others test their key: 0 always, 1 the round summary's rating (`unk10`) at 100, 2 a medal (`unk4` set, `unk2` 3) on the operand's level (`unk1`), 3/4 difficulty 1/2, 5/6 the boy/the girl (`GameSettings::unk18`), 7/8 the summary's `unk8`/`unkC`, 9 under 50% of the subscribers served (`gRoute`), 10 difficulty 1 or 2, 11 the operand's level flagged in `GameSettings::unk20` | `pick__12HeadlineListl` | matching | |
| `pick__12HeadlineListl` | picks the first unused entry of a kind whose condition holds, marks it used, returns its value; kinds 0x105/0x106 only one time in four (random table); 0x102 only the one whose value is the headlines' unk84; 0x107: a random general headline (`randomGeneral__10HeadlineDb`) | `HeadlineDb::pickNext__10HeadlineDbPcPl` | matching | |
| `_._13HeadlineEntry`, `__13HeadlineEntry` | entry destructor (empty), constructor (kind 0x100, value2 -1) | `new[]`/`delete[]` below | matching | `_._13HeadlineEntry`, `__13HeadlineEntry` |
| `getEntry__12HeadlineListUc` | entry i | headline_lists, headline_db | matching | |
| `freeEntries__12HeadlineList` | frees the entries | `HeadlineDb::freeLists__10HeadlineDb` | matching | |
| `func_800D9FAC` | empty | none | matching | |
| `allocEntries__12HeadlineListUc` | allocates count entries | `HeadlineDb::addList__10HeadlineDbPCcUc` | matching | |
| `_._12HeadlineList`, `__12HeadlineList` | list destructor (empty), constructor | headline_db | matching | `_._12HeadlineList`, `__12HeadlineList` |

## Open questions
- `RoundSummary` (`GameSettings::unk90`) holds the last round's result: `unk1` level, `unk2` medal (3), `unk10` rating; names wait for round_results/game_settings evidence.
