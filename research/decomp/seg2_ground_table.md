# src/seg2/ground_table — GroundTable, a name-indexed table

## Summary
- Purpose: `gGroundTable`, a table of `GroundType` entries (two 8-character names and
  parameters) read by `Pgb_Read` (pgb_scb_reader, its file's tags 40-47); collision_world_object links each
  material of a track object to the entry of the material's name (`GolMaterial::unk10`).
- Data owned: `.rodata` 1.0, 10.0, 30.0 literals (then junk, `pad/seg2_800BBA8C`); `.data`
  `gGroundTable` (then junk, `pad/seg2_80129054`). The TU is complete: its object carries them.
- Types: `GroundTable`, `GroundType` (`include/types/ground_table.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `__10GroundType` | entry constructor | matching (asm label) |
| `getEntry__11GroundTableUl` | entry by index | matching |
| `findByName__11GroundTablePCc` | entry by name (`strnicmp`, 8) | matching |
| `freeEntries__11GroundTable` | frees the entries | matching |
| `allocEntries__11GroundTableUl` | allocates n entries | matching |
| `load__11GroundTablePCc` | reads the table (`Pgb_Read`) | matching |
| `_._11GroundTable`, `__11GroundTable` | destructor, constructor | matching (aliases) |

## Reported to the coordinator
- Renames: `_._11GroundTable -> _._11GroundTable`, `__11GroundTable -> __11GroundTable`.
- New header `src/seg2/pgb_scb_reader.h` (S2's TU) declaring `Pgb_Read`.
