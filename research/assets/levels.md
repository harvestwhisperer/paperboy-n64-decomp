# Levels, game data and headlines (assets pass 1, worker L)

The format sections are in `docs/resources.md` ("Levels, game data, headlines"); this file keeps the
proposals and open questions of assets pass 1.

## Proposals (not made)

Code (atlas renames, all tentative):
- `LevelInfo` fields: `unk0` title, `unkC` track, `unk14` number, `unk18` unlockScore (and
  `getUnlockScore__9LevelInfo` → `getUnlockScore`), `unk20` startSubscribers (already has accessors),
  `unk24` kind, `unk30..unk38` grade thresholds, `unk40`/`unk3C` picks/pickCount, `unk44..unk50`
  bgColors.
- `ObjectRecord`: `unk9` id (and `setId__12ObjectRecordl` → `setId`), `unk4E` script (`setScript__12ObjectRecordPCc` →
  `setScript`), `unk4C`/`unk4D` poseAnim/poseTime, `unk48`/`unk4A` useFlags/useSubscribers
  (`GameObject::useFlags/unkCE` likewise), `unk70[4]` masks of paths/spheres/blocks/values.
- `ObjectDesc`: `unk8` script, `unk10` soundBank, `unk64` class, `unk9E`/`unk94` spawn name/count,
  `unk9A` brightness, `unk84` passThrough; `setScript__10ObjectDescPCc` → `setScript`.
- `LevelDb`: `unk4..unk14` sourceFile, levelName, description, date, textureFile (setters
  `func_800CAE0C..func_800CACDC`).
- `UI_LINK_BACK` (slot 2) is the screen entered on select (`handleAction` 0); the back link is
  slot 10. Proposed `UI_LINK_SELECT` = 2, `UI_LINK_BACK` = 10, and the other slots
  (4 up, 5 down, 6 left, 7 right, 8 list).
- `ObjectRecord_Props3` `unk54`/`unk58` rowSpacing/rowsShown; `Props4` `unk6C` level, `unk7C`
  (setStartPos) mapEye, `unk88` mapAngle + mapOffset, `unkA4` mapScreenEye; `Props6` `unk54`
  lineCount; `Props7` is the clear colour.
- `GroundType::id` id, `name2` effect.
- `DemoRecording::level/unk2C` level/seed, `DemoFrame::hold` hold, `unk10` stick; `DemoEvent`
  `unk0/unk4` code/time.
- `gLevelHudTypes` is the per-level HUD database type (type 9 MBOX on the town levels, 4 FLAG on
  the obstacle courses, 8 on the stunt levels): `gLevelHudTypes`, `getHazard` → `getHudType`.
- The four unnamed UI command handlers: `UiCmd_LeaveFrontEnd` (leaves the front end), `UiCmd_ReturnToLevelSelect`
  (result 0x2F), `UiCmd_SetTurnSensitivity` (`GameSettings::turnSensitivity`, beside `UiCmd_SetThrowAngle`),
  `UiCmd_SkipMovie` (`GameSubContext::skipMovie = 1`).

Shared files:
- `tools/assets/files.py` FORMATS: HDB is read by `Headline_LoadLists` and HLB by
  `Headline_LoadPage` (the table now says "HeadlineDb (headline.hdb)" / "HeadlineDb lists").
- `docs/assets.md`: add the kinds `levels`, `gamedata`, `headlines`.

## Open questions

- The OCB `Kind` values (1..9) and `0x78` values: used by the track-object code (asm); not named.
- What reads `House::position` (the SCB vector), `LevelDb` 0x1C/0x28/0x34 (the LDB camera), the
  `GroundType` floats and the UDB's `unk1C`, `unk28`, `unk2C`.
- Link slot 9 (0x82): which element follows it.
