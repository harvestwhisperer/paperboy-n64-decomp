# src/seg2/round_hud — the round's HUD

## Summary
- Purpose: `RoundHud` (0x5C bytes, one instance `gRoundHud`, owned by the screen manager): score, time,
  papers, power-ups, medals and the "READY"/"SET"/"GO" count, drawn with `gTextRenderer` on the UI
  elements it finds by name.
- Cut from `ui_manager` (pass 9): "NULL", "DUMY", "SCOR" and "TIME" are in the old TU's `.rodata` twice, the
  second set from 0x800B6530; `draw__9UiManager` (0x800DC5C0), that `.rodata` and the `.data` at 0x80127B30
  are all 16-aligned, in pal too.
- Built `-O3`, whole. The source: constructor, destructor, `pulseIhlt` .. `offsetPowerUpIcon` (the tail reversed; their
  strings head the `.rodata`), then `draw` (it inlines `drawCameraMode` and calls the members defined after it) .. `setBar`,
  then `drawScoreNote` .. `flashHighlight`. `updateTimeWarning` and `drawCrashQuip` are in place because they read
  the clock and the level table through inline getters.
- Strings: "NULL" (`D_800B6190`, unreferenced: a header inline's), the element names of `findElements`, "CAMERA CONTROL
  MODE"; "%d:%02d", "%2d" and the second "%d" carry an explicit `\0` in the source (a zero word more than the string
  needs; the second "%d" is a literal of its own). The crash quips stand between `drawTime`'s and `drawCrashQuip`'s
  literals: the array is defined there.
- Data owned (defined in the C): `gRoundHud`, `sLastClockSecond`, `gCrashQuips`, `D_80127B18` (1) and `D_80127B1C`
  ("00000001"), which nothing refers to, `sLowPaperBlink`; then `pad/seg2_80127B2C`.
- Versions: the code is the same in pal.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `draw__8RoundHud` | HUD draw: trick texts, time, hint, score note, countdown, icons, score, power-up, papers, camera mode, mini map, map screen, tutorial | matching |
| `updateTimeWarning__8RoundHud` | time-out sounds 0xF1/0xF2/0xF3, music tempo flag 2 | matching |
| `drawTime__8RoundHudP12TextRendererP10RoundClockP15ObjectNameTable` | time (its `Unk_800C3A18` is the `RoundClock`) | matching |
| `drawCrashQuip__8RoundHudP12TextRendererP15ObjectNameTable` | score, and a hint pair of `gCrashQuips` | matching |
| `drawScore__8RoundHudP12TextRendererP15ObjectNameTable` | medals reached (+1000/1500/2500), boss bar, subscriber count, grade, coin stars | matching |
| `drawPapers__8RoundHudP12TextRendererP15ObjectNameTable` | papers left, "PAPR" | matching |
| `drawPowerUp__8RoundHudP15ObjectNameTable` | power-up icon "PU3".."PU9" with "PUF", the "IHLT" pulse | matching |
| `drawBonusIcons__8RoundHudP15ObjectNameTableP9UiManager` | the level's hazard icon ("LIAL".."MBOX") | matching |
| `setBar__8RoundHudUlUlPCc` | fill a bar texture's palette (green/yellow/red) | matching |
| `flashCount__8RoundHud` | `unk0 = 15` | matching |
| `resetBar__8RoundHudPCc` | a `RoundHud` method (asm label): the bar element's material set `getMaterial(0)` | matching |
| `drawCountdown__8RoundHudP12TextRendererP15ObjectNameTableP9UiManager` | "READY/SET/GO" | matching |
| `func_800DC160`, `func_800DC1EC`, `release__8RoundHud` | empty | matching |
| `formatTally__8RoundHudUcPc` | tally marks ('+' ones, '*' tens) | matching |
| `drawMiniMap__8RoundHud` | route_map's `drawMiniMap__8RouteMap` while `RouteMap` 0x64 is set | matching |
| `drawMapScreen__8RoundHud`, `initHouseCount__8RoundHud` | | matching |
| `drawScoreNote__8RoundHudP12TextRendererP15ObjectNameTableP9UiManager` | score note's two lines | matching |
| `drawCameraMode__8RoundHud` | "CAMERA CONTROL MODE" | matching |
| `offsetPowerUpIcon__8RoundHud`, `offsetTimeText__8RoundHud`, `pulseIbos__8RoundHud`, `pulseIhlt__8RoundHud` | text offsets/pulses | matching |
| `offsetPointsText__8RoundHud` | "SUB" offset by level kind | matching |
| `findElements__8RoundHud` | find the HUD's elements | matching |
| `_._8RoundHud`, `__8RoundHud` | HUD destructor, constructor | matching (rename pending `_._8RoundHud`) |
