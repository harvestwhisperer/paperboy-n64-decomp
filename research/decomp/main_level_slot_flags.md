# src/main/level_slot_flags — LevelSlotFlags, 32 flagged slots

## Summary
- Purpose: a small non-polymorphic class (`LevelSlotFlags`, named after its constructor): a word
  and 32 slots, each two 1-bit flags over a 30-bit value. Methods count the slots with either
  flag set. seg2's `LevelRecord` embeds one at 0xB8 (its constructor calls ours, and
  `level_record`/`level_table`/seg3 `level_sign` call the counters on it).
- Strings, data: none.
- Types: new `LevelSlotFlags`, `LevelSlotFlags_Slot` (`include/types/level_slot_flags.h`). The flag
  at bit 30 is a signed bitfield (tested `sll 1; bltz`), bit 31 unsigned.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `countSubscribed__14LevelSlotFlags` | counts slots with flag 30 | `countSubscribers__11LevelRecord`, `isTargetReached__10LevelTableUc`, `drawCounts__9LevelSignP14LevelSlotFlagsP11LevelRecordP9LevelInfol` | matching | |
| `countUsed__14LevelSlotFlags` | counts slots with flag 31 | `countUsed__11LevelRecord` | matching | |
| `countSubscribedCopy__14LevelSlotFlags` | the same as `countSubscribed__14LevelSlotFlags` | `getSubscriberCount__11LevelRecord` | matching | |
| `__14LevelSlotFlags` | constructor (asm label; mangled `__14LevelSlotFlags`) | `__11LevelRecord` | matching | `__14LevelSlotFlags` |

## Reported to the coordinator
- Rename `__14LevelSlotFlags __14LevelSlotFlags` (auto; the constructor's mangled name, atlas rule).
- `LevelRecord` (seg2) has an `LevelSlotFlags` member at 0xB8.
