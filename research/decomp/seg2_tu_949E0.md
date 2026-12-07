# src/seg2/tu_949E0 — IdList, an unused list of ids

## Summary
- Purpose: `IdList`: ten words that `reset__6IdList` resets (three of them to -1) and a
  list of up to three ids (count at 0x38, ids from 0x3C). Its instance is `gIdList`. No code
  in the ROM calls any of its functions or reads `gIdList`.
- Data owned: `.data` `gIdList` (then `pad/seg2_80127324`).
- Types: `include/types/id_list.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `indexOf__6IdListl` | index of an id, -1 if absent | none | matching | |
| `add__6IdListl` | append an id | none | matching | |
| `reset__6IdList` | reset | none | matching | |
| `_._6IdList` | destructor | none | matching (alias) | `_._6IdList` |
| `__6IdList` | constructor (asm label) | none | matching | `__6IdList` |

## Reported to the coordinator
- Renames: `_._6IdList _._6IdList` (then drop the `.set` alias).
