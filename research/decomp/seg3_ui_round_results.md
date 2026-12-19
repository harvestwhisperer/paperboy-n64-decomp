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
  (sSecretCodes, per level). After five seconds step 4 (only with a new record or a new bonus
  level, gNextLevelIndex, sound 0x104) draws the other results ("NEW LEVEL!", "You've earned", "New
  Boss Level Open", "You collected all 3 coins", "You finished with %d second(s) remaining",
  "You got all of the %s"/"You got %d of %d"...); step 5 hands back to the screen manager
  (`showLevelSelect__9UiManager`).
- Strings: the above, the secret-code word list (JUMBLE, THUNK, RANDOM, SCREAM, BACKWARD,
  ALLJUMP, SIDES, RUSH, FRONTS, GOFAST, WAKING, MOON, UNTIMED, OBVIOUS, NOBUNDLE, at
  D_8012BC5C+8; sSecretCodes points into it), "SBBE"/"SBSR"/"SBGD" (the bronze/silver/gold
  medal objects animated by `animateMedal__14UiRoundResultsl`), "DUMY" (the element the texts are drawn on).
- Data owned: `.rodata` the strings, the rating table sRatingTexts, literals, the vtable
  `_vt.14UiRoundResults`, all compiled but the unused "NULL" at the head (a stub). `.data`
  `gResultsStep` (the step), `sSecretCodes` (28 codes, a static of `drawSecretCode`), compiled too.
- Types: `include/types/ui_round_results.h`.
- Versions: the same code and data in both.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `drawSubscriberHits__14UiRoundResultsl` | draws the subscribers' houses hit ("PAPR" at each, through the map camera) | matching |
| `drawRating__14UiRoundResults` | rating, "YOU GOT %d OF %d", "MBOX" bonus | matching (its `.rodata`, rows now scope `literal`) |
| `drawSecretCode__14UiRoundResults` | "SECRET CODE: %s" (hard; route level where every house subscribes and was delivered to, or kind 7 won) | matching |
| `drawUnlocks__14UiRoundResults` | step 4's results ("NEW LEVEL!", coins, boss/bonus levels) | matching |
| `drawTimeRemaining__14UiRoundResults` | "You finished with %d second(s) remaining" | matching |
| `drawCollected__14UiRoundResults` | fireflies/brains/frogs collected (levels 6/10/15) | matching |
| `drawHitTally__14UiRoundResults` | animals/zombies/aliens hit (levels 17/22/26) | matching |
| `drawBossOutcome__14UiRoundResults` | boss levels 11/18/27 won (pulsing lines) or lost | matching |
| `drawMedalResult__14UiRoundResults` | medal texts, "+%d" for a better medal, what was had already | matching |
| `drawLevelResults__14UiRoundResultsl` | a non-route level's results by kind (1 points, 2 collected, 3 time, 4 hits, 7 boss), medal model, "BONUS"/"FINAL"; takes the kind (`a1`) | matching |
| `render__14UiRoundResults` | slot 27: route levels' map and steps (drawStep inlined), others' results, "A:GO" | matching |
| `tickStepTimer__14UiRoundResultsl` | step timer (5 s), sound 0x104 | matching |
| `runStep__14UiRoundResultsl` | runs the step | matching |
| `advance__14UiRoundResultsl` | slot 26: steps, map, medal model (animateMedal inlined), 500 ms blink | matching |
| `focusIn__14UiRoundResults` | slot 60: starts | matching |
| `advanceStep__14UiRoundResults` | leaves step 3 | matching |
| `focusOut__14UiRoundResults` | slot 61 | matching |
| `_._14UiRoundResults` | destructor | matching |
| `__14UiRoundResults` | constructor (asm label) | matching (`__14UiRoundResults`) |
| `release__14UiRoundResults` | slot 24 | matching |
| `animateMedal__14UiRoundResultsl` | animates the medal object of the record's medal (`unk0` low byte 1-3) | matching |
| `countMissedHouses__14UiRoundResults` | counts the missed houses | matching |
| `countMapHits__14UiRoundResults` | counts the hits after the map's `loadHouseStates__8RouteMapl` | matching |
| `startHouseCount__14UiRoundResults`, `updateHouseCount__14UiRoundResults` | count the houses delivered to | matching |
| `drawMap__14UiRoundResults` | draws the route map | matching |
| `drawPoints__14UiRoundResults` | "You got %d points" | matching |
| `func_8013EFB4` | nothing | matching |
| `drawStep__14UiRoundResults` | draws the map and the step's results | matching |
| `updateHitCount__14UiRoundResults` | counts the hits | matching |
| `updateSubscriberCount__14UiRoundResults` | counts the subscribers, sound 0x101/0x102 | matching |
| `reset__14UiRoundResults` | slot 57: resets | matching |
| `func_8013F1CC`..`select__14UiRoundResults` | slots 74..62 | matching |

## Layout
- Everything after the vtable is the class's inline members, emitted by `#pragma implementation` in
  reverse order of definition (`select` first in the source, the destructor last). Their literals
  stand where they are parsed, which places them: `drawPoints` ("You got %d points") between
  `drawHitTally` and `drawBossOutcome`, `animateMedal` before `drawLevelResults`.
- `render` inlines `drawStep` but calls `drawMap`, and `countMapHits` calls `countMissedHouses`: an inline
  member defined after its caller is called.

## Open questions
- Which header's inline function leaves the "NULL" at the head of `.rodata`.
- `drawSubscriberHits` copies `GameSubContext` 0x198 (a `Vec3f`) to a local it never reads.

## Reported to the coordinator
- Pass 8: `drawLevelResults__14UiRoundResultsl -> drawLevelResults__14UiRoundResultsl` (it takes the level kind;
  asm label until renamed). `RouteMap` 0x648/0x64C are f32 (map screen offsets, read through a
  helper); `GameSubContext::unk188` is an f32 angle (read through a cast).
- Renames: `_vt.14UiRoundResults -> _vt.14UiRoundResults`, `_._14UiRoundResults -> _._14UiRoundResults`,
  `__14UiRoundResults -> __14UiRoundResults` (auto).
- Fields: `GameSubContext::unkF4` is read signed (`lb`); `GameSubContext` 0x15C (pad15C) is read
  as a byte; `GameSubContext::countLevelFlags__14GameSubContextUc` returns a value its callers sign-extend (s8).
- Added: `RouteMap::loadHouseStates__8RouteMapl(s32)`, `loadSubscriberStates__8RouteMap()` (game.h), `gNextLevelIndex` (s8, in
  ui_commands.h).
