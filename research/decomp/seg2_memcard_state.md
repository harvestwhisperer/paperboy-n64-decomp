# src/seg2/memcard_state — game state 7: the start-up Controller Pak check (MemCardState)

## Summary
- Purpose: "MEMCARD.LDB"/".LDF"; then screen "LIC0" (licence) when
  `gPakSaveMenu->isPal__11PakSaveMenu()`, "NC00" when no controller is connected, the front end (state 1)
  when wasPakSwapped__11PakSaveMenu, state 6 unless isPakReady__11PakSaveMenu, else screen "MCB0".
- Versions: pal takes the licence screen when isPal__11PakSaveMenu returns 0 (us: non-zero).
- Types: `include/types/mem_card_state.h`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `enter__12MemCardState` | `vfunc3` | NON_MATCHING tier 2: levelName's address in a saved register |
| `update__12MemCardStatel` | `vfunc6` | matching |
| `MemCardState_Leave` | leave for state 1 (or 6, 5 as in game_state_machine) | matching |
| `draw__12MemCardState`, `exit__12MemCardState` | `vfunc5`, `vfunc4` | matching |
| `_._12MemCardState`, `__12MemCardState` | destructor, constructor | NON_MATCHING tier 1: match, wait for names |

## Reported to the coordinator
- Renames: `_vt.12MemCardState -> _vt.12MemCardState`, `__12MemCardState -> __12MemCardState`,
  `_._12MemCardState -> _._12MemCardState`.
