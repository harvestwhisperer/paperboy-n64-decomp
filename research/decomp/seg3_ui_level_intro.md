# src/seg3/ui_level_intro — UiLevelIntro, the level intro

## Summary
- Purpose: a UI element (`UiElement` plus 0x40 bytes; 0x1C4, made by the screen manager's
  `makeLevelIntro__9UiManagerP12ObjectRecord`) that draws a level's intro: the goal text of the level (gLevelGoalTexts, indexed by
  `GameSubContext::unkE4`), the gold/silver/bronze targets of the level table's entry
  (`LevelInfo::unk30/34/38`) in the level's unit ("SECONDS" for levels 2, 4, 20, 24,
  "FIREFLIES" 6, "POINTS" 8, 13, "BRAINS" 10, "FROGS" 15, "ANIMALS" 17, "ZOMBIES" 22, "ALIENS"
  26; none otherwise), "%VABT:GO", the "BY" character stopped (`speed = 0`), the "NEOV" element's
  caption (the level's `unk0` text), and, for levels of kind 0, the route map with the houses
  still to hit ("HIT %d" drawn by the "MBOX" object) or "LEVEL COMPLETE! PLAY FOR HIGH SCORES!".
  Gaining the focus (slot 60) keeps some of the round's state (GameSubContext 0x188..0x1AF, the
  map's 0x648) and shows the map (`unk44 = 1`, `countShownHouses__8RouteMap`); action 0 (slot 62) hides it
  and sets gLevelIntroStartRequest, after which the next draw sets `started` (read by `isStarted__12UiLevelIntro`).
- Strings: the 28 goal texts ("RACE TIME!%C\t FINISH WITH TIME%C\t ON THE CLOCK.", "Collect
  fireflies!", "The evil Dr. Tesla%C\t created a monster!...", "AHHHH!!! ZOMBIES!!!%C\t whack
  them!", "The Aliens have%C\t kidnapped %P!...") with "NULL" and "" at the head of `.rodata`;
  the draw's strings above.
- Data owned: `.rodata` `sLevelGoalStrings` (the goal texts; gLevelGoalTexts's words point into it as raw
  numbers, not relocations: a shifted build breaks them), the functions' literals, the vtable
  `_vt.12UiLevelIntro` (76 slots, `INCLUDE_RODATA`). `.data` `gLevelIntroStartRequest` (the "started" request),
  `gLevelGoalTexts` (28 text pointers, then a 0 word and two words of junk code).
- Types: `include/types/ui_level_intro.h` (`UiLevelIntro_Pair` for the map's two words).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `render__12UiLevelIntro` | slot 27: draws the intro | vtable | NON_MATCHING tier 1: s3/s4 swapped | |
| `drawHousesToHit__12UiLevelIntroP9LevelInfo` | the map's houses to hit, or LEVEL COMPLETE | slot 27 | NON_MATCHING tier 2: the ROM keeps a second copy of the text drawer | |
| `drawGoalAndTargets__12UiLevelIntro` | the goal text and the medal targets | slot 27 | NON_MATCHING: matches; shares "%d" with `drawHousesToHit__12UiLevelIntroP9LevelInfo` | |
| `advance__12UiLevelIntrol` | slot 26: nothing | vtable | matching | |
| `func_8013B6AC` | nothing (no caller) | none | matching | |
| `pressLeft__12UiLevelIntro`..`pressUp__12UiLevelIntro` | slots 65, 63, 73, 72, 71, 74, 69, 67: nothing / return 1 | vtable | matching | |
| `select__12UiLevelIntro` | slot 62 (action 0): event 0x7B, hides the map, sets gLevelIntroStartRequest | vtable | matching | |
| `focusOut__12UiLevelIntro` | slot 61: loses the focus (event 0x7B) | vtable | matching | |
| `focusIn__12UiLevelIntro` | slot 60: gains the focus, keeps the round state, shows the map | vtable | matching | |
| `_._12UiLevelIntro` | destructor | vtable | NON_MATCHING tier 1: matches, needs its atlas name | `_._12UiLevelIntro` |
| `__12UiLevelIntro` | constructor (asm label) | `makeLevelIntro__9UiManagerP12ObjectRecord` | matching | `__12UiLevelIntro` |
| `release__12UiLevelIntro` | slot 24: base's | vtable | matching | |
| `reset__12UiLevelIntro` | slot 57: starts: clears the kept state, the map's unk58 = 1 | vtable | matching | |
| `isStarted__12UiLevelIntro` | `started` | none | matching | |
| `releaseUp__12UiLevelIntro`..`releaseRight__12UiLevelIntro` | slots 68, 70, 66, 64: nothing | vtable | matching | |

## Open questions
- `focusIn__12UiLevelIntro` matched only with the round state read through a `static inline` getter at
  each use (the ROM's two register copies of gGameSubContext).
- `drawGoalAndTargets__12UiLevelIntro`'s unit switch: the bodies come out in the order of each unit's last case and
  the strings in the order of its first, so the source had one body per case (cross-jumped).
- The units say what the targets count, so the level kinds can be named from them once the
  level list is known (`LevelInfo::unk24`).

## Reported to the coordinator
- Renames: `_vt.12UiLevelIntro -> _vt.12UiLevelIntro`, `_._12UiLevelIntro -> _._12UiLevelIntro`,
  `__12UiLevelIntro -> __12UiLevelIntro` (auto).
- Fields read through casts: `GameSubContext::unk188` is an `f32`, `GameSubContext` 0x198 is a
  12-byte value like `unk18C`/`unk1A4` (pad198), `RouteMap` 0x648 holds 8 bytes (pad647);
  `RouteMap::shownCount` is read as a byte (lbu 0x63F).
- Added `RouteMap::drawScreen__8RouteMap()` (game.h, existing method, no arguments).
- gLevelGoalTexts holds raw pointers (not relocated): defining the table in C++ (once the TU has no
  stubs) puts the texts back at the head of `.rodata` and makes them relocatable.
