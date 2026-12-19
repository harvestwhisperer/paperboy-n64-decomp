# src/seg2/ui_commands — the UI's command registry and its handlers

## Summary
- Purpose: `UiCommandRegistry` (0x8D8 bytes, one instance `gUiCommandRegistry`, made by every game state):
  up to 0x70 named UI commands (`UiCommand`: name, kind, key, handler). A command's key
  selects its handler from `gUiCommandHandlers` (`.data`, 41 `{key, handler}` pairs, keys 0x68..);
  `run__17UiCommandRegistryPCcll` runs a command by name and kind (called from the menus: ui_command_item, ui_manager,
  controller_pak_menu, ui_option_item, ui_model_item, ui_caption, seg3). Most of the TU's functions are those
  handlers: menu actions on the UI hub (`gUiManager`, its items found by name through
  `gObjectNameTable->find__15ObjectNameTablePCc`), the high-score screens ("OHT1".."OHTA", "NHT1".."NHTA",
  "BHT1".."BHTA" with "%06d"/"NONE"; entries `HighScoreEntry` sorted by `HighScore_Compare`), music
  tracks 0x1C..0x1E, the music volume, level start ("LV1"), the cheats list.
- Strings: the screen/item names above, "DID1".."DID3", "NGGO", "GMWM", "YSC1"..., "SDLS",
  "SDSW", "GWC4", "%d", "BHB4", "NHB4", "SDLM", "SND", "SE3", "SE4", "CCPT", "LE%dE"...
- Data owned: `.data` `gHeadlineDb` (the headlines, headline_db's), `gPakSaveMenu` (pak_save_menu's
  `PakSaveMenu`), `gNextLevelIndex`.., `gNextLevelName` ("NULL"), `gUiCommandRegistry`, `gUiCommandHandlers`.
- Types: `include/types/ui_command_registry.h` (`UiCommandRegistry`, `UiCommand`,
  `UiCommand_Handler`, `HighScoreEntry`).
- Versions: identical code.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `UiCmd_GoNextScreen` | leaves the focused item, enters "NGGO" (after "DID1".."DID3") or "GMWM" | NON_MATCHING tier 3 |
| `UiCmd_FillScoreScreen` | the score screen: level name "YSC1", score "YSC3", player "YSC4" | NON_MATCHING tier 2 |
| `UiCmd_FillHighScoresO` | overall table: each name's sum of best level scores, top five ("OHT1".., "OHT6"..) | NON_MATCHING tier 3 |
| `UiCmd_FillHighScoresN`, `UiCmd_FillHighScoresB` | the shown normal/bonus level's table (names, "%06d" scores, "NONE") | NON_MATCHING tier 3 |
| `UiCmd_NextLevelB`, `UiCmd_PrevLevelB`, `UiCmd_NextLevelN`, `UiCmd_PrevLevelN` | step the high-score screens to the next/previous bonus (kind != 0) or normal level, wrapping; select the arrow item | NON_MATCHING tier 3 |
| `UiCmd_FillLevelNameN` | the normal level's name on "NHB4" (drawn once on "DUMY") | NON_MATCHING tier 2 |
| `UiCmd_OpenSoundMenu` | "SND" idles, "SDSW" turns, the sliders "SDSE"/"SDM" take the volumes | NON_MATCHING tier 2 |
| `UiCmd_ShowControls` | selects a button layout (0..3), shows each button's action | NON_MATCHING tier 3 |
| `_._9UiCommand` | command destructor (empty) | NON_MATCHING tier 1: matches, needs `_._9UiCommand` |
| `__9UiCommand` | command constructor | matching |
| `run__17UiCommandRegistryPCcll` | runs a command (name, kind, arg) | matching |
| `find__17UiCommandRegistryPCcl` | finds a command | matching |
| `nextSlot__17UiCommandRegistry` | next slot (count up to 0x6F) | matching |
| `setKey__9UiCommandl`, `setKind__9UiCommandl`, `setName__9UiCommandPCc` | command: set key (+ handler), kind, name | matching |
| `UiCmd_SetDifficulty` | handler 0x6B: `gGameSettings` option (arg % 3), GameSubContext refresh | NON_MATCHING tier 1 |
| `UiCmd_ToggleCheatList` | toggles the focused cheat | matching |
| `UiCmd_OpenLevelEntry` | focus to "LE<n>E" of the list "LBX1"'s selection | NON_MATCHING tier 2 |
| `UiCmd_ShowPakScreen` | back to pak_save_menu's return screen | matching |
| `UiCmd_FillLayoutChoice` | layout option "CCPT" (literal of `layoutChoice`, placed before ShowControls) | matching |
| `UiCmd_FillAngleSliders` | sliders "SE3"/"SE4" | NON_MATCHING tier 2 |
| `UiCmd_SelectSnd`, `UiCmd_SelectSdlm`, `UiCmd_SelectSdls` | the item's vfunc75 | NON_MATCHING tier 1: match; shared literals |
| `UiCmd_SaveGame` | `startSave`/`saveGame` by mode 4/5 | NON_MATCHING tier 2 |
| `UiCmd_ShowSdlm`, `UiCmd_ShowSdls` | item idles, "SDSW" turns (0xBA/0xBB) | NON_MATCHING tier 2 |
| `UiCmd_FillLevelNameB` | bonus level's name on "BHB4" | NON_MATCHING tier 2 |
| `UiCmd_RefreshB`, `UiCmd_RefreshN` | redraw the tables of the shown (or next valid) level | NON_MATCHING tier 3 |
| `UiCmd_LoadGame` | load | matching |
| `HighScore_AddName` | adds a name to a ten-entry high-score table | matching |
| `HighScore_Compare` | qsort comparator of high-score entries (descending) | matching |
| `UiCmd_FillTotalScore` | total best score on "GWC4" | NON_MATCHING tier 1: matches; literals placed earlier |
| `UiCmd_SetMusicVolume` | music volume | matching |
| `UiCmd_LeaveSoundMenu` | stops the slider and the sounds, back to the screen's `unk150` | matching |
| `UiCmd_SetSfxVolume` | effects volume, sound 0x105 | matching |
| `UiCmd_CountdownToDemo` | idle countdown; at 0 the attract demo on the second level ("LV1") | NON_MATCHING tier 3 |
| `UiCmd_ResetAttract`, `resetIdleTimer__17UiCommandRegistry`, `func_800D966C` | GameSubContext timers/flags | matching |
| `UiCmd_PlayCreditsMusic`, `UiCmd_PlayTallyMusic`, `UiCmd_PlayMainUiMusic` | play music track 0x1E/0x1D/0x1C | matching |
| `UiCmd_ShowPakDelete`, `UiCmd_PakDelete`, `UiCmd_PakAbortDelete` | controller_pak_menu actions on "MCB0" (the TU's first literal, through the inline `pakMenu`) | matching |
| `func_800D9770` | UI result 0x2F | matching |
| `UiCmd_LeaveFrontEnd` | UI result 0x4E in state 1, else next state 1 (6, 5) | NON_MATCHING tier 2 |
| `func_800D9870`, `UiCmd_SetThrowAngle` | `gGameSettings` bytes 0x1E/0x1D | matching |
| `clearFlag__17UiCommandRegistry` | clears `unk8C4` | matching |
| `_._17UiCommandRegistry` | destructor (clears `gUiCommandRegistry`) | NON_MATCHING tier 1: matches, needs `_._17UiCommandRegistry` |
| `__17UiCommandRegistry` | constructor (sets `gUiCommandRegistry`) | matching |

## Reported to the coordinator
- Renames: `_._9UiCommand -> _._9UiCommand`, `_._17UiCommandRegistry -> _._17UiCommandRegistry`
  (then the game states' `_._17UiCommandRegistry(unk18, 3)` become `delete unk18`).
- `clearFlag__17UiCommandRegistry` is a method now; the calls in level_state, pregame_state, front_end_state, memcard_state,
  paper_state follow. Added `PakSaveMenu::loadGame__11PakSaveMenu` (game.h) and `setMusicVolume__12GameSettingsUc` (game_settings.h).
- Pass 8: `GameSubContext::pad16C` typed `char unk16C[12]` (a level name, CountdownToDemo).
- Literal order: "MCB0", "LV1", "SDLS", "SDSW", "GWC4", "%d", "SDLM", "SND", "CCPT" sit before the
  functions that use them: literals of small inline helpers (`pakMenu`, `layoutChoice` written);
  the others wait for their users to match. Rows `D_800B5E68`/`D_800B60A4` are scope `literal`.
