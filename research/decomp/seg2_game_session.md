# src/seg2/game_session — the game session (GameSession, part 2)

## Summary
- Purpose: `GameSession` (paperboy-n64 `GameData`), derived from main's `GameSessionBase`: the
  session SessionRunner makes per state. `vfunc16` (create__11GameSessionPCcl) creates ~25 subsystems
  (fields 0x10..0x70: directory stack, sound front end, `TrackObjManager` 0x2378, debug text, the
  `.OCB` object definitions `CHARDEFS.OCB`/`UIDEFS.OCB`/..., `LEVELS\GROUND.PGB`, the level
  table `LEVELS\EASY|MEDIUM|HARD.UDB` by difficulty, demos `demos\`, tracks
  `GAMEDATA\TRACKS\`); `vfunc17` (destroy__11GameSession) destroys them. Instance `gGameSession`.
- Strings: the vtable comes first in `.rodata`, then "NULL" (inside the vtable stub), "GAMEDATA",
  "LEVELS\", "EMPTY", "IGUIDEFS", "LEVELMAP", "PAPER", "CINEMA", "MEMCARD", "UIDEFS", ".OCB",
  "CHARDEFS.OCB", "UI", the `.UDB` names, "demos\", "TRACK", "GAMEDATA\TRACKS\", "TRACKS",
  1023.0f, jtbl_800B1AC0.
- Types: `include/types/game_session.h` (fields named where the code shows them).

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `GameSession_IsAOrStartHeld` | controller 0 holds 0x3000000F or 0x3000000C | NON_MATCHING tier 2: last test becomes sltu | |
| `create__11GameSessionPCcl` | `vfunc16`: create the subsystems; the object definitions are `LEVELS\<level>.OCB` (the headline's level in state 3, "EMPTY" without a level; "CHARDEFS.OCB" when `GameSubContext::unk124`) plus the UI's `UI\<IGUIDEFS/LEVELMAP/PAPER/CINEMA/MEMCARD/UIDEFS>.OCB` by state; a demo (`unk168`) reads `demos\<name>` (Dmb_Read) and seeds `srand`; levels that load data get a "TRACK" object (dir `TRACKS\<level>`) set as the collision world; a chase camera follows `gPlayer` with the level's far clip | NON_MATCHING tier 3: logic complete, scheduling differs | |
| `destroy__11GameSession` | `vfunc17`: destroy them; leaving state 5 with `unk10` set flips the character and steps the difficulty; after state 3 with `GameSubContext::unk18` set loads the next headline page (or ends the cheat headline) | NON_MATCHING tier 3: 7 instructions short | |
| `func_800BFA74`..`func_800BFA8C` | four empty methods | matching | |
| `_._11GameSession` | destructor | NON_MATCHING tier 1: matches, waits for its name | `_._11GameSession` |
| `__11GameSession` | constructor | NON_MATCHING tier 1: matches, waits for the vtable's name | `__11GameSession` |

## Open questions
- `LevelDb::unk1C..unk24` and `unk34..unk3C` are two `Vec3f`s (the free camera's start position and direction), typed as six `s32`s; `gButtonLayout`/`gStickLayout` are one `InputHandler_Maps`.
- create builds `GAMEDATA\TRACKS\` in a buffer it never uses.

## Reported to the coordinator
- Renames: `_vt.11GameSession -> _vt.11GameSession`, `__11GameSession -> __11GameSession`,
  `_._11GameSession -> _._11GameSession`.
- `GameSessionBase::vfunc16(const char*, s32)` (the session is called with ("paperboy.udb", 1)).
- `Game_CloseArchives` (game_close_archives, M1) is passed `gGameSession` (an `GameSession*`); game_state_machine casts it.
