# src/seg2/tu_8F360 — two table readers (tu_DB5B0's records, tu_BE2F0's slots)

## Summary
- Purpose: two `GolBinParser` readers of files named by their caller.
  `func_800C6F80(path)` (called by tu_DB5B0's `func_801133A0`) sizes the record table
  `D_80129050` (`func_8011330C`) and fills each 0x2C-byte record (`func_80113210(i)`): tokens
  0x28 name and word, 0x29 second name, 0x2A/0x2B/0x2C/0x2E/0x2F floats, 0x2D a flag.
  `func_800C7180(path)` (called by tu_BE2F0's `func_800F785C`) fills `D_80128720`'s slots
  (`func_800F7678` hands out the next one): an optional leading vector (0x2F), then per slot a
  name (`func_800F60D0`), `[n]` (key, value) pairs (`func_800F6698`) and an optional vector
  (0x2E) copied to the slot's 0x14.
- Data owned: `.rodata` `jtbl_800B4530` (`literal`).
- Types: placeholders for other owners' classes, with only the members used here:
  `include/types/unk_801133E8.h` (S3's tu_DB5B0 table and its `Unk_801131D0` record),
  `include/types/unk_800F79A8.h` (tu_BE2F0's object at `D_80128720` and its slot).
- The TU notes said "possible cut before func_800C7180": both are readers of the same shape and
  their .rodata is one jump table; no evidence either way, kept whole.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800C6F80` | read tu_DB5B0's records | tu_DB5B0 | matching | |
| `func_800C7180` | read tu_BE2F0's slots | tu_BE2F0 | matching | |

## Reported to the coordinator
- Placeholder types to merge with their owners': `Unk_801133E8`/`Unk_801131D0` (S3, tu_DB5B0),
  `Unk_800F79A8`/`_Entry` (tu_BE2F0). Declarations added: `tu_DB5B0.h` (`D_80129050`),
  `tu_CA860.h` (`D_80128720`).
