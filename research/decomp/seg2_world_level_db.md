# src/seg2/world_level_db — WorldLevelDb, a level section

## Summary
- Purpose: `WorldLevelDb`, an `LevelDb` (level_db) that paper_state's state builds, loads
  (`load__12WorldLevelDbPCcT1`: `unk0 = gObjectDescDb`, `unk48 = gGameObjectManager`, then the script reader
  `Ldb_Read`), clears and deletes. `vfunc1(arg)` asks `makeObject__17GameObjectManagerP12ObjectRecordl` (game_object_manager) for an
  object for `arg` and, if its 0x94 bit 5 is set, passes it `arg`'s bytes 0x4C/0x4D
  (`setPose__14ScriptedObjectUcUc`, scripted_object). Its one instance is `gWorldLevelDb` (read by seg3's ui_title_screen).
- Data owned: `.rodata` `_vt.12WorldLevelDb` (`_vt.12WorldLevelDb`, key function `vfunc1`, then junk
  `pad/seg2_800B4978`); `.data` `gWorldLevelDb` (then `pad/seg2_801274C4`).
- Types: `include/types/world_level_db.h`; `Unk_800CEAC0` (vfunc1's argument) and
  `Unk_800F252C` (makeObject__17GameObjectManagerP12ObjectRecordl's result), placeholders for other owners' types.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `createObject__12WorldLevelDbP12ObjectRecordl` | `vfunc1` (see above) | vtable | matching | |
| `clear__12WorldLevelDb` | clear (the base's strings) | paper_state | matching | |
| `load__12WorldLevelDbPCcT1` | load from a script | paper_state | matching | |
| `_._12WorldLevelDb` | destructor | paper_state | matching (alias) | `_._12WorldLevelDb` |
| `__12WorldLevelDb` | constructor (asm label) | paper_state | matching | `__12WorldLevelDb` |
| `getName__12WorldLevelDbPc` | copy the 8-character name at 0x6C out | none | matching | |
| `setName__12WorldLevelDbPCc` | set the name at 0x6C | none | matching | |
| `getWorld__12WorldLevelDb` | `vfunc2`: `unk48` | vtable | matching | |
| `getInstance__12WorldLevelDb` | static: the instance | none | matching | |

## Reported to the coordinator
- Renames: `_._12WorldLevelDb _._12WorldLevelDb`, `_vt.12WorldLevelDb _vt.12WorldLevelDb`.
- Declarations added to other TUs' headers: `player.h` (`gGameObjectManager`, `gObjectDescDb`),
  `game_object_manager.h` (new: `makeObject__17GameObjectManagerP12ObjectRecordl`), `scripted_object.h` (new: `setPose__14ScriptedObjectUcUc`).
