# src/seg2/game_session — the game session (GameSession, part 2)

## Summary
- Purpose: `GameSession` (paperboy-n64 `GameData`), derived from main's `GameSessionBase`: the
  session SessionRunner makes per state. `vfunc16` (create__11GameSessionPCcl) creates ~25 subsystems
  (fields 0x10..0x70: directory stack, sound front end, `TrackObjManager` 0x2378, debug text, the
  `.OCB` object definitions `CHARDEFS.OCB`/`UIDEFS.OCB`/..., `LEVELS\GROUND.PGB`, the level
  table `LEVELS\EASY|MEDIUM|HARD.UDB` by difficulty, demos `demos\`, tracks
  `GAMEDATA\TRACKS\`); `vfunc17` (destroy__11GameSession) destroys them. Instance `gGameSession`.
- Strings: "NULL" first (a header inline's, unused), "GAMEDATA",
  "LEVELS\", "EMPTY", "IGUIDEFS", "LEVELMAP", "PAPER", "CINEMA", "MEMCARD", "UIDEFS", ".OCB",
  "CHARDEFS.OCB", "UI", the `.UDB` names, "demos\", "TRACK", "GAMEDATA\TRACKS\", "TRACKS",
  1023.0f, jtbl_800B1AC0.
- Types: `include/types/game_session.h` (fields named where the code shows them).

## Functions (ROM order)
Built `-O3`, whole. Source order: constructor, destructor, `func_800BFA8C`..`func_800BFA74` (the tail, reversed);
`GameSession_IsAOrStartHeld`, `create`, `destroy` are in place. The vtable is game_session_frame's: `runFrame` is the first
virtual the class declares (pal pads the frame TU's `.rodata` up to the 16-aligned "NULL" of this one).
| Function | What |
|---|---|
| `GameSession_IsAOrStartHeld` | controller 0 holds 0x3000000F or 0x3000000C |
| `create__11GameSessionPCcl` | creates the subsystems; the object definitions are `LEVELS\<level>.OCB` (the headline's level in state 3, "EMPTY" without a level; "CHARDEFS.OCB" when `GameSubContext::unk124`) plus the UI's `UI\<IGUIDEFS/LEVELMAP/PAPER/CINEMA/MEMCARD/UIDEFS>.OCB` by state; a demo (`unk168`) reads `demos\<name>` (Dmb_Read) and seeds `srand`; levels that load data get a "TRACK" object (dir `TRACKS\<level>`) set as the collision world; a chase camera follows `gPlayer` with the level's far clip |
| `destroy__11GameSession` | destroys them; leaving state 5 with `unk10` set flips the character and steps the difficulty; after state 3 with `GameSubContext::unk18` set loads the next headline page (or ends the cheat headline) |
| `func_800BFA74`..`func_800BFA8C` | four empty methods |
| `_._11GameSession`, `__11GameSession` | destructor, constructor |

- `GameSession_IsAOrStartHeld`: the two tests are in an inline helper that returns a `u8`; an `s32` one ends in `sltu`.
- `create`: `base`, the track's name, is declared at function scope after the demo's block: it takes that block's slot and keeps it.
- `destroy`: the progress fields go through the local `sub`; each input handler is read again before its `delete`.
- The drafts did the same as the ROM.

## Open questions
- `LevelDb::unk1C..unk24` and `unk34..unk3C` are two `Vec3f`s (the free camera's start position and direction), typed as six `s32`s; `gButtonLayout`/`gStickLayout` are one `InputHandler_Maps`.
- create builds `GAMEDATA\TRACKS\` in a buffer it never uses.
- `.data`: ":*" (`D_80125890`), then `gGameSession`, 1, 0, 0 (`D_80125898`..`D_801258A0`): nothing refers to any but `gGameSession`.

## Reported to the coordinator
- Renames: `_vt.11GameSession -> _vt.11GameSession`, `__11GameSession -> __11GameSession`,
  `_._11GameSession -> _._11GameSession`.
- `GameSessionBase::vfunc16(const char*, s32)` (the session is called with ("paperboy.udb", 1)).
- `Game_CloseArchives` (game_close_archives, M1) is passed `gGameSession` (an `GameSession*`); game_state_machine casts it.
