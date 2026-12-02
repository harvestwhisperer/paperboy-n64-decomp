# src/seg2/tu_A2470 — the headlines (Unk_800DA834)

## Summary
- Purpose: the newspaper headlines shown between days. `Unk_800DA834` (one instance,
  `D_80127950`, also `GameSubContext::unkA4`) holds up to 28 named lists read from
  `UI\headline.hdb` (`func_800DA720` → tu_4ACE0), finds a level's list by its upper-cased name,
  picks the next headline number (`func_800DA090`, through tu_A1D70's pickers), and loads the
  page from `UI\GENERAL.HLB` (general headlines, 0..80) or `UI\HEADLINE.HLB` (`func_800DA210`,
  via tu_4B090, which also gives `unk88`/`unkC4` their names).
- Strings: "NULL" (head of `.rodata`, a header's inline literal; stub), "UI", "headline.hdb"
  (literals of two `static inline` helpers defined before the first function, as the ROM has
  them before `func_800DA090`'s jump table), "GENERAL.HLB", "HEADLINE.HLB" (then linker junk:
  us "S_ATTACK", pal "LB\0HEADLINE", written with `RODATA_JUNK`).
- Data owned: `.data` `D_80127AC0` (a flag: always the general headlines; also read by
  tu_85BC0/tu_86D20).
- Types: `include/types/unk_800DA834.h` (moved out of game.h; game.h includes it).
- Versions: identical code; the junk after the last literal differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800DA090` | next headline of the named list: the list's kind, then each later kind in turn (switch fall-through); kind 0x107 sets *general | `func_800DA210` | NON_MATCHING tier 2: the ROM reloads `list->kind` (dead) after each failed pick | |
| `func_800DA210` | chooses and loads the level's headline page: during a general run (`sub->unk18`) counts up to 81 or the list's limit (`unk100`, 189), else picks; stores the page in `sub->unk5D0` | tu_86D20, tu_FF910 | matching | |
| `func_800DA3E8` | clears every entry's used flag | `GameSubContext::func_8000843C` | matching | |
| `func_800DA468` | makes an unused kind-0x102 entry with this value the next headline (`unk84`) | tu_C2F00 | matching | |
| `func_800DA580` | empty | none | matching | |
| `func_800DA588`, `func_800DA5A4` | copy names into `unkC4`/`unk88` | tu_4B090 | matching | |
| `func_800DA5C0` | random general headline 0..80 | `func_800D9B94` | matching | |
| `func_800DA618` | the list with this name | none in code | matching | |
| `func_800DA6A8` | frees every list | `GameSubContext::func_80008FA8` | matching | |
| `func_800DA720` | reads `UI\headline.hdb` | `GameSubContext::func_800090BC` | matching | |
| `func_800DA770` | adds a list (name, entry count) | tu_4ACE0 | matching | |
| `_._12Unk_800DA834`, `__12Unk_800DA834` | destructor/constructor (set/clear `D_80127950`) | tu_8EB0 | matching | |

## Reported to the coordinator
- `D_80127950` (tu_9FDA0's `.data`) is typed `Unk_800DA834*` here (L's item: done the same
  way); the free functions became methods of `Unk_800DA834`/`Unk_800DA074`, and the call sites in
  tu_8EB0, tu_4ACE0 and tu_4B090 follow.
