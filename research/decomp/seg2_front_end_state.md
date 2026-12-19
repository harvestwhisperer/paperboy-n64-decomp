# src/seg2/front_end_state — game state 1: the front end (FrontEndState)

## Summary
- Purpose: black background, "UI.LDB"/".LDF", `ScreenTable` (screen_table), then the screen
  GameSubContext::unk178 asks for: 1 "TOP", 2/3 "SBTY", 4 "CRED", 5 "LV1" (with the item named
  GameSubContext::unk110), 6 "LIC0", 7 "GMWM", otherwise `gPakSaveMenu->checkPakForMenu__11PakSaveMenu()`.
- Types: `include/types/front_end_state.h`. The colour setClearColor__15TrackObjManagerG9ColorRGBA takes by value is
  `TrackObjManager_Color` (has a constructor: the caller copies it to a temporary).

## Functions (ROM order)
Built `-O3`, whole. Source order: constructor, destructor, `enter`, then `exit`, `update`, `draw` (the tail, reversed).
| Function | What |
|---|---|
| `enter__13FrontEndState` | makes the objects, loads the database, shows the screen asked for |
| `draw__13FrontEndState`, `update__13FrontEndStatel` | empty; the base's |
| `exit__13FrontEndState` | deletes the objects |
| `_._13FrontEndState`, `__13FrontEndState` | destructor, constructor |

`enter`: as in memcard_state. The literals run "SBTY", "LIC0", ... but the body that shows "SBTY" stands fifth, before "CRED": cases 3 and 2
each have their own copy (first and next to last), merged into the last by cross-jumping.
