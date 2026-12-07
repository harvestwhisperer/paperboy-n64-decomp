# src/seg3/ui_round_results — UiRoundResults, the round's results screen

## Summary
- Purpose: a UI element (`UiElement` plus 0x54 bytes; 0x1D8, made by the screen manager's
  `makeResults__9UiManagerP12ObjectRecord`). Gaining the focus (slot 60) takes the round state (gGameSubContext), the route
  map (gRouteMap), the event table, the element names and the level's progress record
  (`GameSubContext::unk98[level]`, LevelRecord) and starts step 3 of D_801482A0. Step 3 counts
  the houses delivered to (`map->unk70`), the subscribers' houses hit (record slot flag
  0x40000000, `map->unk480 < 2`), the houses marked but missed (`unkE8 && !unk70`, the map
  blinks them) and plays 0x101/0x102; it draws the hits on the map ("PAPR"), a rating
  ("TRY AGAIN!", "NICE!", "GOOD JOB!", "GREAT!", "PERFECT!"), "YOU GOT %d OF %d", the "MBOX"
  bonus and, on hard (`gGameSettings->difficulty == 2`) levels of kind 0 or 7, "SECRET CODE: %s"
  (gSecretCodes, per level). After five seconds step 4 (only with a new record or a new bonus
  level, gNextLevelIndex, sound 0x104) draws the other results ("NEW LEVEL!", "You've earned", "New
  Boss Level Open", "You collected all 3 coins", "You finished with %d second(s) remaining",
  "You got all of the %s"/"You got %d of %d"...); step 5 hands back to the screen manager
  (`showLevelSelect__9UiManager`).
- Strings: the above, the secret-code word list (JUMBLE, THUNK, RANDOM, SCREAM, BACKWARD,
  ALLJUMP, SIDES, RUSH, FRONTS, GOFAST, WAKING, MOON, UNTIMED, OBVIOUS, NOBUNDLE, at
  D_8012BC5C+8; gSecretCodes points into it), "SBBE"/"SBSR"/"SBGD" (the bronze/silver/gold
  medal objects animated by `animateMedal__14UiRoundResultsl`), "DUMY" (the element the texts are drawn on).
- Data owned: `.rodata` the strings, the rating table sRatingTexts, literals, the vtable
  `_vt.14UiRoundResults` (stub). `.data` `gResultsStep` (the step), `gSecretCodes` (secret codes).
- Types: `include/types/ui_round_results.h`.
- Versions: not compared beyond the build (both match).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `drawSubscriberHits__14UiRoundResultsl` | draws the subscribers' houses hit ("PAPR" at each, through the map camera) | asm |
| `drawRating__14UiRoundResults` | rating, "YOU GOT %d OF %d", "MBOX" bonus | asm |
| `drawSecretCode__14UiRoundResults` | "SECRET CODE: %s" | asm |
| `drawUnlocks__14UiRoundResults` | step 4's results ("NEW LEVEL!", coins, boss/bonus levels) | asm |
| `drawTimeRemaining__14UiRoundResults` | "You finished with %d second(s) remaining" | asm |
| `drawCollected__14UiRoundResults` | fireflies/brains/frogs collected | asm |
| `drawHitTally__14UiRoundResults`, `drawBossOutcome__14UiRoundResults`, `drawMedalResult__14UiRoundResults`, `drawLevelResults__14UiRoundResults` | other result texts (by level kind) | asm |
| `render__14UiRoundResults` | slot 27: draws | asm |
| `tickStepTimer__14UiRoundResultsl` | step timer (5 s), sound 0x104 | NON_MATCHING tier 1 |
| `runStep__14UiRoundResultsl` | runs the step | NON_MATCHING tier 1 |
| `advance__14UiRoundResultsl` | slot 26: advances | asm |
| `focusIn__14UiRoundResults` | slot 60: starts | NON_MATCHING tier 2 |
| `advanceStep__14UiRoundResults` | leaves step 3 | NON_MATCHING tier 2 |
| `focusOut__14UiRoundResults` | slot 61 | matching |
| `_._14UiRoundResults` | destructor | NON_MATCHING tier 1: matches, needs its atlas name (`_._14UiRoundResults`) |
| `__14UiRoundResults` | constructor (asm label) | matching (`__14UiRoundResults`) |
| `release__14UiRoundResults` | slot 24 | matching |
| `animateMedal__14UiRoundResultsl` | animates the medal object of the record's medal (`unk0` low byte 1-3) | asm (its strings precede the vtable) |
| `countMissedHouses__14UiRoundResults` | counts the missed houses | matching |
| `countMapHits__14UiRoundResults` | counts the hits after the map's `loadHouseStates__8RouteMapl` | NON_MATCHING tier 1 |
| `startHouseCount__14UiRoundResults`, `updateHouseCount__14UiRoundResults` | count the houses delivered to | matching |
| `drawMap__14UiRoundResults` | draws the route map | matching |
| `drawPoints__14UiRoundResults` | "You got %d points" | asm |
| `func_8013EFB4` | nothing | matching |
| `drawStep__14UiRoundResults` | draws the map and the step's results | matching |
| `updateHitCount__14UiRoundResults` | counts the hits | matching |
| `updateSubscriberCount__14UiRoundResults` | counts the subscribers, sound 0x101/0x102 | matching |
| `reset__14UiRoundResults` | slot 57: resets | matching |
| `func_8013F1CC`..`select__14UiRoundResults` | slots 74..62 | matching |

## Open questions
- The 14 asm functions draw texts and hold most of the TU's literals; compiling them means
  compiling the `.rodata` in order with them (and `animateMedal__14UiRoundResultsl`/`advance__14UiRoundResultsl`, whose
  strings come before the vtable).

## Reported to the coordinator
- Renames: `_vt.14UiRoundResults -> _vt.14UiRoundResults`, `_._14UiRoundResults -> _._14UiRoundResults`,
  `__14UiRoundResults -> __14UiRoundResults` (auto).
- Fields: `GameSubContext::unkF4` is read signed (`lb`); `GameSubContext` 0x15C (pad15C) is read
  as a byte; `GameSubContext::countLevelFlags__14GameSubContextUc` returns a value its callers sign-extend (s8).
- Added: `RouteMap::loadHouseStates__8RouteMapl(s32)`, `loadSubscriberStates__8RouteMap()` (game.h), `gNextLevelIndex` (s8, in
  ui_commands.h).
