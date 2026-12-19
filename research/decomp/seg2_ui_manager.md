# src/seg2/ui_manager — the UI hub: the screen manager

The round HUD (`RoundHud`) was cut into `src/seg2/round_hud` in pass 9 (`seg2_round_hud.md`); the
summary below was written for both.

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
  `findElements__8RoundHud`; "NULL" (`D_800B6190`, `D_800B6530`) is an unreferenced literal of a header
  inline; "MCB0", "ECIN", "SPNP".. are the action tables'; "CAMERA CONTROL MODE", "A NEW CONTROLLER PAK%CHAS BEEN DETECTED", "DEMO", the level
  screens "LV1".."LV12", "FI1".."FI3", "BN1".."BN12", "OPSC" (`D_800B6590`), "NEIG", "SPNP".
- Data owned: `.rodata` above, jump tables, the vtable `_vt.9UiManager`; `.data` `gRoundHud`, `sLastClockSecond`, `gCrashQuips`
  (hint strings), `gUiManager`..`gLastScreenName` (instance, action-table pointers, last screen name),
  `gAutoRunIndex`/`gAutoRunSigns` (demo screens); `.bss` `gShownFrontEndScreen`.
- Types: `include/types/ui_manager.h` (`UiManager`, `UiManager_Action`,
  `UI_ACTIONS_END`), `include/types/round_hud.h`; skeleton `include/types/object_table.h`
  (object_table's base).
- Versions: pal adds a member at 0x12C (two accessors `isInsertPakShown__9UiManager`/`setInsertPakShown__9UiManagerl`,
  constructor zeroes it), the action tables end with 112 instead of 110 (`UI_ACTIONS_END`).

## Functions (ROM order)
Built `-O3`, whole. In place: `draw` to `showLevelSelect`; the tail, `setTrickScore` to `getInstance`, is in reverse source order.
Source order: `draw`, `setHudCamera`, `buildElements` (they call what is defined later), the tail from `getInstance` back to
`findElement`, `showScreen`, `updateResult`, `updateIntro`, `update`, `findResult`, the tail from `setup` back to
`setTrickScore`, then `handleAction` to `showLevelSelect` (they inline `hideScreen`, `moveFocus`, `isLevelPlayable`).
| Function | What | Status |
|---|---|---|
| `draw__9UiManager` | vfunc5: elements, HUD, "A NEW CONTROLLER PAK...", "DEMO" | matching |
| `setHudCamera__9UiManager` | camera for the HUD (`camPos`/`camForward`/`camUp`/`camFar`, fixed window) | matching |
| `buildElements__9UiManagerP12ObjectRecordl` | build an element tree from a description | matching |
| `showScreen__9UiManagerPCc` | show a screen by name | matching |
| `updateResult__9UiManager` | per-frame result (attract screens, demo cycling) | matching |
| `updateIntro__9UiManagerUl` | round intro sequence | matching |
| `update__9UiManagerl` | vfunc4: update | matching |
| `findResult__9UiManagerP9UiElement` | element → result code | matching |
| `handleAction__9UiManagerUl` | pad action dispatch | matching |
| `enterScreen__9UiManagerP9UiElement` | go to a screen, remembering the way back | matching |
| `placeAtPlayer__9UiManagerP9UiElementP10GameObjectG5Vec3f` | place an element in another object's frame (UiManager method, asm label; no callers) | matching |
| `showLevelSelect__9UiManager` | back to level select, focusing the next level | matching |
| `setTrickTime__9UiManagerPCc` | trick score text, 3/2/1 s by difficulty | matching |
| `setTrickPoints__9UiManagerPCc`, `setTrickName__9UiManagerPCc`, `isLevelPlayable__9UiManagerUc`, `returnToLevelSelect__9UiManager`, `startObjects__9UiManager`, `getHouseCount__9UiManagerPCc`..`showScreenById__9UiManagerl`, `destroyElements__9UiManager`..`destroyElement__9UiManagerP10GameObject` | | matching |
| `getTimeValue__9UiManager`, `setTimeValue__9UiManagerl` | "TIME" element's value | matching |
| `makeModelItem__9UiManagerP12ObjectRecord`..`makeCommandItem__9UiManagerP12ObjectRecord` | element factories (`new` of other TUs' classes) | matching |
| `addElement__9UiManagerP12ObjectRecordP9UiElement` | register an element by its props' name (inlined into makeModelItem) | matching |
| `saveCamera__9UiManager` | camera vectors | matching |
| `makeTitleFlight__9UiManagerP12ObjectRecord`, `makeResults__9UiManagerP12ObjectRecord`, `makeLevelIntro__9UiManagerP12ObjectRecord`, `makeCaptionList__9UiManagerP12ObjectRecord` | factories of seg3's title flight (`UiTitleScreen`), results (`UiRoundResults`), level intro (`UiLevelIntro`), caption list (`UiScrollList`) | matching (pass 6 D) |
| `_._9UiManager` | destructor | matching |
| `__9UiManager` | constructor | matching |
| `setResult__9UiManagerl`..`getInstance__9UiManager`, pal `isInsertPakShown__9UiManager`/`DFCB8` | accessors | matching |

## Wording that the ROM decides
- `hideChain`/`showChain` are recursive: `hideScreenElements` is `hideChain(screen)`, `reshowScreen` `showChain(screen)` and the first
  focus, `hideScreen` inlines the former, every screen change one of them. The loops the ROM repeats are those two functions,
  inlined one level, with the recursive call left as a `jal`.
- `showScreen` and `update` are in place by their RTL size: globals and fields are read through accessors
  (`findElement`, `setScreenShown`, `GameObject_IsActive`, `clearTrick`, `isScreenShown`, `gameState()`).
- `showLevelSelect`: one `index` and one `info` for all their uses, and the fall back to the round's own level written out in the arm
  of the playable level too (merged later): the registers follow from the reference counts.
- `buildElements`: `setupScript()` at the end of both arms of the file test.

## Open questions
- "TIME"'s block type is not known (`getTimeValue`, `setTimeValue` read a word at 0x54).

## Reported to the coordinator
- Pass 8: renames `resetBar__8RoundHudPCc -> resetBar__8RoundHudPCc`, `placeAtPlayer__9UiManagerP9UiElementP10GameObjectG5Vec3f ->
  placeAtPlayer__9UiManagerP9UiElementP10GameObjectG5Vec3f` (tentative; asm labels until then).
  `RouteMap` 0x64 is an s32 (mini map shown) and 0x648/0x64C f32s (pad words now).
  `drawTime`'s `Unk_800C3A18` is `RoundClock`.
- Renames: `_vt.9UiManager _vt.9UiManager`, `_._9UiManager _._9UiManager`,
  `__9UiManager __9UiManager`, `_._8RoundHud _._8RoundHud`,
  `__8RoundHud __8RoundHud` (auto).
- Free functions that became methods (call sites updated): see the final report.
