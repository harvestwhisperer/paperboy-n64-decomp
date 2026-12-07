# src/seg2/pgb_scb_reader — two table readers (ground_table's records, route's slots)

## Summary
- Purpose: two `GolBinParser` readers of files named by their caller.
  `Pgb_Read(path)` (called by ground_table's `load__11GroundTablePCc`) sizes the record table
  `gGroundTable` (`allocEntries__11GroundTableUl`) and fills each 0x2C-byte record (`getEntry__11GroundTableUl(i)`): tokens
  0x28 name and word, 0x29 second name, 0x2A/0x2B/0x2C/0x2E/0x2F floats, 0x2D a flag.
  `Scb_Read(path)` (called by route's `load__5RoutePCc`) fills `gRoute`'s slots
  (`addHouse__5Route` hands out the next one): an optional leading vector (0x2F), then per slot a
  name (`setName__5HousePCc`), `[n]` (key, value) pairs (`addKey__5HousePCcl`) and an optional vector
  (0x2E) copied to the slot's 0x14.
- Data owned: `.rodata` `jtbl_800B4530` (`literal`).
- Types: placeholders for other owners' classes, with only the members used here:
  `include/types/ground_table.h` (S3's ground_table table and its `GroundType` record),
  `include/types/route.h` (route's object at `gRoute` and its slot).
- The TU notes said "possible cut before Scb_Read": both are readers of the same shape and
  their .rodata is one jump table; no evidence either way, kept whole.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Pgb_Read` | read ground_table's records | ground_table | matching | |
| `Scb_Read` | read route's slots | route | matching | |

## Reported to the coordinator
- Placeholder types to merge with their owners': `GroundTable`/`GroundType` (S3, ground_table),
  `Route`/`_Entry` (route). Declarations added: `ground_table.h` (`gGroundTable`),
  `player.h` (`gRoute`).
