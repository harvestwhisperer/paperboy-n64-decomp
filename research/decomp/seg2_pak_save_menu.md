# src/seg2/pak_save_menu — Controller Pak saving and loading for the menus

## Summary
- Purpose: `PakSaveMenu` (0xC24 bytes, constructor `__11PakSaveMenu`, one instance
  `gPakSaveMenu`, `GameSubContext::unkA0`): drives the save/load screens. It makes the Controller
  Pak manager (`GamePakManager`, an `PakManager` that adds nothing; company 0x3544, game
  "NYPE"), finds the first controller port with a controller (inline `firstPort`), checks the
  pak (`pakReady`: the device's `pakInit`, then the file system's state), and writes or reads
  the 0xC00-byte save file "PBOY.1" through a local `GameSaveFile` (an `PakSaveFile` that adds
  nothing). `handleResult__11PakSaveMenul` maps a screen's result code to the next action/screen; the others
  pick the screen that reports what happened (`UiManager::showScreenById__9UiManagerl(n)`).
- Strings: "NULL" (`D_800B6F50`, a header inline's literal), "PBOY.1", "MCLG", "M2LG", "SGF0",
  "LV1", "LGF1", "Paperboy"/"SGB4" (`buildSaveImage__11PakSaveMenu`'s save header).
- Data owned: `.rodata` the strings, `jtbl_800B6F78` (`handleResult__11PakSaveMenul`), `jtbl_800B7078`
  (`pollPak__11PakSaveMenul`), the local vtable copies `D_800B7090` (`_vt.12Unk_800B7090`) and
  `D_800B7128` (`_vt.12Unk_800B7128`); `.data` `sPakPollTime` (the poll timer).
- Types: `PakSaveMenu`, `PakSaveMenu_Save` (`include/types/game.h`), `GameSaveFile`,
  `GamePakManager` (`include/types/game_save_file.h`, `game_pak_manager.h`).
- Versions: identical code.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `askDeleteSave__11PakSaveMenu` | delete the save file first (modes 4/5) | NON_MATCHING tier 2 |
| `handleResult__11PakSaveMenul` | handle a screen's result code | NON_MATCHING tier 3 |
| `isPakUnreadable__11PakSaveMenu` | pak has files but no readable save | NON_MATCHING tier 2 |
| `isPakFull__11PakSaveMenu` | pak too full (free pages < 12 or 16 files) | NON_MATCHING tier 2 |
| `wasPakSwapped__11PakSaveMenu` | pak swapped (status 10) | NON_MATCHING tier 2 |
| `startMode__11PakSaveMenu` | open the screen that starts the mode | NON_MATCHING tier 2 |
| `loadGame__11PakSaveMenu` | load the game, go to "LV1" | NON_MATCHING tier 2 |
| `saveGame__11PakSaveMenu`, `startSave__11PakSaveMenu` | save the game (modes 5, 4) | NON_MATCHING tier 2 |
| `buildSaveImage__11PakSaveMenu` | build the save image (404 insns) | asm |
| `applySaveImage__11PakSaveMenu` | apply a loaded save image (325 insns) | asm |
| `touchPak__11PakSaveMenu` | touch the pak, return 1 | NON_MATCHING tier 1 |
| `checkPakForMenu__11PakSaveMenu`, `checkPakForLoad__11PakSaveMenu`, `checkPakForSave__11PakSaveMenu` | check the pak before mode 1 / 2-3 / 5 | NON_MATCHING tier 2 |
| `pollPak__11PakSaveMenul` | while busy, poll the pak every 500 ms, restart on a change | NON_MATCHING tier 2 |
| `rereadPak__11PakSaveMenu` | re-read the first pak | matching |
| `rereadPakStatus__11PakSaveMenu` | re-read it and remember its status | NON_MATCHING tier 2 |
| `getPak__11PakSaveMenu` | the first controller's pak file system | matching |
| `getPort__11PakSaveMenu` | the first controller's port | matching |
| `isPal__11PakSaveMenu` | `osTvType == OS_TV_PAL` | matching |
| `hasRoomForSave__11PakSaveMenuP13PakFileSystem` | room for the save file (13 pages) | NON_MATCHING tier 1 |
| `readSave__11PakSaveMenuPl` | read the save file; whether its magic is 12345 | NON_MATCHING tier 2 |
| `isPakReady__11PakSaveMenu` | `pakReady` | NON_MATCHING tier 2 |
| `notePakChange__11PakSaveMenul`, `ackPakChange__11PakSaveMenu` | unkC1C flag | matching |
| `shutdown__11PakSaveMenu` | shut down and delete the pak manager | matching |
| `init__11PakSaveMenu` | make the pak manager, reset the state | NON_MATCHING tier 1 (matches; layout) |
| `setReturnScreen__11PakSaveMenuPCc` | set the screen to return to | matching |
| `_._11PakSaveMenu`, `__11PakSaveMenu` | destructor, constructor | matching |
| `func_800E69BC`, `func_800E69D8` | local copies of `_._12Unk_800B7090`, `_._12Unk_800B7128` | asm (compiler-made) |

## Open questions
- Whole-TU matching: once the users of the local classes match, the compiler emits both local
  vtables and implicit destructors; `D_800B7090`/`D_800B7128` and `func_800E69BC`/`func_800E69D8`
  then become scope `static` "local copy" rows.
- The save image layout (`buildSaveImage__11PakSaveMenu`/`applySaveImage__11PakSaveMenu`): options, high scores and route
  progress; `PakSaveMenu_Save` only has the magic so far.

## Reported to the coordinator
- `Unk_801274A0` needs s32 fields at 0xA4 and 0xA8 (`loadGame__11PakSaveMenu` writes them through a raw
  offset until then).
- `PakFileSystem::vfunc3`/`SaveFileSystem::vfunc3` return `s32` (the state, or `vfunc2()` when it
  is 0; `startMode__11PakSaveMenu` tests the result); pak_file_system's inline definition changed to match (still
  matching).
- `InputRouter`: declared `s32 hasRumblePak__11InputRouter()`.
