# src/seg2/level_db — LevelDb, base of the script-built level sections

## Summary
- Purpose: `LevelDb`, a 0x48-byte abstract class: a word, six heap strings (0x4..0x18) that
  the script reader `Ldb_Read` (ldb_reader) sets through the setters here, nine more words and
  two pure virtuals. Derived classes: level_table (`__10LevelTable`), world_level_db (`WorldLevelDb`),
  ui_level_db (`__9UiLevelDb`); their `clear` methods call `clearStrings__7LevelDb`.
- Data owned: `.rodata` `D_800B47B0`, the compiler's local copy of `_vt.12Unk_800B47B0` (all
  pure virtuals: no key function), then junk (`pad/seg2_800B47C8`, `"Map:"`).
- Types: `include/types/level_db.h`. The destructor is not virtual.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `clearStrings__7LevelDb` | frees strings 0x4..0x14 and clears 0x0..0x18 (string 0x18 leaks) | level_table, world_level_db, ui_level_db | matching | |
| `func_800CAC90` | `unk18 = strdup(s)` | none | matching | |
| `setTextureFile__7LevelDbPCc` | `unk14 = strdup(s)` | `Ldb_Read` | matching | |
| `setDate__7LevelDbPCc` | `unk10 = strdup(s)` | `Ldb_Read` | matching | |
| `setDescription__7LevelDbPCc` | `unkC = strdup(s)` | `Ldb_Read` | matching | |
| `setLevelName__7LevelDbPCc` | `unk8 = strdup(s)` | `Ldb_Read` | matching | |
| `setSourceFile__7LevelDbPCc` | `unk4 = strdup(s)` | `Ldb_Read` | matching | |
| `_._7LevelDb` | destructor | derived destructors | NON_MATCHING tier 1 (matches; needs its rename) | `_._7LevelDb` |
| `__7LevelDb` | constructor (asm label) | derived constructors | matching | `__7LevelDb` |

## Open questions
- `clearStrings__7LevelDb` never frees `unk18` (set only by the uncalled `func_800CAC90`).

## Reported to the coordinator
- Renames: `_._7LevelDb _._7LevelDb`; `D_800B47B0` is a static local copy (could be
  `_vt.12Unk_800B47B0`); optionally `__7LevelDb __7LevelDb`.
