# src/seg2/front_end_state — game state 1: the front end (FrontEndState)

## Summary
- Purpose: black background, "UI.LDB"/".LDF", `ScreenTable` (screen_table), then the screen
  GameSubContext::unk178 asks for: 1 "TOP", 2/3 "SBTY", 4 "CRED", 5 "LV1" (with the item named
  GameSubContext::unk110), 6 "LIC0", 7 "GMWM", otherwise `gPakSaveMenu->checkPakForMenu__11PakSaveMenu()`.
- Types: `include/types/front_end_state.h`. The colour setClearColor__15TrackObjManagerG9ColorRGBA takes by value is
  `TrackObjManager_Color` (has a constructor: the caller copies it to a temporary).
- Data: "UI" (`D_800B1D70`) is a stub while vfunc3 is asm; an `.align 3` before the vtable
  stub stands for the padding the compiler puts before a vtable.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `enter__13FrontEndState` | `vfunc3` | NON_MATCHING tier 2: levelName's address in a saved register, ldb reloaded |
| `draw__13FrontEndState`, `update__13FrontEndStatel` | `vfunc5`, `vfunc6` | matching |
| `exit__13FrontEndState` | `vfunc4` | matching |
| `_._13FrontEndState`, `__13FrontEndState` | destructor, constructor | NON_MATCHING tier 1: match, wait for names |

## Reported to the coordinator
- Renames: `_vt.13FrontEndState -> _vt.13FrontEndState`, `__13FrontEndState -> __13FrontEndState`,
  `_._13FrontEndState -> _._13FrontEndState`.
