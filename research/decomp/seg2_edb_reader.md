# src/seg2/edb_reader — the effect database reader (`Master.EDB`)

## Summary
- Purpose: `Edb_Read(path)` reads the effect database (effect_master loads "Master.EDB") with a
  `GolBinParser` into `gEffectDatabase`: sections of `[n]` records, each `{ 0x28 name ... }`,
  made with the database's `add*` by section: particles (0x27), type 1 (0x37), type 2 (0x3A),
  type 4 (0x3F), models (0x42), palette cycles (0x44), trails (0x49). Token 0x32 (a particle's
  colour) is read in 1/256 units (the literal is loaded once before the loop).
- Data owned: `.rodata` the 1/256 literal and the section/record jump tables.
- Types: the records of `include/types/*_record.h`.
- Versions: identical. The one function compiles to the same code at `-O2` and `-O3`; built `-O2`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Edb_Read` | the effect database | effect_master | matching | |

## Open questions
- Fields written as floats but typed `s32`: `EffectType1Record::unk24/unk28`,
  `EffectType2Record::unk34`, `ModelEffectRecord::unk28`, `TrailEffectRecord::unk6C`,
  `TrailEffectRecord_Item::unk4`. `ParticleEffectRecord` 0x24 is a token word (0x3C), not part of
  `unk20[8]`: its 0x20 is two words.
