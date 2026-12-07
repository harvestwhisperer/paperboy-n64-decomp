# src/seg2/tu_89A50 — game state 4: the pre-game screen (PreGameState)

## Summary
- Purpose: "PREGAME.LDB", screen "NEIG" (the neighbourhood). Every state makes the same five
  objects: the UI hub screen (`UiManager`, tu_A2C70), the state's level database reader
  (`UiLevelDb`, tu_98090), `UiCommandRegistry` (tu_9FDA0), `TextRenderer` (tu_DBE20) and the name
  table `ObjectNameTable` (tu_94390); `vfunc4` deletes them.
- Types: `include/types/pre_game_state.h`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `enter__12PreGameState` | `vfunc3` | NON_MATCHING tier 1: levelName's address kept in $s0 |
| `draw__12PreGameState`, `update__12PreGameStatel` | `vfunc5` empty, `vfunc6` the base's | matching |
| `exit__12PreGameState` | `vfunc4` | matching |
| `_._12PreGameState`, `__12PreGameState` | destructor, constructor | NON_MATCHING tier 1: match, wait for names |

## Reported to the coordinator
- Renames: `_vt.12PreGameState -> _vt.12PreGameState`, `__12PreGameState -> __12PreGameState`,
  `_._12PreGameState -> _._12PreGameState`.
