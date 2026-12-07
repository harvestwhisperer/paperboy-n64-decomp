# src/seg2/session_runner — the state's scene object (SessionRunner)

## Summary
- Purpose: the 0xC-byte object Game_RunState makes per state (`gSessionRunner` its instance):
  starts the game session (`GameSession`, `vfunc16("paperboy.udb", 1)` in directory
  "GameData"), runs its frame (`vfunc18`), ends it (`vfunc17`, delete).
- Strings: "GameData", "paperboy.udb" (literals; 3 zero bytes after them, `RODATA_JUNK`, then
  `pad/seg2_800B1B1C`).
- Types: `include/types/session_runner.h` (fields `sub`, `session`, `child`).

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `end__13SessionRunner` | end: session vfunc17, delete it | matching | |
| `run__13SessionRunner` | session vfunc18 | matching | |
| `begin__13SessionRunnerP14GameSubContext` | start: new session, its vfunc16 | matching | |
| `_._13SessionRunner` | destructor | NON_MATCHING tier 1: matches, waits for its name | `_._13SessionRunner` |
| `__13SessionRunner` | constructor | matching (asm label) | `__13SessionRunner` |

## Reported to the coordinator
- Renames: `__13SessionRunner -> __13SessionRunner`, `_._13SessionRunner -> _._13SessionRunner` (game_state_machine
  then deletes it with `delete`).
