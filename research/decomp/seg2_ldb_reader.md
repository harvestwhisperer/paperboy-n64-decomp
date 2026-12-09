# src/seg2/ldb_reader — the `.LDB` level database reader

## Summary
- Purpose: `Ldb_Read(path, section, link, arg)` reads a level database (`levels\<name>.LDB`,
  UI screens' `.LDB`) with a `GolBinParser` into a `LevelDb` section and the object record list
  (`gObjectRecordList`): UI colours (0x91) and commands (0x66) into `gUiCommandRegistry`, the
  camera placement (0x95, LevelDb 0x1C/0x34/0x28), five names (0x27..0x2C, LevelDb's
  `func_800CAC90`..`setSourceFile__7LevelDbPCc` setters; 0x2B is read and dropped), skipped records (0x2D) and
  the object list (0x33, which ends the read). With `link` it then links the descriptions
  (`ObjectDescDb::func_800F4D48`), and hands each new record to `LevelDb::createObject(rec, arg)`.
  Callers: ui_level_db (`link` 1 or `isInGame`), level_table, world_level_db.
- `Ldb_ReadObject` reads each object record's tokens until `}`: 0x34 kind, 0x36 name (the
  description, found by name and marked used), 0x37 position, 0x38 up, 0x39 direction (around a
  counter at 0x801286C0, inside world_collision's `.data` object, that the ROM reaches without a
  relocation), 0x3A position and orientation, 0x3B, 0x3C..0x3F bytes and a float, 0x40, paths
  (0x41), spheres (0x49), data blocks (0x4C), values (0x4D), flags (0x4F, with a byte for
  0x7000), variant (0x50), 0x4E/0x51 dropped, coin (0x52), and the properties block: link
  names by slot (0x56..0x5F, 0x82), the special blocks (0x61 options, 0x64, 0x65 start place,
  0x92 names, 0x93 colour, 0x6D caption timing), caption text (0x60), colour (0x6C), hidden
  (0x77).
- The lists (paths, spheres, data blocks, values) start with `[n] [mask]`: a set mask bit skips
  that entry (`LdbMask`, read with `LevelRecord::testFlag`).
- Strings: "NULL" (head, a header's inline literal), the keyword names of `.data`'s table
  (`D_800B26A0`, "Variables".."VAR_ALWAYSACTIVE", stub).
- Types: `LdbMask` (`include/types/ldb_mask.h`); the properties blocks are
  `ObjectRecord_Props1..7`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Ldb_ReadProps` | properties block entry `slot` (makes the block first: type by slot) | `Ldb_ReadObject` | NON_MATCHING tier 3 | |
| `Ldb_ReadPropsName` | caption text (types 1..6) | `Ldb_ReadObject` | matching | |
| `Ldb_ReadPropsColor` | colour (types 1..6) | `Ldb_ReadObject` | matching | |
| `Ldb_ReadPropsHidden` | hidden flag (types 1..6) | `Ldb_ReadObject` | matching | |
| `Ldb_ReadPaths` | paths: anchoring, closure, type/tension, nodes | `Ldb_ReadObject` | NON_MATCHING tier 2 | |
| `Ldb_ReadSpheres` | spheres: anchoring, radius, position | `Ldb_ReadObject` | matching | |
| `Ldb_ReadDataBlocks` | named byte blocks (`GroupDef`) | `Ldb_ReadObject` | matching | |
| `Ldb_ReadObject` | the object list | `Ldb_Read` | NON_MATCHING tier 3 | |
| `Ldb_ReadCommand` | UI command table (name, kind, key) | `Ldb_Read` | matching | |
| `Ldb_Read` | the database | ui_level_db, level_table, world_level_db | NON_MATCHING tier 3 (inlines Colors, Placement, SkipRecords) | |
| `Ldb_ReadColors` | UI colours (RGB, alpha 0) into `UiCommandRegistry` 0x8C5 | none (inlined) | NON_MATCHING tier 2 | |
| `Ldb_ReadPlacement` | camera placement | none (inlined) | matching | |
| `Ldb_ReadValues` | values list | none (inlined into `Ldb_ReadObject`) | matching | `Ldb_ReadValues` (tentative: fills `ObjectRecord::values`) |
| `Ldb_SkipRecords` | skips `[n]` records | none (inlined) | NON_MATCHING tier 2 | |

## Open questions
- The word at 0x801286C0 (a depth counter around `setUp`/`setDir`) has no atlas row: splat
  reads its `lui` as a plain constant. A data row there would name it.
- `UiCommandRegistry` 0x8C5 holds up to four byte-aligned `ColorRGBA` (`pad8C5`).
- `ObjectRecord_Props3::unk54` is an `f32` (written with a float here, read as one by
  ui_scroll_list).

## Reported to the coordinator
- Renames: `Ldb_ReadValues -> Ldb_ReadValues` (tentative).
