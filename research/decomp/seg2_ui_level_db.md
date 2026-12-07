# src/seg2/ui_level_db — UiLevelDb, the level section with hazard scripts

## Summary
- Purpose: `UiLevelDb`, an `LevelDb` (level_db) that the six game states (cinema_state,
  level_state, pregame_state, front_end_state, memcard_state, paper_state) build, load, clear and delete.
  `load__9UiLevelDbPCcT1(dir, path)` pushes `dir` on the working directory (directory_stack), keeps it as the
  name at 0x4C, sets `unk0 = gObjectDescDb`, `unk48 = gUiManager`, reads `path` with the script
  reader (`Ldb_Read`, its third argument from `gGameState`'s slot 8), and, when that slot
  says so, `loadHazard__9UiLevelDb` reads `<TYPE>.LDB` for the level's hazard type
  (`getHazard__10LevelTableUc(gLevelTable, GameSubContext::unkE4)`: 1 ALIEN, 2 BRAIN, 3 DYNAMITE, 4 FLAG,
  5 FIRE, 6 ZOMBIE, 7 FROG, 9 MBOX, 10 ANIMAL; 0 and 8 none); then pops the directory.
  `vfunc1` hands its arguments to `buildElements__9UiManagerP12ObjectRecordl` (ui_manager) with `unk48`. Instance
  `gUiLevelDb`.
- Strings: the nine hazard names and `".LDB"`.
- Data owned: `.rodata` the literals, `jtbl_800B4A08`, `_vt.9UiLevelDb` (`_vt.9UiLevelDb`);
  `.data` `gUiLevelDb` (then `pad/seg2_80127534`).
- Types: `include/types/ui_level_db.h`; `include/types/game_state.h` defines S4's
  `gGameState` class (game_state) with just its vtable, for slot 8.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `loadHazard__9UiLevelDb` | load the hazard type's `.LDB` | here | matching | |
| `createObject__9UiLevelDbP12ObjectRecordl` | `vfunc1` | vtable | matching | |
| `clear__9UiLevelDb` | clear | game states | matching | |
| `load__9UiLevelDbPCcT1` | load (see above); the working directory comes through an inline getter | game states | matching | |
| `_._9UiLevelDb` | destructor | game states | matching (alias) | `_._9UiLevelDb` |
| `__9UiLevelDb` | constructor (asm label) | game states | matching | `__9UiLevelDb` |
| `getName__9UiLevelDbPc` | copy the name at 0x6C out | none | matching | |
| `setName__9UiLevelDbPCc` | set the name at 0x6C | none | matching | |
| `getWorld__9UiLevelDb` | `vfunc2`: `unk48` | vtable | matching | |
| `getInstance__9UiLevelDb` | static: the instance | none | matching | |

## Reported to the coordinator
- Renames: `_._9UiLevelDb _._9UiLevelDb`, `_vt.9UiLevelDb _vt.9UiLevelDb`.
- `GameState` (S4, game_state) defined here with its vtable only (slot 2 the destructor,
  slot 8 `isInGame__9GameState` returning s32): merge with S4's definition.
- Declarations added to other TUs' headers: `ui_manager.h` (`gUiManager`, `buildElements__9UiManagerP12ObjectRecordl`),
  `level_table.h` (`getHazard__10LevelTableUc`), `game_state.h` (`gGameState`).
