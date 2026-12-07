# src/seg2/tu_B3770 — a small byte array

## Summary
- Purpose: `Unk_800EB3C8` (8 bytes: a count, three bytes of inline storage, a data pointer):
  up to three bytes are kept in the object itself, more are allocated. The `.ODB` records
  (`Unk_800C6CA0::unk8`, tu_8F080) size and fill one; tu_BCAA0 constructs/destroys them; many UI
  and seg3 TUs look values up with `func_800EB424`.
- Strings, data: none.
- Types: `Unk_800EB3C8` in `include/types/unk_800C6CA0.h` (fields and methods added).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800EB390` | byte `i` | tu_CA860 | matching | |
| `_._12Unk_800EB3C8` | destructor (empty) | tu_BCAA0 | NON_MATCHING tier 1: matches; needs its atlas name | `_._12Unk_800EB3C8` |
| `__12Unk_800EB3C8` | constructor | tu_BCAA0 | matching | `__12Unk_800EB3C8` |
| `func_800EB3D8` | free (allocated storage only), count 0 | tu_BCAA0 | matching | |
| `func_800EB424` | index of a value, 0xFF if absent | 10 TUs (UI, seg3, tu_C2F00) | matching | |
| `func_800EB46C` | set byte `index` | tu_8F080 | matching | |
| `func_800EB484` | size to `count` (inline when < 4) | tu_8F080 | matching | |

## Reported to the coordinator
- The class is named after a method (`Unk_800EB3C8`, pass 3); by the naming rule it is
  `Unk_800EB3C8` (constructor). Class rename left to the coordinator (headers
  `unk_800C6CA0.h`, `tu_8F080.cpp`).
- Renames: `_._12Unk_800EB3C8 _._12Unk_800EB3C8 auto`, `__12Unk_800EB3C8 __12Unk_800EB3C8 auto` (or
  with `Unk_800EB3C8` after the class rename).
