# src/seg2/level_state — game state 5: a level (LevelState)

## Summary
- Purpose: the level being played: "MT.LDB"/".LDF", the level's background colour (level
  `unk44`) and "BG" item, `Tutorial` on the first level of a game; on exit saves the score
  into the level table (storeResults__10LevelTable, enterHighScore__10LevelTableUl, ...). Doesn't run seg3 (`vfunc1` 0).
- Versions: pal's text ends with `func_pal_800C1794` (`return 1`), which only the junk after
  pal's vtables points to (every state's pal vtable stub has a 9th `{0, f}` entry; the base's
  points into GameState_Get): probably stale code of an older build, not a real virtual.
- Types: `include/types/level_state.h`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `enter__10LevelState` | `vfunc3`: start the level | NON_MATCHING tier 2: levelName's address not kept in a register; strcpy("LV1") inlined |
| `exit__10LevelState` | `vfunc4`: save the score, exit | matching |
| `draw__10LevelState`, `update__10LevelStatel` | `vfunc5` empty, `vfunc6` | matching |
| `_._10LevelState`, `__10LevelState` | destructor, constructor | NON_MATCHING tier 1: match, wait for names |
| `isInGame__10LevelState`, `loadsLevelData__10LevelState`, `usesSeg3__10LevelState` | `vfunc8`/`vfunc7` 1, `vfunc1` 0 | matching |
| `func_pal_800C1794` | see above | asm (pal) |

## Reported to the coordinator
- Renames: `_vt.10LevelState -> _vt.10LevelState`, `__10LevelState -> __10LevelState`,
  `_._10LevelState -> _._10LevelState`.
- `gHeadlineDb` is declared `s32` in ui_commands.h but is the `HeadlineDb*` (its constructor
  stores it); the state casts. GameSubContext 0x12C (`pad12C`) is a field (a flag: rename the
  current-level name to "LV1").
