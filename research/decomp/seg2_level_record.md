# src/seg2/level_record — LevelRecord, GameSubContext's 0x1C entries

## Summary
- Purpose: `LevelRecord`, the 0x144-byte object `GameSubContext::unk98` holds 0x1C of
  (game_sub_context): the score (0x4), five named entries (`"NONE"` when built), an
  `LevelSlotFlags` slot table at 0xB8 and three queries on it.
- Strings: `"NONE"` (the entries' default name).
- Data owned: `.rodata` `D_800B47D0`, the `"NONE"` literal (scope `literal`), the rest of its
  word (`RODATA_JUNK`, version-specific) and junk (`pad/seg2_800B47D8`; us `"Map: On"`).
- Types: `LevelRecord`, `LevelHighScore` in `include/types/game.h`. The free-function
  declarations of `level_record.h` are now methods; game_sub_context's four calls follow.
- `setFlag`/`testFlag`, once read as methods of this class, are `FlagMask`'s (`src/seg2/flag_mask`, from 0x800CB040): its
  callers are the flag readers of ldb_reader and game_object_manager.
- Versions: only the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `countSubscribers__11LevelRecord` | `slots.unk0 ? slots.func_8004A620() : 0` | game_sub_context | matching | |
| `getSubscriberCount__11LevelRecord` | same with `countSubscribedCopy__14LevelSlotFlags` | game_sub_context | matching | |
| `countUsed__11LevelRecord` | same with `countUsed__14LevelSlotFlags` | none in asm | matching | |
| `_._11LevelRecord` | destructor | `delete[]` in game_sub_context | matching | |
| `__11LevelRecord` | constructor; the words before `slots` are member initialisers (stored before its constructor) | `new[]` in game_sub_context | matching | |
