# src/seg2/tutorial — Tutorial, the tutorial

## Summary
- Purpose: the tutorial the level state (level_state) runs on the first level of a game. Each of
  its 18 steps shows a text (`gTutorialTexts[step]`, "Welcome to the Tutorial..." etc.) on the
  "DUMY" object under the "TBOX" box, pausing the round on the hub's "TUDY" screen (not on
  difficulty 2, `gGameSettings->difficulty`), until the player does what it asks: steps 2..16 test bits of the
  player's `actions` word (0x254) or its control states (0x164..0x1A4); steps 0, 1, 8, 10, 17
  are timed (9, 12, 2, 2, 7 s). Closing the box plays animation 0xFA on "DUMY" (slot 44); two
  seconds later the next step opens. Step 18 is the end.
- Strings: the step texts (in `.rodata` before the TU's literals; see below), "TUDY", "DUMY",
  "TBOX".
- Data owned (all in C): `gTutorial`, `gTutorialTexts` (22 texts and a NULL; the last three are after the end step).
  `.rodata`, from 0x800B8040: an unused "NULL", the texts (the literals of a global array come first), `update`'s jump
  table, the literals; then linker junk (`pad/`).
- Types: `include/types/tutorial.h` (fields and methods; its functions were free functions
  in pass 3: level_state's calls become method calls; `_._8Tutorial`, the deleting destructor,
  keeps a free declaration until its rename).
- Structure: built `-O3` (pass 14), all 37 functions match. `update` and `draw` in place, the rest is the reversed tail.
  `update` inlines the tests written before it (`testPowerslide`..`testShortHop`) and calls those after it; `startStep`
  inlines `pauseForStep`, `endPause` `resumeRound`, the later tests `closeBox`. `addTime` has a 16-byte frame nothing
  uses (an unused local).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__8Tutoriall` | update(dt): the step's test while the round runs | level_state | matching | |
| `draw__8Tutorial` | draw: the box and the step's text | level_state (asm) | matching | |
| `testForwardFlip__8Tutoriall`..`testBundle__8Tutoriall` | the tests of steps 7..16 (actions bits, control states, the throw count) | update | matching | |
| `nextStep__8Tutorial`, `addTime__8Tutoriall` | next step; timer += dt | `runTimedStep__8Tutorialll` | matching | |
| `runTimedStep__8Tutorialll` | timed steps: after `duration`, the next step | update | matching | |
| `closeBox__8Tutorial` | closes the box | step tests | matching | |
| `endPause__8Tutorial`, `resumeRound__8Tutorial` | resume the round (hub screen off, clock on, camera, player) | scripted_object, ui_manager (asm) | matching | |
| `startStep__8Tutoriall`, `pauseForStep__8Tutorial` | start a step / pause on "TUDY" | route_map, scripted_object (asm) | matching | |
| `testPowerslide__8Tutorial`..`testAccelerate__8Tutorial` | step tests (also inlined into update) | script_cache, scripted_object (asm) | matching | |
| `release__8Tutorial`, `start__8Tutoriall` | empty; start (player, step 0) | level_state | matching | |
| `_._8Tutorial`, `__8Tutorial` | destructor, constructor | level_state | matching | `_._8Tutorial` |

## Reported to the coordinator
- Renames: `_._8Tutorial -> _._8Tutorial` (auto); then level_state's
  `_._8Tutorial(unk24, 3)` becomes `delete unk24`.
