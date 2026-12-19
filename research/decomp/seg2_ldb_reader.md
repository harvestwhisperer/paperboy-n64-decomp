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
  that entry (`FlagMask::testNext`).
- Strings: "NULL" (head, a header's inline literal).
- Types: `FlagMask` (`include/types/flag_mask.h`); the properties blocks are
  `ObjectRecord_Props1..7`.
- Built `-O3`; all but `Ldb_Read` match. The four list readers come first in the source, in reverse ROM order
  (SkipRecords, Values, Placement, Colors); the rest is in place, `Ldb_ReadPropsName`/`Color`/`Hidden` because each
  of their six cases reads the properties block through an inline getter (limit 80 instructions, 240 insns; Hidden
  has 79/255 with a typed local per case).
- `Ldb_Read` (left): the record list is in `$s1` and its end in `$s2`, the ROM has them the other way round. The end
  has 3 weighted references over 15 instructions (priority 0.2), the list 6 over 21 (0.57); no wording found that
  gives the end the two more it needs without turning the loop round or touching the list's.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Ldb_ReadProps` | properties block entry `slot` (makes the block first: type by slot) | `Ldb_ReadObject` | matching | |
| `Ldb_ReadPropsName` | caption text (types 1..6) | `Ldb_ReadObject` | matching | |
| `Ldb_ReadPropsColor` | colour (types 1..6) | `Ldb_ReadObject` | matching | |
| `Ldb_ReadPropsHidden` | hidden flag (types 1..6) | `Ldb_ReadObject` | matching | |
| `Ldb_ReadPaths` | paths: anchoring, closure, type/tension, nodes | `Ldb_ReadObject` | matching | |
| `Ldb_ReadSpheres` | spheres: anchoring, radius, position | `Ldb_ReadObject` | matching | |
| `Ldb_ReadDataBlocks` | named byte blocks (`GroupDef`) | `Ldb_ReadObject` | matching | |
| `Ldb_ReadObject` | the object list; returns the number of objects | `Ldb_Read` | matching | |
| `Ldb_ReadCommand` | UI command table (name, kind, key) | `Ldb_Read` | matching | |
| `Ldb_Read` | the database | ui_level_db, level_table, world_level_db | NON_MATCHING tier 1 (inlines Colors, Placement, SkipRecords) | |
| `Ldb_ReadColors` | UI colours (RGB, alpha 0) into `UiCommandRegistry` 0x8C5 | none (inlined) | matching | |
| `Ldb_ReadPlacement` | camera placement | none (inlined) | matching | |
| `Ldb_ReadValues` | values list | none (inlined into `Ldb_ReadObject`) | matching | `Ldb_ReadValues` (tentative: fills `ObjectRecord::values`) |
| `Ldb_SkipRecords` | skips `[n]` records | none (inlined) | matching | |

## Open questions
- The word at 0x801286C0 (a depth counter around `setUp`/`setDir`) has no atlas row: splat
  reads its `lui` as a plain constant. A data row there would name it.
- `UiCommandRegistry` 0x8C5 holds up to four byte-aligned `ColorRGBA` (`pad8C5`).
- `ObjectRecord_Props3::unk54` is an `f32` (written with a float here, read as one by
  ui_scroll_list).

## Reported to the coordinator
- `ObjectRecord::setId` takes an `s32` (the reader passes the int unmasked): declared so under its old name by an asm
  label; `setId__12ObjectRecordUc` -> `setId__12ObjectRecordl`.
- The word at 0x801286C0 (pal 0x801288D0): a row in world_collision (`src/seg2/world_collision`).
