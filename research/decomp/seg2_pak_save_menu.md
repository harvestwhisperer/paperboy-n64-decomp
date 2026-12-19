# src/seg2/pak_save_menu — Controller Pak saving and loading for the menus

## Summary
- Purpose: `PakSaveMenu` (0xC24 bytes, constructor `__11PakSaveMenu`, one instance
  `gPakSaveMenu`, `GameSubContext::unkA0`): drives the save/load screens. It makes the Controller
  Pak manager (`GamePakManager`, an `PakManager` that adds nothing; company 0x3544, game
  "NYPE"), finds the first controller port with a controller (`getPort`), checks the
  pak (`isPakReady`: the device's `pakInit`, then the file system's state), and writes or reads
  the 0xC00-byte save file "PBOY.1" through a local `GameSaveFile` (an `PakSaveFile` that adds
  nothing). `handleResult__11PakSaveMenul` maps a screen's result code to the next action/screen; the others
  pick the screen that reports what happened (`UiManager::showScreenById__9UiManagerl(n)`).
- Strings: "NULL" (`D_800B6F50`, a header inline's literal), "PBOY.1", "MCLG", "M2LG", "SGF0",
  "LV1", "LGF1", "Paperboy" (`buildSaveImage__11PakSaveMenu`'s save header), "SGB4" (`touchPak`'s dead code).
- Data owned: `.rodata` the strings, `jtbl_800B6F78` (`handleResult__11PakSaveMenul`), `jtbl_800B7078`
  (`pollPak__11PakSaveMenul`), the local vtable copies `D_800B7090` (`_vt.12GameSaveFile`) and
  `D_800B7128` (`_vt.14GamePakManager`); `.data` `sPakPollTime` (the poll timer).
- Types: `PakSaveMenu`, `PakSaveMenu_Save` (`include/types/game.h`), `GameSaveFile`,
  `GamePakManager` (`include/types/game_save_file.h`, `game_pak_manager.h`).
- Versions: `pal`'s `handleResult` has two more codes, 0x6E and 0x6F: if the pak is not ready they set
  `UiManager::unk12C`. Its jump table is 8 bytes longer, so only pal has padding after `.rodata`
  (`pad/seg2_pal_800B7248`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `askDeleteSave__11PakSaveMenu` | delete the save file first (modes 4/5) | matching |
| `handleResult__11PakSaveMenul` | handle a screen's result code | matching |
| `isPakUnreadable__11PakSaveMenu` | pak has files but no readable save | matching |
| `isPakFull__11PakSaveMenu` | pak too full (free pages < 12 or 16 files) | matching |
| `wasPakSwapped__11PakSaveMenu` | pak swapped (status 10) | matching |
| `startMode__11PakSaveMenu` | open the screen that starts the mode | matching |
| `loadGame__11PakSaveMenu` | load the game, go to "LV1" | matching |
| `saveGame__11PakSaveMenu`, `startSave__11PakSaveMenu` | save the game (modes 5, 4) | matching |
| `buildSaveImage__11PakSaveMenu` | build the save image (`PakSaveMenu_Save`): options, entered cheats, each level's progress, high scores with their names pooled (ten at most), magic 12345 | matching |
| `applySaveImage__11PakSaveMenu` | apply a loaded save image (re-enters the cheats and calls their functions, marks the route map dirty) | matching |
| `touchPak__11PakSaveMenu` | touch the pak, return 1 | matching |
| `checkPakForMenu__11PakSaveMenu`, `checkPakForLoad__11PakSaveMenu`, `checkPakForSave__11PakSaveMenu` | check the pak before mode 1 / 2-3 / 5 | matching |
| `pollPak__11PakSaveMenul` | while busy, poll the pak every 500 ms, restart on a change | matching |
| `rereadPak__11PakSaveMenu` | re-read the first pak | matching |
| `rereadPakStatus__11PakSaveMenu` | re-read it and remember its status | matching |
| `getPak__11PakSaveMenu` | the first controller's pak file system | matching |
| `getPort__11PakSaveMenu` | the first controller's port | matching |
| `isPal__11PakSaveMenu` | `osTvType == OS_TV_PAL` | matching |
| `hasRoomForSave__11PakSaveMenuP13PakFileSystem` | room for the save file (13 pages) | matching |
| `readSave__11PakSaveMenuPl` | read the save file; whether its magic is 12345 | matching |
| `isPakReady__11PakSaveMenu` | the pak is there and its file system usable | matching |
| `notePakChange__11PakSaveMenul`, `ackPakChange__11PakSaveMenu` | unkC1C flag | matching |
| `shutdown__11PakSaveMenu` | shut down and delete the pak manager | matching |
| `init__11PakSaveMenu` | make the pak manager, reset the state | matching |
| `setReturnScreen__11PakSaveMenuPCc` | set the screen to return to | matching |
| `_._11PakSaveMenu`, `__11PakSaveMenu` | destructor, constructor | matching |
| `func_800E69BC`, `func_800E69D8` | local copies of `_._12GameSaveFile`, `_._14GamePakManager` | matching |

## Emission
`-O3`. In place: `askDeleteSave` to `rereadPakStatus`; `getPak` to the constructor are the tail. The calls give the source order: the constructor to
`notePakChange` first (`handleResult` inlines `setReturnScreen`), then `askDeleteSave`, `handleResult` (it calls `isPakReady`), `isPakReady` (inlined in
`isPakUnreadable` and the three checks), the other large ones, `readSave` to `getPak` (called by those), `rereadPak` and `rereadPakStatus`.

## Open questions
- `touchPak` (`touchPak__11PakSaveMenu`, result 0x3B) is 8 instructions but in place, so it had at least 72 before dead code went: an early `return`
  with the old body behind it. The ROM keeps of that body the `FileInfo` on the stack and `"SGB4"`, a screen's name no code uses, in
  `.rodata` where `touchPak`'s literals belong (after `buildSaveImage`'s). What it did is unknown; the source has a guess of the right size.
- The save image (`PakSaveMenu_Save`, `include/types/game.h`, 0xB0C bytes): name, volumes, zoom,
  difficulty, character, 20 entered cheats, 12 route levels' slot flags (`LevelSlotFlags`' two
  top bits per slot), 18 other levels' three `LevelInfo` bytes, 28 x 5 high scores (score + index
  into ten pooled 14-byte names), the screen name, throw angle, `GameSettings::unk20`,
  `GameSubContext::unk24`, `RoundSummary` field by field, `LevelRecord::unk13C`/`unk140`,
  `GameSubContext::unk94`, magic. 

## Reported to the coordinator
- `LevelSlotFlags_Slot::unkBit31` is probably `s32`: `buildSaveImage` extends it with `sra`. With that change the us
  build still matches; until then the function reads it through a cast.
