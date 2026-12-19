# src/seg2/level_state — game state 5: a level (LevelState)

## Summary
- Purpose: the level being played: "MT.LDB"/".LDF", the level's background colour (level
  `unk44`) and "BG" item, `Tutorial` on the first level of a game; on exit saves the score
  into the level table (storeResults__10LevelTable, enterHighScore__10LevelTableUl, ...). Doesn't run seg3 (`vfunc1` 0).
- Versions: pal's text is followed by a stale `return 1` (in `pad/seg2_800C1664`, 8 bytes longer in pal), which only the junk after
  pal's vtables points to (every state's pal vtable stub has a 9th `{0, f}` entry; the base's
  points into GameState_Get): probably stale code of an older build, not a real virtual.
- Types: `include/types/level_state.h`.

## Functions (ROM order)
Built `-O3`, whole. Source order: `usesSeg3`, `loadsLevelData`, `isInGame`, constructor, destructor, `enter`, then `update`, `draw`,
`exit` (the tail, reversed; the three constants may stand anywhere the tail gives this order).
| Function | What |
|---|---|
| `enter__10LevelState` | starts the level |
| `exit__10LevelState` | saves the score, deletes the objects |
| `draw__10LevelState`, `update__10LevelStatel` | empty; the base's and the tutorial's |
| `_._10LevelState`, `__10LevelState` | destructor, constructor |
| `isInGame__10LevelState`, `loadsLevelData__10LevelState`, `usesSeg3__10LevelState` | 1, 1, 0 |

`enter`: as in memcard_state; `strcpy(sub->unk110, "LV1")` is a call, so the string comes through an inline setter; `gRouteMap` is a
local read before `level->kind` and the level index.
