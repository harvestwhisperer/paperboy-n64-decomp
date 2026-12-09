# src/seg2/ui_manager — the UI hub: screen manager and round HUD

## Summary
- Purpose: two classes.
  - `UiManager` (0x130 bytes, pal 0x134; constructor `__9UiManager`, vtable `_vt.9UiManager`,
    one instance `gUiManager`): the screen manager every game state makes. It derives from
    object_table's `ObjectTable` (a name table with a growing array of the objects it made), builds
    the UI elements (`UiElement` subclasses) from the level data (`buildElements__9UiManagerP12ObjectRecordl`, a switch on
    the description's kind calling the factories `makeModelItem__9UiManagerP12ObjectRecord`..`makeCommandItem__9UiManagerP12ObjectRecord`), shows a
    screen (a chain of elements through `links[UI_LINK_NEXT]`, each with a group at
    `links[UI_LINK_CHILD]`) by its first element's name (`showScreen__9UiManagerPCc`), moves the focus
    (`moveFocus__9UiManagerP9UiElement`), routes the pad's actions to the focused element (`handleAction__9UiManagerUl`), keeps
    six action tables `gFrontEndActions`..`gPakCheckActions` of {result code, element name, element}
    (`usePaperActions__9UiManager`.. choose one; `findResult__9UiManagerP9UiElement` maps an element to its result code), and has
    some forty accessors at the end of the TU.
  - `RoundHud` (0x5C bytes, constructor `__8RoundHud`, one instance `gRoundHud`, owned
    by the manager at 0x58): the round's HUD: score ("SCOR"), time ("TIME", "%d:%02d"/"%2d"),
    papers, power-ups ("PU3".."PU9"), the medal ("BRONZE!", "SILVER!", "GOLD!"),
    "READY"/"SET"/"GO", drawn with the text writer `gTextRenderer` on the elements it finds by
    name (`findElements__8RoundHud`).
- Strings: the HUD names ("DUMY", "PUF", "IHLT", "IBOS", "SUB", "SCOR", "TIME") lead `.rodata`
  before the first function's floats, so they are a header inline's literals reused by
  `findElements__8RoundHud`; "NULL" (`D_800B6190`) and "NULL"/"MCB0"/"ECIN" (`D_800B6530`, between
  `pulseIhlt__8RoundHud`'s float and `draw__9UiManager`'s strings) are unreferenced literals of header
  inlines; "CAMERA CONTROL MODE", "A NEW CONTROLLER PAK%CHAS BEEN DETECTED", "DEMO", the level
  screens "LV1".."LV12", "FI1".."FI3", "BN1".."BN12", "OPSC" (`D_800B6590`), "NEIG", "SPNP".
- Data owned: `.rodata` above, jump tables, the vtable `_vt.9UiManager` (kept asm:
  `#pragma interface` in `ui_manager.h`); `.data` `gRoundHud`, `sLastClockSecond`, `gCrashQuips`
  (hint strings), `gUiManager`..`gLastScreenName` (instance, action-table pointers, last screen name),
  `gDemoScreenIndex`/`gDemoScreens` (demo screens); `.bss` `gScreenShownTime`.
- Types: `include/types/ui_manager.h` (`UiManager`, `UiManager_Action`,
  `UI_ACTIONS_END`), `include/types/round_hud.h`; skeleton `include/types/object_table.h`
  (object_table's base).
- Versions: pal adds a member at 0x12C (two accessors `func_pal_800DFCAC`/`func_pal_800DFCB8`,
  constructor zeroes it), the action tables end with 112 instead of 110 (`UI_ACTIONS_END`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `draw__8RoundHud` | HUD draw: trick texts, time, hint, score note, countdown, icons, score, power-up, papers, camera mode, mini map, map screen, tutorial | NON_MATCHING tier 3 |
| `updateTimeWarning__8RoundHud` | time-out sounds 0xF1/0xF2/0xF3, music tempo flag 2 | NON_MATCHING tier 3 |
| `drawTime__8RoundHudP12TextRendererP12Unk_800C3A18` | time (its `Unk_800C3A18` is the `RoundClock`) | NON_MATCHING tier 3 |
| `drawCrashQuip__8RoundHudP12TextRendererP15ObjectNameTable` | score, and a hint pair of `gCrashQuips` | NON_MATCHING tier 2 |
| `drawScore__8RoundHudP12TextRendererP15ObjectNameTable` | medals reached (+1000/1500/2500), boss bar, subscriber count, grade, coin stars | NON_MATCHING tier 3 |
| `drawPapers__8RoundHudP12TextRendererP15ObjectNameTable` | papers left, "PAPR" | NON_MATCHING tier 2 |
| `drawPowerUp__8RoundHudP15ObjectNameTable` | power-up icon "PU3".."PU9" with "PUF", the "IHLT" pulse | NON_MATCHING tier 3 |
| `drawBonusIcons__8RoundHudP15ObjectNameTableP9UiManager` | the level's hazard icon ("LIAL".."MBOX") | NON_MATCHING tier 1 |
| `setBar__8RoundHudScScPCc` | fill a bar texture's palette (green/yellow/red) | NON_MATCHING tier 3 |
| `flashHighlight__8RoundHud` | `unk0 = 15` | matching |
| `resetBar__8RoundHudPCc` | a `RoundHud` method (asm label): the bar element's material set `getMaterial(0)` | matching |
| `drawCountdown__8RoundHudP12TextRendererP15ObjectNameTableP9UiManager` | "READY/SET/GO" | NON_MATCHING tier 3 |
| `func_800DC160`, `func_800DC1EC`, `release__8RoundHud` | empty | matching |
| `formatTally__8RoundHudUcPc` | tally marks ('+' ones, '*' tens) | matching |
| `drawMiniMap__8RoundHud` | route_map's `drawMiniMap` while `RouteMap` 0x64 is set | matching |
| `drawMapScreen__8RoundHud`, `initHouseCount__8RoundHud` | | matching |
| `drawScoreNote__8RoundHudP12TextRendererP15ObjectNameTableP9UiManager` | score note's two lines | matching |
| `drawCameraMode__8RoundHud` | "CAMERA CONTROL MODE" | NON_MATCHING tier 1: matches; draw's literal |
| `offsetPowerUpIcon__8RoundHud`, `offsetScoreText__8RoundHud`, `pulseIbos__8RoundHud`, `pulseIhlt__8RoundHud` | text offsets/pulses | matching |
| `offsetSubText__8RoundHud` | "SUB" offset by level kind | NON_MATCHING tier 1 |
| `findElements__8RoundHud` | find the HUD's elements | NON_MATCHING tier 1 (matches; literals) |
| `_._8RoundHud`, `__8RoundHud` | HUD destructor, constructor | matching (rename pending `_._8RoundHud`) |
| `draw__9UiManager` | vfunc5: elements, HUD, "A NEW CONTROLLER PAK...", "DEMO" | NON_MATCHING tier 1 |
| `setHudCamera__9UiManager` | camera for the HUD (`camPos`/`camForward`/`camUp`/`camFar`, fixed window) | matching |
| `buildElements__9UiManagerP12ObjectRecordl` | build an element tree from a description | NON_MATCHING tier 3 |
| `showScreen__9UiManagerPCc` | show a screen by name | matching |
| `updateResult__9UiManager` | per-frame result (attract screens, demo cycling) | NON_MATCHING tier 3 |
| `updateIntro__9UiManagerUl` | round intro sequence | NON_MATCHING tier 3 |
| `update__9UiManagerl` | vfunc4: update | matching |
| `findResult__9UiManagerP9UiElement` | element → result code | matching |
| `handleAction__9UiManagerUl` | pad action dispatch | NON_MATCHING tier 3 |
| `enterScreen__9UiManagerP9UiElement` | go to a screen, remembering the way back | matching |
| `placeAtPlayer__9UiManagerP9UiElementP10GameObjectfff` | place an element in another object's frame (UiManager method, asm label; no callers) | NON_MATCHING tier 3 |
| `showLevelSelect__9UiManager` | back to level select, focusing the next level | NON_MATCHING tier 3 |
| `setTrickScore__9UiManagerPCc` | trick score text, 3/2/1 s by difficulty | matching |
| `setTrickPoints__9UiManagerPCc`, `setTrickName__9UiManagerPCc`, `isLevelPlayable__9UiManagerUc`, `returnToLevelSelect__9UiManager`, `startObjects__9UiManager`, `getHouseCount__9UiManagerPCc`..`showScreenById__9UiManagerl`, `destroyElements__9UiManager`..`destroyElement__9UiManagerP10GameObject` | | matching |
| `getTimeValue__9UiManager`, `setTimeValue__9UiManagerl` | "TIME" element's value | NON_MATCHING tier 1 (matches; literal) |
| `makeModelItem__9UiManagerP12ObjectRecord`..`makeCommandItem__9UiManagerP12ObjectRecord` | element factories (`new` of other TUs' classes) | matching |
| `addElement__9UiManagerP12ObjectRecordP9UiElement` | register an element by its props' name (inlined into makeModelItem) | matching |
| `saveCamera__9UiManager` | camera vectors | matching |
| `makeTitleFlight__9UiManagerP12ObjectRecord`, `makeResults__9UiManagerP12ObjectRecord`, `makeLevelIntro__9UiManagerP12ObjectRecord`, `makeCaptionList__9UiManagerP12ObjectRecord` | factories of seg3's title flight (`UiTitleScreen`), results (`UiRoundResults`), level intro (`UiLevelIntro`), caption list (`UiScrollList`) | matching (pass 6 D) |
| `_._9UiManager` | destructor | NON_MATCHING tier 1 (needs names) |
| `__9UiManager` | constructor | matching |
| `setResult__9UiManagerl`..`getInstance__9UiManager`, pal `func_pal_800DFCAC`/`DFCB8` | accessors | matching |

## Open questions
- The factories need the subclasses' headers (ui_background_item, ui_command_item, controller_pak_menu, ui_option_item, ui_model_item,
  ui_caption and seg3), which their owners write.
- Literal placement: the HUD names come from a header inline; a whole-TU match needs that
  header and the order of the inline tail (the accessors).

## Reported to the coordinator
- Pass 8: renames `resetBar__8RoundHudPCc -> resetBar__8RoundHudPCc`, `placeAtPlayer__9UiManagerP9UiElementP10GameObjectfff ->
  placeAtPlayer__9UiManagerP9UiElementP10GameObjectfff` (tentative; asm labels until then).
  `RouteMap` 0x64 is an s32 (mini map shown) and 0x648/0x64C f32s (pad words now).
  `drawTime`'s `Unk_800C3A18` is `RoundClock`.
- Renames: `_vt.9UiManager _vt.9UiManager`, `_._9UiManager _._9UiManager`,
  `__9UiManager __9UiManager`, `_._8RoundHud _._8RoundHud`,
  `__8RoundHud __8RoundHud` (auto).
- Free functions that became methods (call sites updated): see the final report.
