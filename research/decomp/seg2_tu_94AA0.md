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
- Asm (20): CC6C0 (load), CC924 (unload), CCAAC, CCC0C, CCD18, CCE40, CCF0C (sort the five best
  scores), CD03C, CD188, CD278, CD424, CD4AC, CD58C, CD6B0, CD6E8, CD74C, CD8D0, CD970, CD9C8,
  CDA14: they read GameSubContext::unk98 entries (`Unk_800CAFA0` 0x34/0xB8/0x143),
  `D_801274A0` (0x4/0xC/0x20[]/0x90..), `D_80128620` (0x22C..0x27C) or `D_80128720`
  (0xB05/0xB07/0xB14), whose classes I don't own.

## Reported to the coordinator
- Renames: `_vt.12Unk_800B4860 -> _vt.12Unk_800B4860`, `__12Unk_800B4860 -> __12Unk_800B4860`,
  `_._12Unk_800B4860 -> _._12Unk_800B4860`, `__12Unk_800CDEF0 -> __12Unk_800CDEF0`,
  `_._12Unk_800CDEF0 -> _._12Unk_800CDEF0`; S2's `__12Unk_800B47B0 -> __12Unk_800B47B0`,
  `_._12Unk_800B47B0 -> _._12Unk_800B47B0`, `D_800B47B0 -> _vt.12Unk_800B47B0`.
