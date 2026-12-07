# src/seg2/tu_967F0 — the game settings (GameSettings)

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
- Strings: "NULL" (head of `.rodata`, used by no function: a header's inline literal, kept as a
  stub), "PLAYER" (a `static inline` helper defined before every function, so it comes ahead of
  "BY"), "BY", "BYWV", the three `.UDB` paths.
- Data owned: `.rodata` above; `.data` `gSecondsPerSubscriber`, `gPerfectTimeBonus`, `gDeliveryTimeBonus` (words the
  `.UDB` reader `Udb_Read` sets), `gGameSettings` (the instance), `gLevelZoomOverrides` (s8[0x1C], the
  per-level overrides). `extern` while stubs remain.
- Types: `GameSettings`, `RoundSummary` (its 0x14-byte member at 0x90), `Unk_800CE8FC` (only an
  empty destructor) in `include/types/game_settings.h`, included by `game.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `applyCharacterAnims__12GameSettings` | in game mode 1: sets the animation 0xBD (`unk18` 0) or 0xBF (1) on the "BY" and "BYWV" UI objects' models | tu_8EB0, tu_AC440 | asm: needs the UI object class (value of `gObjectNameTable`, built by `__11UiModelItem`; `unk5C` an `AnimWorldObject*` at 0x5C of a base from tu_BFF50/tu_AFA30) | |
| `blendCharacterAnims__12GameSettings` | the same with 0xC0/0xBD (0xBE/0xBF), also setting the blend animation and flags of the model | tu_B13E0 | asm: same | |
| `setSfxVolume__12GameSettingsUc` | sets the sound effects' volume | tu_9FDA0, tu_AC440 | matching | |
| `setMusicVolume__12GameSettingsUc` | sets the music's volume | tu_9FDA0, tu_AC440 | matching | |
| `getThrowAngle__12GameSettings` | `unk1D` or the value a `gCheatCodes` flag forces | tu_9FDA0, tu_AC440, tu_CA860, tu_E1CC0 | matching | |
| `setDifficulty__12GameSettingsl` | sets the difficulty, loads its `.UDB` | tu_85BC0, tu_86D20, tu_8EB0, ... | matching | |
| `setGirl__12GameSettingsl` | sets `unk18` | tu_86D20, tu_88A80, tu_8EB0, ... | matching | |
| `_._12GameSettings` | destructor (clears `gGameSettings`) | tu_8EB0 | matching | |
| `setName__12GameSettingsPCc` | copies the player's name | tu_8EB0, tu_AC440, tu_FE880 | matching | |
| `_._12Unk_800CE8FC` | an empty destructor of a class nothing else shows | none | matching (alias of `_._12Unk_800CE8FC`) | `_._12Unk_800CE8FC` |
| `__12RoundSummary` | `RoundSummary`'s constructor | the constructor | matching | `__12RoundSummary` |
| `clear__12RoundSummary` | clears an `RoundSummary` | constructor, tu_8EB0 | matching | |
| `__12GameSettings` | constructor | tu_8EB0 | matching | |
| `setCameraZoom__12GameSettingsUcSc` | sets the per-level byte (level `index`'s override, else the default) | tu_8EB0, tu_98F50, tu_AC440 | matching | |
| `getCameraZoom__12GameSettingsSc` | gets it | tu_98F50, tu_A2C70, tu_AC440 | matching | |

## Open questions
- `_._12Unk_800CE8FC` can't be `RoundSummary`'s destructor: the constructor builds that member, and
  `~GameSettings` would then call it.
- `gCheatCodes` is an `CheatCodes` (its constructor in tu_B00E0 stores `this` there), so
  `Unk_80128620` (game.h) is that class.

## Reported to the coordinator
- Renames: `_._12Unk_800CE8FC -> _._12Unk_800CE8FC`, `__12RoundSummary -> __12RoundSummary` (auto).
- `Unk_80128620` (game.h, unowned) gained `unk268`..`unk274` after its last field; it is
  `CheatCodes` (U2's tu_B00E0).
