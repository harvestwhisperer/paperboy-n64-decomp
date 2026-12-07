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
| `UiCmd_GoNextScreen` .. `UiCmd_ShowControls` | menu handlers on the hub's items (virtual calls through the common class's vtable; item +0x6C text block) and the high-score screens | asm: need R1's common class (`Unk_800B8DA0`), U1's `UiElement`/`UiManager` fields |
| `_._9UiCommand` | command destructor (empty) | NON_MATCHING tier 1: matches, needs `_._9UiCommand` |
| `__9UiCommand` | command constructor | matching |
| `run__17UiCommandRegistryPCcll` | runs a command (name, kind, arg) | matching |
| `find__17UiCommandRegistryPCcl` | finds a command | matching |
| `nextSlot__17UiCommandRegistry` | next slot (count up to 0x6F) | matching |
| `setKey__9UiCommandl`, `setKind__9UiCommandl`, `setName__9UiCommandPCc` | command: set key (+ handler), kind, name | matching |
| `UiCmd_SetDifficulty` | handler 0x6B: `gGameSettings` option (arg % 3), GameSubContext refresh | NON_MATCHING tier 1 |
| `UiCmd_ToggleCheatList` .. `UiCmd_RefreshN` | handlers (cheats list toggle, hub items, Controller Pak screens of pak_save_menu) | asm except `UiCmd_LoadGame` (matching) |
| `HighScore_AddName` | adds a name to a ten-entry high-score table | matching |
| `HighScore_Compare` | qsort comparator of high-score entries (descending) | matching |
| `UiCmd_FillTotalScore` .. `UiCmd_CountdownToDemo` | handlers (hub items, volume, level start) | asm except `UiCmd_SetMusicVolume` (music volume: matching) |
| `UiCmd_ResetAttract`, `UiCmd_ResetIdleTimer`, `func_800D966C` | GameSubContext timers/flags | matching |
| `UiCmd_PlayMusic1E`, `UiCmd_PlayMusic1D`, `UiCmd_PlayMusic1C` | play music track 0x1E/0x1D/0x1C | matching |
| `UiCmd_ShowPakDelete`, `UiCmd_PakDelete`, `UiCmd_PakAbortDelete` | controller_pak_menu actions on item "MCB0" | asm: controller_pak_menu (U3) has no header yet |
| `func_800D9770`, `func_800D97E4` | hub `unk3C` (0x2F/0x4E), GameSubContext state | asm: `UiManager::unk3C` |
| `func_800D9870`, `UiCmd_SetThrowAngle` | `gGameSettings` bytes 0x1E/0x1D | matching |
| `clearFlag__17UiCommandRegistry` | clears `unk8C4` | matching |
| `_._17UiCommandRegistry` | destructor (clears `gUiCommandRegistry`) | NON_MATCHING tier 1: matches, needs `_._17UiCommandRegistry` |
| `__17UiCommandRegistry` | constructor (sets `gUiCommandRegistry`) | matching |

## Reported to the coordinator
- Renames: `_._9UiCommand -> _._9UiCommand`, `_._17UiCommandRegistry -> _._17UiCommandRegistry`
  (then the game states' `_._17UiCommandRegistry(unk18, 3)` become `delete unk18`).
- `clearFlag__17UiCommandRegistry` is a method now; the calls in level_state, pregame_state, front_end_state, memcard_state,
  paper_state follow. Added `PakSaveMenu::loadGame__11PakSaveMenu` (game.h) and `setMusicVolume__12GameSettingsUc` (game_settings.h).
- Needed from other owners: `UiManager::unk3C`, `unk4C`, `unk54`, `unk5C`; the common
  class `Unk_800B8DA0` (R1) and `UiElement` (U1, item +0x6C text block: +0x37 name,
  +0x55 flag, +0x56/+0x6A captions); `PakSaveMenu::unkC10`; a controller_pak_menu header.
