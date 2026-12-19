# src/seg2/paper_state — game state 3: the paper screen (PaperState)

## Summary
- Purpose: "PAPER.LDB", then `LEVELS\<name>.LDB` (the level name in `HeadlineDb::unkC4`)
  loaded into `WorldLevelDb` with "STBASIC"; screen "SPNP".
- Types: `include/types/paper_state.h`.

## Functions (ROM order)
Built `-O3`, whole. Source order: constructor, destructor, `enter`, then `exit`, `update`, `draw` (the tail, reversed).
| Function | What |
|---|---|
| `enter__10PaperState` | makes the objects, loads the databases and the effects, shows the screen |
| `draw__10PaperState`, `update__10PaperStatel` | empty; the base's |
| `exit__10PaperState` | deletes the objects |
| `_._10PaperState`, `__10PaperState` | destructor, constructor |

`enter`: as in pregame_state (`getLevelName`, the database's name in `UiLevelDb::unk6C`); `gTrackObjManager` is read through
an inline getter (loaded after the colour's bytes are packed).
