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
| `draw__8RoundHud` | HUD draw | asm (rodata, many externals) |
| `updateTimeWarning__8RoundHud` | time-out sounds | asm (`Unk_800B49A4` fields) |
| `drawTime__8RoundHudP12TextRendererP12Unk_800C3A18`, `drawCrashQuip__8RoundHudP12TextRendererP15ObjectNameTable`, `drawScore__8RoundHudP12TextRendererP15ObjectNameTable`, `drawPapers__8RoundHudP12TextRendererP15ObjectNameTable`, `drawPowerUp__8RoundHudP15ObjectNameTable`, `drawBonusIcons__8RoundHudP15ObjectNameTableP9UiManager` | HUD parts: time, hints, score/medal, papers, power-ups, bonus icons | asm |
| `setBar__8RoundHudScScPCc` | fill a bar texture of an element (value/max) | asm |
| `flashHighlight__8RoundHud` | `unk0 = 15` | matching |
| `resetBar` | reset an element's texture | asm |
| `drawCountdown__8RoundHudP12TextRendererP15ObjectNameTableP9UiManager` | "READY/SET/GO" | asm |
| `func_800DC160`, `func_800DC1EC`, `release__8RoundHud` | empty | matching |
| `formatTally__8RoundHudUcPc` | tally marks ('+' ones, '*' tens) | matching |
| `drawMiniMap__8RoundHud` | needs `RouteMap` 0x64 | asm |
| `drawMapScreen__8RoundHud`, `initHouseCount__8RoundHud` | | matching |
| `drawScoreNote__8RoundHudP12TextRendererP15ObjectNameTableP9UiManager`, `drawCameraMode__8RoundHud` | text draws | asm |
| `offsetPowerUpIcon__8RoundHud`, `offsetScoreText__8RoundHud`, `pulseIbos__8RoundHud`, `pulseIhlt__8RoundHud` | text offsets/pulses | matching |
| `offsetSubText__8RoundHud` | "SUB" offset by level kind | NON_MATCHING tier 1 |
| `findElements__8RoundHud` | find the HUD's elements | NON_MATCHING tier 1 (matches; literals) |
| `_._8RoundHud`, `__8RoundHud` | HUD destructor, constructor | matching (rename pending `_._8RoundHud`) |
| `draw__9UiManager` | vfunc5: draw | asm |
| `setHudCamera__9UiManager` | camera for the HUD | asm |
| `buildElements__9UiManagerP12ObjectRecordl` | build an element tree from a description | asm |
| `showScreen__9UiManagerPCc` | show a screen by name | matching |
| `updateResult__9UiManager` | per-frame result (demo cycling) | asm |
| `updateIntro__9UiManagerUl` | round intro sequence | asm |
| `update__9UiManagerl` | vfunc4: update | matching |
| `findResult__9UiManagerP9UiElement` | element → result code | matching |
| `handleAction__9UiManagerUl` | pad action dispatch | asm (needs ui_commands's `gUiCommandRegistry` class) |
| `enterScreen__9UiManagerP9UiElement` | go to a screen, remembering the way back | matching |
| `placeAtPlayer` | place an element at the player | asm |
| `showLevelSelect__9UiManager` | back to level select | asm |
| `setTrickScore__9UiManagerPCc` | message text (needs `Unk_801274A0` 0x4) | asm |
| `setTrickPoints__9UiManagerPCc`, `setTrickName__9UiManagerPCc`, `isLevelPlayable__9UiManagerUc`, `returnToLevelSelect__9UiManager`, `startObjects__9UiManager`, `getHouseCount__9UiManagerPCc`..`showScreenById__9UiManagerl`, `destroyElements__9UiManager`..`destroyElement__9UiManagerP10GameObject` | | matching |
| `getTimeValue__9UiManager`, `setTimeValue__9UiManagerl` | "TIME" element's value | NON_MATCHING tier 1 (matches; literal) |
| `makeModelItem__9UiManagerP12ObjectRecord`..`makeCommandItem__9UiManagerP12ObjectRecord` | element factories (`new` of other TUs' classes) | asm |
| `addElement__9UiManagerP12ObjectRecordP9UiElement` | register an element (needs `Unk_800CEAC0` 0x84) | asm |
| `saveCamera__9UiManager` | camera vectors | asm |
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
- Renames: `_vt.9UiManager _vt.9UiManager`, `_._9UiManager _._9UiManager`,
  `__9UiManager __9UiManager`, `_._8RoundHud _._8RoundHud`,
  `__8RoundHud __8RoundHud` (auto).
- Free functions that became methods (call sites updated): see the final report.
