# src/seg2/tu_B48D0 — the `.OBB` holder's 12-byte element

## Summary
- Purpose: `Unk_800EC514` (12 bytes): two words the `.OBB` loader sets with
  `func_800EC530` (tu_8D9F0); the second is 0x27 (none) when built. Element of
  `Unk_800EC440::unk8` (tu_B38C0).
- Strings, data: none.
- Types: `include/types/unk_800EC514.h` (new).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800EC514` | destructor (empty) | tu_B38C0 `func_800EB860` | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800EC514` |
| `__12Unk_800EC514` | constructor | tu_B38C0 `func_800EC0B0` | matching | `__12Unk_800EC514` |
| `func_800EC528` | empty (called on each element before freeing) | tu_B38C0 | matching | |
| `func_800EC530` | set the two words | tu_8D9F0 | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800EC514 _._12Unk_800EC514 auto`, `__12Unk_800EC514 __12Unk_800EC514 auto`.
