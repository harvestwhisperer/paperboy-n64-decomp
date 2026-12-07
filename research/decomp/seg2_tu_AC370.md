# src/seg2/tu_AC370 — the front end's screen-name table

## Summary
- Purpose: `Unk_800E4044`, a 4-byte singleton the front-end state (`tu_89D80`,
  `Unk_800B1DD0::unk24`) makes: its constructor zeroes the count and publishes itself in
  `D_80128480`, the destructor clears that pointer. `func_800E3FA0` counts the screen table
  (`D_80128484` -> `D_801282C0`: `{id, name}` pairs ending with id 0x39), `func_800E3FD4(id)`
  returns a screen's four-letter name (or NULL). `func_800E3F90`/`func_800E3F98` are empty
  (called before deletion and after construction).
- Strings: `D_800B6DA0`, the screen names the table points at ("NCE0", "TOP", "TT1", "GMWM",
  "AA00", ... "EL00"); kept as an `INCLUDE_RODATA` stub because only the `.data` table uses them.
- Data owned: `.rodata` `D_800B6DA0`; `.data` `D_80128480` (the instance), `D_80128484` (the
  table pointer and two zero words). The table itself, `D_801282C0`, belongs here too (its
  entries point at this TU's strings) but its atlas `tu` is blank, so it sits in `tu_A80B0`'s
  `.data` piece (reported).
- Types: `include/types/unk_800E4044.h` (`Unk_800E4044`, `Unk_800E4044_Entry`).
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800E3F90` | empty | `Unk_800B1DD0::vfunc4` | matching | |
| `func_800E3F98` | empty | `Unk_800B1DD0::vfunc3` | matching | |
| `func_800E3FA0` | count the screen table | none in C yet | matching | |
| `func_800E3FD4` | screen name by id | `func_800DE8F4` (tu_A2C70) | matching | |
| `_._12Unk_800E4044` | deleting destructor: clears `D_80128480` | `Unk_800B1DD0::vfunc4` | matching (alias keeps the atlas name) | `_._12Unk_800E4044` |
| `__12Unk_800E4044` | constructor | `Unk_800B1DD0::vfunc3` | matching (asm label) | `__12Unk_800E4044` |

## Reported to the coordinator
- Renames: `_._12Unk_800E4044 _._12Unk_800E4044` (auto; the deleting destructor, then delete the
  `.set` alias in `tu_AC370.cpp`), `__12Unk_800E4044 __12Unk_800E4044` (auto; constructor).
- `D_801282C0`: atlas `tu` -> `src/seg2/tu_AC370` (then `tools/sect_split.py`).
- `tu_89D80.cpp`: the calls `func_800E3F98(unk24)`, `func_800E3F90(unk24)` and
  `_._12Unk_800E4044(unk24, 3)` became `unk24->func_800E3F98()`, `unk24->func_800E3F90()` and
  `delete unk24` (same code).
