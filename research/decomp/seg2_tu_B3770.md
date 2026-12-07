# src/seg2/tu_B3770 — a small byte array

## Summary
- Purpose: `TokenList` (8 bytes: a count, three bytes of inline storage, a data pointer):
  up to three bytes are kept in the object itself, more are allocated. The `.ODB` records
  (`OdbFile::unk8`, tu_8F080) size and fill one; tu_BCAA0 constructs/destroys them; many UI
  and seg3 TUs look values up with `indexOf__9TokenListl`.
- Strings, data: none.
- Types: `TokenList` in `include/types/odb_file.h` (fields and methods added).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `getAt__9TokenListl` | byte `i` | tu_CA860 | matching | |
| `_._9TokenList` | destructor (empty) | tu_BCAA0 | NON_MATCHING tier 1: matches; needs its atlas name | `_._9TokenList` |
| `__9TokenList` | constructor | tu_BCAA0 | matching | `__9TokenList` |
| `clear__9TokenList` | free (allocated storage only), count 0 | tu_BCAA0 | matching | |
| `indexOf__9TokenListl` | index of a value, 0xFF if absent | 10 TUs (UI, seg3, tu_C2F00) | matching | |
| `setAt__9TokenListlSc` | set byte `index` | tu_8F080 | matching | |
| `resize__9TokenListUc` | size to `count` (inline when < 4) | tu_8F080 | matching | |

## Reported to the coordinator
- The class is named after a method (`TokenList`, pass 3); by the naming rule it is
  `TokenList` (constructor). Class rename left to the coordinator (headers
  `odb_file.h`, `tu_8F080.cpp`).
- Renames: `_._9TokenList _._9TokenList auto`, `__9TokenList __9TokenList auto` (or
  with `TokenList` after the class rename).
