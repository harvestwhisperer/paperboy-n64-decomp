# src/seg2/game_state_machine — Game_RunState, one step of the game state machine

## Summary
- Purpose: called by `GameContext::mainLoop__11GameContext` in a loop. Creates the scene object
  (`SessionRunner`, kept in `sSessionRunner`); in state 7 decides the next state from the
  controllers (`osTvType`, `GameSubContext` flags); advances the state, resets the game heap
  `gSoundBankHeap`, creates the state's object (states 1, 3–7: six constructors in seg2), lets
  `GameSubContext::createHelpers__14GameSubContext` create its helpers, runs the state (`vfunc3`, the scene
  functions `begin__13SessionRunnerP14GameSubContext`/`run__13SessionRunner`/`end__13SessionRunner`), then destroys it
  (`vfunc4`, `vfunc2(3)`) and the scene object.
- Data owned: `.rodata` the switch's jump table (`jtbl_800B1B20`, compiled), pal's
  `osViSetYScale` float `0.833` (`D_pal_800B1BFC`, literal); `.bss` `sSessionRunner` (static now
  that the TU is complete).
- Types: `GameState` (the state base, `game_state`; was `Unk_800BFF50`), `SessionRunner`
  (scene object, `session_runner`), each in its own header; the states are made with `new`.
- Versions: pal tests `osTvType != 1 && != 2` (us: `!= 0`) and, after the state's start,
  sets `osViSetYScale(0.833)` on PAL TVs and `osViBlack(0)`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `Game_RunState` | one state-machine step | matching (both versions) |

## Notes
- After this object the linker left 4 junk bytes in us (`pad/seg2_800B1B3C`); in pal the
  float fills that slot. `tools/obj_fit.py --apply` gave the pad a pal address too (at the
  float), which had to be removed by hand from the row.
- The six state constructors (`__11CinemaState`, `__10LevelState`, `__12PreGameState`,
  `__13FrontEndState`, `__12MemCardState`, `__10PaperState`) and `__13SessionRunner` are called on
  `operator new` memory: constructors of `GameState` subclasses and of `SessionRunner`.
