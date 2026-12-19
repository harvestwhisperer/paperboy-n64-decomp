# src/seg2/level_table — the level table and level loader (LevelTable)

## Summary
- Purpose: `LevelTable` (derived from S2's `.LDB` reader base `LevelDb`; instance
  `gLevelTable`; the game session's unk48): the levels of a `LEVELS\*.UDB` (`LevelInfo`,
  0x5C bytes each: names, kind `unk24`, background colours), the current level's database
  (`levels\%s.LDB` / `.LDF`, load__10LevelTablePCc), its score (`unk68` = sum of the eight counters
  `unk6C`..`unk88`, func_800CDBD4..func_800CDC98) and per-level tables in `.data`
  (`gLevelPrerequisites`, `gLevelFarClip` f32[28], `gLevelHudTypes`).
- Strings: "Empty" (stub), "levels\", ".LDB", ".LDF"; 255.0f, then the vtable, then 45.0f and
  1023.0f.
- Types: `include/types/level_table.h` (replaces game.h's `Unk_80127330`/`_Entry`; game_sub_context
  follows).

## Structure
Two `-O3` TUs (pass 14), both whole, data included:
- `level_table` (60 functions): `load` to `LevelTable_InitFarClips` in place, then the vtable, then the reversed tail
  from `isTargetReached` to `getLastGrade` (the getters are written first). The functions called and not inlined give the
  place of the large ones: they come after `calcRemaining` and before `updateGrade` and `getExtraScore`.
- `level_info` (`LevelInfo`'s 8 functions, 0x800CDDB0 on; cut without a pad, 16-aligned): LevelTable calls its
  three-instruction getters, which one `-O3` TU would inline.

The large functions read their globals and fields through inline getters: that is what gives the register copies
(`gGameSubContext`, the round summary) and keeps `calcGrade`, `beginRoundSummary` and `endRoundSummary` over the `-O3`
limit of 72.

## Functions
- `load`, `unload`, `isLevelOpen` (prerequisites in `gLevelPrerequisites[28]`, -1 none; kinds 0 and 7 by the total
  score, 1..6 by the flags of the level before), `addKindBonus`, `isGoalMet`, `calcGrade` (0..3), `enterHighScore` (the
  five best), `storeResults`, `beginRoundSummary`, `endRoundSummary` (the settings' `GameSettings::unk90`).
- `getExtraScore` returns 0; `updateGrade` returns the grade it stores (round_clock uses the result).
- `LevelRecord::unk4` is the round score (`storeResults` stores it; cast for now), not a pointer.
- `unload` calls `Route::finish` with a 0 it ignores; `GameSubContext::getScoreTotal` is called without an argument.

## Reported to the coordinator
- Renames: `_vt.10LevelTable -> _vt.10LevelTable`, `__10LevelTable -> __10LevelTable`,
  `_._10LevelTable -> _._10LevelTable`, `__9LevelInfo -> __9LevelInfo`,
  `_._9LevelInfo -> _._9LevelInfo`; S2's `__7LevelDb -> __7LevelDb`,
  `_._7LevelDb -> _._7LevelDb`, `D_800B47B0 -> _vt.12Unk_800B47B0`.
- Pass 14: `finish__5Routel -> finish__5Routel`, `getScoreTotal__14GameSubContext -> getScoreTotal__14GameSubContext`
  (both have asm labels until then).
