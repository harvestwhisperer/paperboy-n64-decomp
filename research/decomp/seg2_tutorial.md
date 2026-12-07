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
- Data owned: `.data` `gTutorial` (the instance), `gTutorialTexts` (19 text pointers and a 0).
  `.rodata`: the step texts, `update__8Tutoriall`'s jump table, the literals (now compiled, scope
  `literal`), linker junk after them (new `pad/` row).
- `.rodata` cut: the step texts at 0x800B8040..0x800B8526 belong to this TU (only
  `gTutorialTexts` points at them; a global string array puts its literals at the head of the TU's
  `.rodata`), but the config cuts tutorial's `.rodata` at 0x800B8520 (`D_800B8520`, "s cool" is
  the end of the last text), so they sit in ui_caption's piece after its vtable. The cut should
  move to 0x800B8040 (a `D_800B8040` row with tu tutorial); left for the coordinator.
- Types: `include/types/tutorial.h` (fields and methods; its functions were free functions
  in pass 3: level_state's calls become method calls; `_._8Tutorial`, the deleting destructor,
  keeps a free declaration until its rename).
- Emission: the five step tests inlined into `update__8Tutoriall` (steps 2..6) are also emitted at the
  end (`testPowerslide__8Tutorial`..`testAccelerate__8Tutorial`), likewise the timer add (`addTime__8Tutoriall`); written as
  static inline helpers plus the ordinary functions. "TUDY" and "DUMY" come before the draw
  function's literals: helpers (`pauseForStep`, `closeBox`) defined after `update__8Tutoriall`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__8Tutoriall` | update(dt): the step's test while the round runs | level_state | NON_MATCHING tier 2 | |
| `draw__8Tutorial` | draw: the box and the step's text | level_state (asm) | matching | |
| `testForwardFlip__8Tutoriall`..`func_800EA73C` | the tests of steps 7..16 (actions bits, control states, the throw count) | update | matching | |
| `nextStep__8Tutorial`, `addTime__8Tutoriall` | next step; timer += dt | `runTimedStep__8Tutorialll` | matching; NON_MATCHING tier 2 | |
| `runTimedStep__8Tutorialll` | timed steps: after `duration`, the next step | update | NON_MATCHING tier 1 | |
| `closeBox__8Tutorial` | closes the box | step tests | matching | |
| `endPause__8Tutorial`, `resumeRound__8Tutorial` | resume the round (hub screen off, clock on, camera, player) | scripted_object, ui_manager (asm) | NON_MATCHING tier 1; matching | |
| `startStep__8Tutoriall`, `pauseForStep__8Tutorial` | start a step / pause on "TUDY" | route_map, scripted_object (asm) | matching | |
| `testPowerslide__8Tutorial`..`testAccelerate__8Tutorial` | step tests (also inlined into update) | script_cache, scripted_object (asm) | matching, except `testPowerslide__8Tutorial`, `testAnySpin__8Tutorial` tier 2 | |
| `release__8Tutorial`, `start__8Tutoriall` | empty; start (player, step 0) | level_state | matching | |
| `_._8Tutorial`, `__8Tutorial` | destructor, constructor | level_state | NON_MATCHING tier 1 (needs atlas name); matching | `_._8Tutorial` |

## Reported to the coordinator
- Renames: `_._8Tutorial -> _._8Tutorial` (auto); then level_state's
  `_._8Tutorial(unk24, 3)` becomes `delete unk24`.
- The `.rodata` cut above.
