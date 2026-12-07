# src/main/game_close_archives — closes the app's archives and returns to GAMEDATA

## Summary
- Purpose: one free function, called by `game_state_machine` (seg2 game start) with an unused argument:
  closes every archive of the app (`gGameContextPtr->unk48`, an `N64App`), then
  `GolStream::setCurrentDir("GAMEDATA")`. Both are inlined: `GolApp::closeArchives__6GolApp`'s loop
  and `setCurrentDir` (whose NULL test stays, the inlining being at RTL level).
- Strings: `"GAMEDATA"` (`D_80000670`, still asm while the function is a draft).
- Data owned: none.
- Types: none.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Game_CloseArchives` | closes the archives, `setCurrentDir("GAMEDATA")` | `Game_RunState` | NON_MATCHING tier 2 | |

## Open questions
- The inlined loop keeps its test at the top (`j` back, induction variables reduced). A `for`
  or `while` in an inline helper rotates; a `goto` loop keeps the shape but loses the strength
  reduction. `GolApp::closeArchives__6GolApp` can't be declared `inline` while it has an asm label.
