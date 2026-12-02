# src/seg2/tu_949E0 — Unk_800CC6AC, an unused list of ids

## Summary
- Purpose: `Unk_800CC6AC`: ten words that `func_800CC64C` resets (three of them to -1) and a
  list of up to three ids (count at 0x38, ids from 0x3C). Its instance is `D_80127320`. No code
  in the ROM calls any of its functions or reads `D_80127320`.
- Data owned: `.data` `D_80127320` (then `pad/seg2_80127324`).
- Types: `include/types/unk_800CC6AC.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800CC600` | index of an id, -1 if absent | none | matching | |
| `func_800CC62C` | append an id | none | matching | |
| `func_800CC64C` | reset | none | matching | |
| `_._12Unk_800CC6AC` | destructor | none | matching (alias) | `_._12Unk_800CC6AC` |
| `func_800CC6AC` | constructor (asm label) | none | matching | `__12Unk_800CC6AC` |

## Reported to the coordinator
- Renames: `_._12Unk_800CC6AC _._12Unk_800CC6AC` (then drop the `.set` alias).
