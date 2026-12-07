# src/seg2/headline_db — the headlines (HeadlineDb)

## Summary
- Purpose: the newspaper headlines shown between days. `HeadlineDb` (one instance,
  `gHeadlineDb`, also `GameSubContext::unkA4`) holds up to 28 named lists read from
  `UI\headline.hdb` (`load__10HeadlineDb` → headline_lists), finds a level's list by its upper-cased name,
  picks the next headline number (`pickNext__10HeadlineDbPcPl`, through headline_list's pickers), and loads the
  page from `UI\GENERAL.HLB` (general headlines, 0..80) or `UI\HEADLINE.HLB` (`loadPage__10HeadlineDb`,
  via headline_page, which also gives `unk88`/`unkC4` their names).
- Strings: "NULL" (head of `.rodata`, a header's inline literal; stub), "UI", "headline.hdb"
  (literals of two `static inline` helpers defined before the first function, as the ROM has
  them before `pickNext__10HeadlineDbPcPl`'s jump table), "GENERAL.HLB", "HEADLINE.HLB" (then linker junk:
  us "S_ATTACK", pal "LB\0HEADLINE", written with `RODATA_JUNK`).
- Data owned: `.data` `gGeneralHeadlinesOnly` (a flag: always the general headlines; also read by
  game_session_frame/tu_86D20).
- Types: `include/types/headline_db.h` (moved out of game.h; game.h includes it).
- Versions: identical code; the junk after the last literal differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `pickNext__10HeadlineDbPcPl` | next headline of the named list: the list's kind, then each later kind in turn (switch fall-through); kind 0x107 sets *general | `loadPage__10HeadlineDb` | NON_MATCHING tier 2: the ROM reloads `list->kind` (dead) after each failed pick | |
| `loadPage__10HeadlineDb` | chooses and loads the level's headline page: during a general run (`sub->unk18`) counts up to 81 or the list's limit (`unk100`, 189), else picks; stores the page in `sub->unk5D0` | game_session, level_sign | matching | |
| `resetUsed__10HeadlineDb` | clears every entry's used flag | `GameSubContext::resetProgress__14GameSubContext` | matching | |
| `queueSpecial__10HeadlineDbl` | makes an unused kind-0x102 entry with this value the next headline (`unk84`) | scripted_object | matching | |
| `func_800DA580` | empty | none | matching | |
| `setPageName__10HeadlineDbPCc`, `setTitle__10HeadlineDbPCc` | copy names into `unkC4`/`unk88` | headline_page | matching | |
| `randomGeneral__10HeadlineDb` | random general headline 0..80 | `pick__12HeadlineListl` | matching | |
| `findList__10HeadlineDbPc` | the list with this name | none in code | matching | |
| `freeLists__10HeadlineDb` | frees every list | `GameSubContext::destroy__14GameSubContext` | matching | |
| `load__10HeadlineDb` | reads `UI\headline.hdb` | `GameSubContext::createHelpers__14GameSubContext` | matching | |
| `addList__10HeadlineDbPCcUc` | adds a list (name, entry count) | headline_lists | matching | |
| `_._10HeadlineDb`, `__10HeadlineDb` | destructor/constructor (set/clear `gHeadlineDb`) | game_sub_context | matching | |

## Reported to the coordinator
- `gHeadlineDb` (ui_commands's `.data`) is typed `HeadlineDb*` here (L's item: done the same
  way); the free functions became methods of `HeadlineDb`/`HeadlineList`, and the call sites in
  game_sub_context, headline_lists and headline_page follow.
