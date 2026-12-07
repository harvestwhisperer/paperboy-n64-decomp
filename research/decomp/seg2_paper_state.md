# src/seg2/paper_state — game state 3: the paper screen (PaperState)

## Summary
- Purpose: "PAPER.LDB", then `LEVELS\<name>.LDB` (the level name in `HeadlineDb::unkC4`)
  loaded into `Unk_800CEBB4` (world_level_db) with "STBASIC"; screen "SPNP".
- Types: `include/types/paper_state.h`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `enter__10PaperState` | `vfunc3` | NON_MATCHING tier 2: one more saved register; gTrackObjManager loaded early |
| `draw__10PaperState`, `update__10PaperStatel` | `vfunc5`, `vfunc6` | matching |
| `exit__10PaperState` | `vfunc4` | matching |
| `_._10PaperState`, `__10PaperState` | destructor, constructor | NON_MATCHING tier 1: match, wait for names |

## Reported to the coordinator
- Renames: `_vt.10PaperState -> _vt.10PaperState`, `__10PaperState -> __10PaperState`,
  `_._10PaperState -> _._10PaperState`.
