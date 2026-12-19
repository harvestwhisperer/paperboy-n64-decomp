# src/seg2/game_settings — the game settings (GameSettings)

## Summary
- Purpose: `GameSettings` (0xC0 bytes, no vtable; paperboy-n64 `ObjA8`, and the `ObjF` at
  `gGameSettings`, which pass 3 had as `Unk_801274A0`: one class). `GameSubContext::init__14GameSubContext`
  makes it (`unkA8`), its constructor sets `gGameSettings = this`. It holds the sound and music
  volumes (setters pass them on to the sound player `gSfxPlayer` and the music player
  `gMusicPlayer`), the difficulty (0..2; `setDifficulty__12GameSettingsl` loads `LEVELS\EASY.UDB`/`MEDIUM.UDB`/
  `HARD.UDB` with `Udb_Read` unless `GameSubContext::unk0` is 5), the player's name
  ("PLAYER"), `unk18` (0/1: which animations `applyCharacterAnims__12GameSettings`/`blendCharacterAnims__12GameSettings` give the "BY" and
  "BYWV" UI models), a per-level byte with overrides in `gLevelZoomOverrides[0x1C]` (-1: none), and
  `unk1D` (overridden by `gCheatCodes`'s flags 0x268..0x274 in `getThrowAngle__12GameSettings`).
- Strings: "NULL" (head of `.rodata`, used by no function: a header's inline literal), "PLAYER" (the constructor's, defined ahead of `applyCharacterAnims`), "BY", "BYWV" (literals of `applyCharacterAnims__12GameSettings`), the three `.UDB` paths.
- Data owned: `.rodata` above; `.data` `gSecondsPerSubscriber`, `gPerfectTimeBonus`, `gDeliveryTimeBonus` (words the
  `.UDB` reader `Udb_Read` sets), `gGameSettings` (the instance), `gLevelZoomOverrides` (s8[0x1C], the
  per-level overrides). `D_8012749C` (0) is a word
  between them that nothing refers to.
- Types: `GameSettings`, `RoundSummary` (its 0x14-byte member at 0x90), `Unk_800CE8FC` (only an
  empty destructor) in `include/types/game_settings.h`, included by `game.h`.
- Versions: identical.

## Functions (ROM order)
Built `-O3`, whole: the two character functions are in place, all the others are the tail in reverse source order
(`getCameraZoom`, `setCameraZoom`, the constructor, ... first in the source, `setSfxVolume` last).
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `applyCharacterAnims__12GameSettings` | in game mode 1: sets the animation 0xBD (`unk18` 0) or 0xBF (1) on the "BY" and "BYWV" UI objects' models | game_sub_context, pak_save_menu | matching (`setModelAnim` helper: `GameObject::obj` as `AnimWorldObject`, its `data` token list) | |
| `blendCharacterAnims__12GameSettings` | the same with 0xC0/0xBD (0xBE/0xBF), also setting the blend animation and flags of the model | ui_option_item | matching (one `s32 anim` for the function, set from the `u8` of `indexOf`) | |
| `setSfxVolume__12GameSettingsUc` | sets the sound effects' volume | ui_commands, pak_save_menu | matching | |
| `setMusicVolume__12GameSettingsUc` | sets the music's volume | ui_commands, pak_save_menu | matching | |
| `getThrowAngle__12GameSettings` | `unk1D` or the value a `gCheatCodes` flag forces | ui_commands, pak_save_menu, player, model_effect | matching | |
| `setDifficulty__12GameSettingsl` | sets the difficulty, loads its `.UDB` | game_session_frame, game_session, game_sub_context, ... | matching | |
| `setGirl__12GameSettingsl` | sets `unk18` | game_session, cinema_state, game_sub_context, ... | matching | |
| `_._12GameSettings` | destructor (clears `gGameSettings`) | game_sub_context | matching | |
| `setName__12GameSettingsPCc` | copies the player's name | game_sub_context, pak_save_menu, menu_name_entry | matching | |
| `_._12Unk_800CE8FC` | an empty destructor of a class nothing else shows | none | matching (alias of `_._12Unk_800CE8FC`) | `_._12Unk_800CE8FC` |
| `__12RoundSummary` | `RoundSummary`'s constructor | the constructor | matching | `__12RoundSummary` |
| `clear__12RoundSummary` | clears an `RoundSummary` | constructor, game_sub_context | matching | |
| `__12GameSettings` | constructor | game_sub_context | matching | |
| `setCameraZoom__12GameSettingsUcSc` | sets the per-level byte (level `index`'s override, else the default) | game_sub_context, chase_camera, pak_save_menu | matching | |
| `getCameraZoom__12GameSettingsSc` | gets it | chase_camera, ui_manager, pak_save_menu | matching | |

## Open questions
- `_._12Unk_800CE8FC` stands between `setName` and `__12RoundSummary`, so its source place is right after `RoundSummary`'s
  constructor: it is probably `RoundSummary::~RoundSummary()`. Under `-O3` `~GameSettings` inlines an empty destructor, so
  nothing calls it (proposed: `_._12RoundSummary`, and the stand-in class goes).
- `gCheatCodes` is an `CheatCodes` (its constructor in cheat_codes stores `this` there), so
  `Unk_80128620` (game.h) is that class.

## Reported to the coordinator
- Renames: `_._12Unk_800CE8FC -> _._12Unk_800CE8FC`, `__12RoundSummary -> __12RoundSummary` (auto).
- `Unk_80128620` (game.h, unowned) gained `unk268`..`unk274` after its last field; it is
  `CheatCodes` (U2's cheat_codes).
