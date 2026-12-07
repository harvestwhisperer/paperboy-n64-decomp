# src/seg2/tu_94AA0 — the level table and level loader (Unk_800B4860)

## Summary
- Purpose: `Unk_800B4860` (derived from S2's `.LDB` reader base `Unk_800B47B0`; instance
  `D_80127330`; the game session's unk48): the levels of a `LEVELS\*.UDB` (`Unk_800CDEF0`,
  0x5C bytes each: names, kind `unk24`, background colours), the current level's database
  (`levels\%s.LDB` / `.LDF`, func_800CC6C0), its score (`unk68` = sum of the eight counters
  `unk6C`..`unk88`, func_800CDBD4..func_800CDC98) and per-level tables in `.data`
  (`D_80127334`, `D_801273A4` f32[28], `D_80127414`).
- Strings: "Empty" (stub), "levels\", ".LDB", ".LDF"; 255.0f, then the vtable, then 45.0f and
  1023.0f.
- Types: `include/types/unk_800B4860.h` (replaces game.h's `Unk_80127330`/`_Entry`; tu_8EB0
  follows).

## Functions
- Matching (45): func_800CD398, CD56C, CD5D8, CD658, CD690, CD720 (qsort comparator), CD780,
  CD788, CD808, CD8A8, CDA50 (`vfunc1`), CDA70 (append a level, returns it), CDBC8,
  CDBD4..CDC98, CDCB4, CDCE0..CDD58, CDD64, CDD7C (`vfunc2`), CDD88, CDD94, CDDA4, and the level
  methods CDDB0 (a random entry of unk40), CDE04..CDE30, CDEF0 (constructor, asm label).
- NON_MATCHING tier 1 (match, wait for names): CDB20 (destructor), CDB4C (constructor),
  CDE8C (level destructor).
- Pass 4 (the 20 left as asm): matching CCC0C (kind bonus), CCD18 (goal met), CCE40 (grade
  0..3), CCF0C (the five best scores), CD58C, CD6B0/CD6E8 (sum of best scores), CD8D0 (the
  measure `unk58`; also a `static inline` the others inline), CD970, CD9C8 (D_80128620 unlock
  flags 0x22C/0x230/0x234), CDA14 (difficulty gate). NON_MATCHING: CC924 (unload; tier 1,
  matches but calls `_._12Unk_800F79A8` as `_._12Unk_800F79A8`), CD03C, CD424, CD4AC, CD74C (tier 1),
  CC6C0 (load), CCAAC (level open: prerequisites in `D_80127334[28]`, -1 none), CD188, CD278
  (the settings record `Unk_800CE964::unk90`) (tier 2).
- `func_800CD8A8` returns the grade it stores (tu_97030 uses the result).
- `Unk_800CAFA0::unk4` is the round score (CD03C stores it; cast for now), not a pointer:
  `func_800CB040`/`func_800CB080` (tu_932C0) are methods of a stack object of tu_8BA90.
- `Unk_800F79A8` (D_80128720) is `Unk_800F79A8`: its constructor `__12Unk_800F79A8` stores
  D_80128720; 0xB28 bytes; `_._12Unk_800F79A8` its deleting destructor.

## Reported to the coordinator
- Renames: `_vt.12Unk_800B4860 -> _vt.12Unk_800B4860`, `__12Unk_800B4860 -> __12Unk_800B4860`,
  `_._12Unk_800B4860 -> _._12Unk_800B4860`, `__12Unk_800CDEF0 -> __12Unk_800CDEF0`,
  `_._12Unk_800CDEF0 -> _._12Unk_800CDEF0`; S2's `__12Unk_800B47B0 -> __12Unk_800B47B0`,
  `_._12Unk_800B47B0 -> _._12Unk_800B47B0`, `D_800B47B0 -> _vt.12Unk_800B47B0`.
