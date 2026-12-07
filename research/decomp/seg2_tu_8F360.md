# src/seg2/tu_8F360 — two table readers (tu_DB5B0's records, tu_BE2F0's slots)

## Summary
- Purpose: two `GolBinParser` readers of files named by their caller.
  `Pgb_Read(path)` (called by tu_DB5B0's `load__11GroundTablePCc`) sizes the record table
  `gGroundTable` (`allocEntries__11GroundTableUl`) and fills each 0x2C-byte record (`getEntry__11GroundTableUl(i)`): tokens
  0x28 name and word, 0x29 second name, 0x2A/0x2B/0x2C/0x2E/0x2F floats, 0x2D a flag.
  `Scb_Read(path)` (called by tu_BE2F0's `load__5RoutePCc`) fills `gRoute`'s slots
  (`addHouse__5Route` hands out the next one): an optional leading vector (0x2F), then per slot a
  name (`setName__5HousePCc`), `[n]` (key, value) pairs (`addKey__5HousePCcl`) and an optional vector
  (0x2E) copied to the slot's 0x14.
- Data owned: `.rodata` `jtbl_800B4530` (`literal`).
- Types: placeholders for other owners' classes, with only the members used here:
  `include/types/ground_table.h` (S3's tu_DB5B0 table and its `GroundType` record),
  `include/types/route.h` (tu_BE2F0's object at `gRoute` and its slot).
- The TU notes said "possible cut before Scb_Read": both are readers of the same shape and
  their .rodata is one jump table; no evidence either way, kept whole.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Pgb_Read` | read tu_DB5B0's records | tu_DB5B0 | matching | |
| `Scb_Read` | read tu_BE2F0's slots | tu_BE2F0 | matching | |

## Reported to the coordinator
- Placeholder types to merge with their owners': `GroundTable`/`GroundType` (S3, tu_DB5B0),
  `Route`/`_Entry` (tu_BE2F0). Declarations added: `tu_DB5B0.h` (`gGroundTable`),
  `tu_CA860.h` (`gRoute`).
