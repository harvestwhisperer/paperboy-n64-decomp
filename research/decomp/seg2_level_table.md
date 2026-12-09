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

## Functions
- Matching (45): LevelTable_InitFarClips, CD56C, CD5D8, CD658, CD690, CD720 (qsort comparator), CD780,
  CD788, CD808, CD8A8, CDA50 (`vfunc1`), CDA70 (append a level, returns it), CDBC8,
  CDBD4..CDC98, CDCB4, CDCE0..CDD58, CDD64, CDD7C (`vfunc2`), CDD88, CDD94, CDDA4, and the level
  methods CDDB0 (a random entry of unk40), CDE04..CDE30, CDEF0 (constructor, asm label).
- NON_MATCHING tier 1 (match, wait for names): CDB20 (destructor), CDB4C (constructor),
  CDE8C (level destructor).
- Pass 4 (the 20 left as asm): matching CCC0C (kind bonus), CCD18 (goal met), CCE40 (grade
  0..3), CCF0C (the five best scores), CD58C, CD6B0/CD6E8 (sum of best scores), CD8D0 (the
  measure `unk58`; also a `static inline` the others inline), CD970, CD9C8 (gCheatCodes unlock
  flags 0x22C/0x230/0x234), CDA14 (difficulty gate). NON_MATCHING: CC924 (unload; tier 1,
  matches but calls `_._5Route` as `_._5Route`), CD03C, CD424, CD4AC, CD74C (tier 1),
  CC6C0 (load), CCAAC (level open: prerequisites in `gLevelPrerequisites[28]`, -1 none), CD188, CD278
  (the settings record `GameSettings::unk90`) (tier 2).
- `updateGrade__10LevelTable` returns the grade it stores (round_clock uses the result).
- `LevelRecord::unk4` is the round score (CD03C stores it; cast for now), not a pointer:
  `setFlag__11LevelRecordll`/`testFlag__11LevelRecordl` (level_record) are methods of a stack object of ldb_reader.
- `Route` (gRoute) is `Route`: its constructor `__5Route` stores
  gRoute; 0xB28 bytes; `_._5Route` its deleting destructor.

## Reported to the coordinator
- Renames: `_vt.10LevelTable -> _vt.10LevelTable`, `__10LevelTable -> __10LevelTable`,
  `_._10LevelTable -> _._10LevelTable`, `__9LevelInfo -> __9LevelInfo`,
  `_._9LevelInfo -> _._9LevelInfo`; S2's `__7LevelDb -> __7LevelDb`,
  `_._7LevelDb -> _._7LevelDb`, `D_800B47B0 -> _vt.12Unk_800B47B0`.
