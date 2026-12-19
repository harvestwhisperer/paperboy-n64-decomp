# src/main/game_sub_context — GameSubContext, the game's progress state (paperboy-n64's name)

## Summary
- Purpose: the game state held in `GameContext` (one instance, `gGameSubContext`): current/next
  state (`unk0`/`unk4`, `advanceState__14GameSubContext` advances), 0x1C route/level entries (`unk98`,
  `LevelRecord`, 0x144 bytes each, bit flags at 0x13C, a rating at 0x140), which levels are
  open (`unk24[]`, recomputed by `updateUnlockedLevels__14GameSubContext` from the level table `gLevelTable`), the score
  total (`getScoreTotal__14GameSubContext`), lives/health (`unkFE`/`unkFF`, shown with `IHLT` via
  `setBar__8RoundHudUlUlPCc`), the title-sequence name (`unk1B0`: `TITLES`, `GAMEEND` after the last
  level), and the helper objects it creates (`unk9C`..`unkAC`). `init__14GameSubContext` reads up to 12
  bytes from `\GameData\nothing.txt` into `unk140` (slashes become dashes).
- Strings: `TITLES`, `NULL`, `PLAYER`, `\GameData\nothing.txt`, `GAMEDATA`, `IHLT`, `GAMEEND`.
- Built `-O3`: the constructor, `resetProgress`, `init`, `getScoreTotal`, `takeDamage` and `updateUnlockedLevels` are in place, the rest is
  the tail; `createHelpers` (`GAMEDATA`) is defined before `takeDamage` (`IHLT`). `getScoreTotal` and `takeDamage` are over the limit only with inline
  getters (the ones written are a guess). `.data`: `gGameSubContext`.
- Data owned: `.rodata` the strings, the compiler's local copy of `_vt.12Unk_80000AE0`
  (`D_80000770`, static), junk after (`pad/main_800007F8`).
- Types: `GameSubContext`, `GameSubContext_Sub` (three words cleared by an inline `clear()`;
  0x18C and 0x1A4), the objects it creates (`LevelRecord`, `GameSettings`, `CheatCodes`,
  `PakSaveMenu`, `DirectoryStack`, `HeadlineDb`, `RouteMap`) and the globals it reads
  (`Unk_801274A0`, `Unk_80127330`(+`_Entry`), `Unk_80128620`, `Player`(+`_Base`),
  `DispatchMessage`) in `include/types/game.h` (new, from paperboy-n64's `8EB0.cpp`).
- Versions: identical.

## Functions (ROM order)
All 30 match: `__14GameSubContext` (was a draft in paperboy-n64; matches with the
`GameSubContext_Sub::clear()` inline), `resetProgress__14GameSubContext`…`createHelpers__14GameSubContext`, `_._14GameSubContext`,
and `func_800091EC` (local copy of `GolFile`'s destructor). `finishLevel__14GameSubContext` passes
`GAMEEND` through a local pointer: with the literal as argument the compiler expands `strcpy`
inline (the constructor's `strcpy`s are expanded in the ROM, this one is a call).

## Open questions
- The `extern "C"` helpers on the seg2 objects (`release__10CheatCodes(CheatCodes*)`, ...) are
  likely their methods.
