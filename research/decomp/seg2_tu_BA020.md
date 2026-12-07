# src/seg2/tu_BA020 — the list of tu_B8300's objects

## Summary
- Purpose: `ObjectRecordList` (12 bytes: count, capacity, array; one instance `gObjectRecordList`, made by
  the game session's vfunc16 as `GameSession::unk40`) keeps tu_B8300's 0x90-byte objects
  (`ObjectRecord`), each knowing its slot (0x8A). `add__16ObjectRecordListP10ObjectDesc` makes one in the next slot
  from the heap `gObjectRecordHeap` (set by main's tu_8660; seg3's free heap `gSeg3HeapId` first);
  `remove__16ObjectRecordListP12ObjectRecord` frees one and trims free slots off the end; `removeAll__16ObjectRecordList` frees all.
- Strings: none.
- Data owned: `.data` `gObjectRecordList` (the instance), `gObjectRecordHeap` (heap id, -1 when built).
- Types: `include/types/object_record_list.h` (new); `include/types/object_record.h` (stand-in for
  tu_B8300's class, R1's).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `add__16ObjectRecordListP10ObjectDesc` | add an object, give it `arg` (its 0x4) | 10 TUs (tu_BA380, tu_C2F00, tu_CA860, UI) | matching | |
| `coinRank__16ObjectRecordListP12ObjectRecord` | an object's rank among those with flag 0x800 (0xFF if absent) | none | matching | |
| `remove__16ObjectRecordListP12ObjectRecord` | free one object | tu_A2C70, tu_BA380 | NON_MATCHING tier 1: matches; `delete` calls `_._12ObjectRecord` (still `_._12ObjectRecord`) | |
| `removeAll__16ObjectRecordList` | free all | tu_86D20 | NON_MATCHING tier 1: likewise | |
| `func_800F1F4C` | empty | tu_86D20 | matching | |
| `_._16ObjectRecordList` | destructor (clears `gObjectRecordList`) | tu_86D20 | NON_MATCHING tier 1: matches; needs its atlas name | `_._16ObjectRecordList` |
| `__16ObjectRecordList` | constructor (sets `gObjectRecordList`) | tu_86D20 | matching | `__16ObjectRecordList` |

## Reported to the coordinator
- Renames: `_._16ObjectRecordList _._16ObjectRecordList auto`, `__16ObjectRecordList __16ObjectRecordList auto`;
  for tu_B8300 (R1): `_._12ObjectRecord _._12ObjectRecord`, `__12ObjectRecord __12ObjectRecord`.
- `object_record.h` is a stand-in for R1's class.
