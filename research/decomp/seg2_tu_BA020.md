# src/seg2/tu_BA020 — the list of tu_B8300's objects

## Summary
- Purpose: `Unk_800F1F80` (12 bytes: count, capacity, array; one instance `D_801286D0`, made by
  the game session's vfunc16 as `Unk_800B1938::unk40`) keeps tu_B8300's 0x90-byte objects
  (`Unk_800F1B78`), each knowing its slot (0x8A). `func_800F1C40` makes one in the next slot
  from the heap `D_801286D4` (set by main's tu_8660; seg3's free heap `D_801258DC` first);
  `func_800F1E1C` frees one and trims free slots off the end; `func_800F1EA0` frees all.
- Strings: none.
- Data owned: `.data` `D_801286D0` (the instance), `D_801286D4` (heap id, -1 when built).
- Types: `include/types/unk_800F1F80.h` (new); `include/types/unk_800F1B78.h` (stand-in for
  tu_B8300's class, R1's).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800F1C40` | add an object, give it `arg` (its 0x4) | 10 TUs (tu_BA380, tu_C2F00, tu_CA860, UI) | matching | |
| `func_800F1D78` | an object's rank among those with flag 0x800 (0xFF if absent) | none | matching | |
| `func_800F1E1C` | free one object | tu_A2C70, tu_BA380 | NON_MATCHING tier 1: matches; `delete` calls `_._12Unk_800F1B78` (still `_._12Unk_800F1B78`) | |
| `func_800F1EA0` | free all | tu_86D20 | NON_MATCHING tier 1: likewise | |
| `func_800F1F4C` | empty | tu_86D20 | matching | |
| `_._12Unk_800F1F80` | destructor (clears `D_801286D0`) | tu_86D20 | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800F1F80` |
| `__12Unk_800F1F80` | constructor (sets `D_801286D0`) | tu_86D20 | matching | `__12Unk_800F1F80` |

## Reported to the coordinator
- Renames: `_._12Unk_800F1F80 _._12Unk_800F1F80 auto`, `__12Unk_800F1F80 __12Unk_800F1F80 auto`;
  for tu_B8300 (R1): `_._12Unk_800F1B78 _._12Unk_800F1B78`, `__12Unk_800F1B78 __12Unk_800F1B78`.
- `unk_800F1B78.h` is a stand-in for R1's class.
