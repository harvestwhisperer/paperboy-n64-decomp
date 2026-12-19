# src/seg2/memcard_state — game state 7: the start-up Controller Pak check (MemCardState)

## Summary
- Purpose: "MEMCARD.LDB"/".LDF"; then screen "LIC0" (licence) when
  `gPakSaveMenu->isPal__11PakSaveMenu()`, "NC00" when no controller is connected, the front end (state 1)
  when wasPakSwapped__11PakSaveMenu, state 6 unless isPakReady__11PakSaveMenu, else screen "MCB0".
- Versions: pal takes the licence screen when isPal__11PakSaveMenu returns 0 (us: non-zero).
- Types: `include/types/mem_card_state.h`.

## Functions (ROM order)
Built `-O3`, whole. Source order: constructor, destructor, `enter`, then `exit`, `draw`, `MemCardState_Leave`, `update` (the tail,
reversed).
| Function | What |
|---|---|
| `enter__12MemCardState` | makes the objects, loads the database, picks the screen or the next state |
| `update__12MemCardStatel`, `draw__12MemCardState` | the base's; empty |
| `MemCardState_Leave` | leave for state 1 (or 6, 5 as in game_state_machine) |
| `exit__12MemCardState` | deletes the objects |
| `_._12MemCardState`, `__12MemCardState` | destructor, constructor |

`enter`: as in pregame_state (`getLevelName`, the database's name in `UiLevelDb::unk6C`; the draft wrote it over the directory);
`load` is called in both arms of the test of `GameContext::unk10`; `gPakSaveMenu` is read once into a local after the controller
test; `gTrackObjManager` through an inline getter.
