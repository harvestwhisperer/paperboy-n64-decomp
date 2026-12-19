# Pass 21, worker G: notes

Read-only research; line numbers are those of the checkout before the coordinator's edits. The screens' texts quoted
here come from `UI.LDB` (`gol_bin.py dump`), following each screen's `Next` links.

## Wrong names (methods already named, or rows of other workers)

Not in `pass21_G_names.tsv`, whose `method` rows need a placeholder label.

| Now | Should be | Evidence |
|---|---|---|
| `PakSaveMenu::wasPakSwapped` | `isPakDamaged` | true on status 10 (`PFS_ERR_ID_FATAL`, which `tryInitAccessory` also returns when neither pak nor motor answers); its screens 1, 0x10, 0x1A, 0x2D, 0x30 (`AA00`, `BA00`, `CA00`, `DA00`, `EA00`) say "Controller Pak is damaged, corrupted or an unsupported device" |
| `PakSaveMenu::isPakUnreadable` | `isSaveMissing` | true when a readable pak has no "PBOY.1"; screens 0x12, 0x1C (`BC00`, `CC00`): "LOADING FAILED, NO VALID PAPERBOY FILE EXISTS" |
| `PakSaveMenu::startMode` | `repairPak` | calls `PakFileSystem::repair`, then shows "Repair successful" (8, 0x17, 0x21, 0x26, 0x34) or "Repair attempt failed" (5, 0x14, 0x1E, 0x27, 0x35) for the mode |
| `PakSaveMenu::askDeleteSave` | `overwriteSave` | runs on [YES] of "Overwrite existing file?" (`SGM1`, `EI00`): deletes "PBOY.1", then saves again; a failed delete shows "Error saving data" |
| `GameSubContext::setHelpPage` | `setHeadlinePage` | its one caller is `HeadlineDb::loadPage`, its one reader `Headline_LoadPage`; no help page exists |
| `GameSubContext::setLevelFlag`, `testLevelFlag`, `testLevelFlagAt`, `countLevelFlags` | `setCoinFound`, `isCoinFound`, `isCoinFoundAt`, `countCoins` | the bits are the level's three coins (`GameObject::dropCoin`, `CollisionGrid` with `S_COIN`, "You collected all 3 coins") |
| `LevelTable::addId`, `findId`, `countAcceptedIds` | `addCoinObject`, `findCoinObject`, `countFoundCoins` | called only with objects for which `hasCoin()` |
| `LevelTable::isScoredLevel` | `showsTargetArrow` (U's proposal too) | its one caller, `Player::render`, draws the arrow "RRAR" to `RouteMap::getNearestHouse`; it tests `RouteMap::unk60` (pause menu "Arrows: On") |
| `LevelSlotFlags::countFlag30`, `countFlag30Copy`, `countFlag31`, `LevelRecord::countMarked` | `countSubscribed`, `countSubscribedCopy`, `countUsed`, `countUsed` | follow the two bits' names |
| `gScreenShownTime` (ui_manager, U) | `gShownFrontEndScreen` | holds `GameSubContext::unk178`, a screen number, not a time |
| `gDemoScreens`, `gDemoScreenIndex` (ui_manager, U) | `gAutoRunSigns`, `gAutoRunIndex` | used only in the auto run (`unk10`), not in the demo |
| `CheatCodes::unk22C`, `unk230`, `unk234` (U) | e.g. `unlock12`, `unlock19`, `unlockAll` | `LevelTable::isUnlockedByCheat`: levels below 12, 19, 28 |

U's `UiCmd_SkipMovie`, `UiCmd_ReturnToLevelSelect` and `UiCmd_SetTurnSensitivity` agree with what is found here, and so do its names for the
copies in `UiLevelIntro` (`mapEye`, `mapAngle`, `miniMapOffset`, `mapScreenEye`).

Local names the field names leave behind: `unk130` and `unk8` in `PakSaveMenu::buildSaveImage`, `noFlags` in `Udb_Read` (the auto
run), `subscribers` in `round_hud.cpp` 342 and 637 (the health).

Keyword tables: LDB 0x99 `SkipMovie`, 0xA3 `ReturnToLevelSelect`, 0xA5 `SetTurnSensitivity`; HDB 0x37 `FirstCoin`, 0x38 `SecondCoin`
(keys 7 and 8; no file uses them).

## Type changes

| Class, offset | Now | Should be | Proof |
|---|---|---|---|
| `GameSubContext` 0x188 | `u32` | `f32` | every reader casts (`route_map.cpp` 101, `ui_level_intro.cpp` 130, `ui_round_results.cpp` 187); `applyLevelPlacement` stores `unk88.x` |
| `GameSubContext` 0x18C, 0x1A4 | `GameSubContext_Sub` | `Vec3f` | `route_map.cpp` 142, 146, 371, 469, 521 cast; stored from a `Vec3f` |
| `GameSubContext` 0x198 | `u8 pad198[12]` | `Vec3f` | `route_map.cpp` 150, 634, 641, 698 cast; not cleared by the constructor |
| `GameSubContext` 0x1B0 | `char[7]`, `pad1B7`, `pad1B8[0x3F8]` | one `char[0x400]` | 0x1B0..0x5B0 is 0x400 bytes; `startLevel` copies a level's name into it (up to 8 characters and the end) |
| `GameSubContext` 0x110 | `char[5]` and `pad115[7]` | maybe `char[12]` | the two other names are 12 long; nothing proves it |
| `GameSubContext_Sub`, `UiLevelIntro_Pair` | structs of words | `Vec3f`, `Vec2f` | only used for the vectors above and `RouteMap` 0x648 |
| `GameSessionBase` 0x4 | `u8 pad4[4]` | `s32` | `runFrame` (`game_session_frame.cpp` 129, 134, 149) |
| `GameSession` 0x68 | `void*` | `ChaseCamera*` | every use casts |
| `GameSession` 0x7C | `s32` | `GolRenderDevice*` | a copy of `N64App::unk78` (also typed `s32` there: R1) |
| `LevelDb` 0x1C, 0x28, 0x34 | nine `s32` | `Vec3f cameraPos`, `cameraUp`, `cameraDir` | `Ldb_ReadPlacement` stores three vectors (position, direction, up); `GameSession::create` gives 0x1C and 0x34 to the free camera |
| `LevelTable` 0x90 | `s32[3]` | `GameObject*[3]` | `checkCoin`, `dropCoin`, `CollisionGrid` pass `(s32)obj` to `addId`/`findId` |
| `LevelRecord` 0x0, 0x140 | `s32`, `u32` | `s32` both | compared signed in `endRound`, `level_sign.cpp` 304, 509, `getScoreTotal`; `drawMedalResult` reads 0x0 unsigned |

`GameSubContext` 0x5DC is `LevelInfo*` already (done by the coordinator during this pass).

After the types: `GameSubContext_Sub::clear` stores the three words last to first, so a `Vec3f` version needs the same order in
the constructor. The `LevelDb` constructor stores 0x1C..0x24, 0x34..0x3C, 0x28..0x30.

`RoundClock::func_800CF644` is declared twice under one label (once with the session as an unused argument): name both, or declare
it once with the argument.

## Unifications

- `WorldLevelDb` and `UiLevelDb` have one layout after `LevelDb`: owner, name[0x20], base name (0x6C, `dbName`); nothing
  touches `WorldLevelDb::pad4C`.
- `IdList` is the same id list as `LevelTable` 0x8C/0x90 (`add`, `indexOf`, three ids), in a class nothing uses.
- `ObjectRecord_Props4` 0x78, 0x88, 0x8C, 0x94, 0xA4 are the sources of `mapEye`, `mapAngle`, the map offset, `miniMapOffset`,
  `mapScreenEye` (`applyLevelPlacement`); give them the same names.

## Wrong comments

- `src/seg2/ui_manager.cpp` 241, 896-899: not times and not attract mode. `unk178` is the front-end screen number: in the auto run "NEIG"
  gives 0x20 for screens 0, 2, 7, "SBTY" 0x26 for screen 2, and screen 5 (level select) selects the next level's sign.
- `src/seg2/round_hud.cpp` 336, 337: not "no subscriber left": the player's health is 0 (`unkFE`).
- `src/seg2/game_session.cpp` 341: state 5 is a level, not the in-game menu; `unk10` is the auto run.
- `src/seg2/game_object_manager.cpp` 236: `RoundClock::unk38` is the round's ending (4 or 9 s), not a cut scene.
- `include/types/round_clock.h`, `unk18` "or 9 on a kind-7 level": `update` keeps 9 only once the boss level's goal is met.
- `src/seg2/pak_save_menu.cpp` 90, 353, 396, 417: see the four methods under Wrong names. 504 and 542: mode 5 saves before
  quitting ("Save this game before quiting?"), mode 4 from the game menu ("Save Game").
- `include/types/game.h`, `PakSaveMenu::mode`: 1 the check before the main menu, 2 loading from the main menu (`MCLG`), 3 loading from
  the game menu (`M2LG`), 4 saving, 5 saving before quitting. `startMode` repairs the pak for the mode.
- `src/seg2/game_settings.cpp` 39, 53, `include/types/game_settings.h` 26: the "per-level byte" is the camera zoom preset. 202: `unk1D` is the
  throw angle, not per level. 106: the destructor is `RoundSummary`'s, not an unknown class's.
- `src/seg3/level_sign.cpp` 53-55: the first comment belongs to `beatenLevel` (coins, not flags), eight lines down.
- `src/seg2/level_table.cpp` 720, 745: coin objects; the arrow (see Wrong names). 265: kinds 2..7 leave `unk58` as it is.
- `src/seg2/camera_driver.cpp` 303, `src/seg2/collision_grid.cpp` 952: "differs: ..." is stale, both match.
- `src/seg2/headline_list.cpp` 53-57: key 1 is 100% of the subscribers served, key 2 a new gold medal, keys 7 and 8 the level's first
  and second coin found in the round, key 11 the level's goal met.
- `include/types/behavior_state.h` 6: the two words are the motion state's index and the animation token.

## Left unnamed

`GameSubContext` (14 of the 85):
- `unkB0`, `unk134`, `unk154`: set to 1 by a constructor, never read.
- `unkC4`, `unkD8`, `unkDC`, `unk13C`, `unk5C0`, `unk5F8`: only ever set to 0.
- `unkCC`, `unkD0`, `unk160`: only set by three cheat functions (`func_800E89F4`, `func_800E89E4`, `func_800E89A4`) that the cheat table lacks.
- `unk10C`: 1 when a level is picked, 0 when play resumes (the reverse of `unk108`), never read.
- `unk5B8`: set to 1 by `UiCmd_ResetAttract`, never read.

Others:
- `LevelTable::unk74` with `func_800CDC60`, `func_800CDD1C`, `LevelRecord::unk10`: two sources, kind 4 (Chase) and the medal points
  (`RoundHud::drawScore`), so `chaseScore` would be half wrong.
- `LevelTable::unk78` with `func_800CDC44`, `func_800CDD10`, `LevelRecord::unk14`: kind 5, which no level has.
- `LevelRecord::unk28` (0), `unkAC` (-1), `unkB0`, `unkB4`; `LevelSlotFlags_Slot::unkBits`; `GameSettings::unk8` (saved and loaded, never
  used, so `PakSaveMenu_Save::unk18` too), `unkB4`, `unkB8`: no reader with a meaning.
- `PakSaveMenu_SaveCheat::unk8`: take the name U gives `CheatEntry::unk4`.
- `LevelInfo::unk28` (UDB keyword 0x34, always 100), `LevelDb::unk18` and its setter `func_800CAC90`: never read, the setter never called.
- `RoundClock::unk0`, `unk4` (0x96), `unk40`, `unk50`, `unk54`; `DemoRecording::unk14`; `BehaviorState::unk4`; `FlagMask::unk0`, `unkC`;
  `GameSessionBase::unkC` and `func_80008294`; `GameSession::unk84`, `unk88` and `func_800BE914`: written, never read.
- `IdList` 0x0..0x24: the class is unused.
- `func_800BFA74`..`func_800BFA8C`, `func_800CB6E4`, `func_800CF5C0`, `func_800CF5FC`: empty bodies; only `func_800BFA74` is called
  (`runFrame`, after the wait for A or Start). `func_800091EC`, `func_800E69BC`, `func_800E69D8`: local copies.
- `D_80125890`..`D_801258A0`, `D_8012749C`, `D_801274D4`: nothing refers to them.
