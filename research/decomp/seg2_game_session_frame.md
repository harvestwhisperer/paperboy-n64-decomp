# src/seg2/game_session_frame — the game session's frame (GameSession, part 1)

## Summary
- Purpose: first part of the game session `GameSession` (vtable in game_session): `vfunc13`
  (runFrame__11GameSession: the pause menu, "PARG"/"PAGA"/"PAGM" UI items, "TUDY") and `vfunc14`
  (update__11GameSession: the session's per-frame work, a 110-case switch on the UI's commands,
  "Map: On/Off", "Arrows: On/Off", "SBTY", "SPNP", "TITLES"), the level start
  (startLevel__11GameSession) and accessors.
- Strings: "NULL" first (D_800B1700, used by no function here: a header's inline literal),
  "PARG", "PAGA", "PAGM", "TUDY", "TOP", "NMC0", "NMD0", ....
- Data: `.rodata` jtbl_800B1780 runs to 0x800B1938 in us: its last two words were split off
  as `D_800B1930` (us only; game_session's `.rodata` starts 8-aligned at its vtable, 0x800B1938).
  `.data` `gSelectedLevel`: one 0 word, then 12 bytes of junk (code).

## Functions (ROM order)
Built `-O3`, whole. `runFrame`, `update` and `startLevel` are in place, the small functions are the tail in reverse source
order.
| Function | What | Status | Proposed name |
|---|---|---|---|
| `runFrame__11GameSession` | `vfunc13` (`GameSession::runFrame`): the session loop until `GameSubContext::unk100` or `unk4` ends it: input events (0 quit, 8 stop, 2 toggles the pause menu "PARG", its options "PAGA" arrows / "PAGM" map from `RouteMap::unk60`/`unk64`), the level title screen (`unk5F4`, closed by A/Start or after 5000 ms), vfunc14, the track's drawing; then `waitIdle` | matching | |
| `update__11GameSession` | `vfunc14`: the frame: dt (rush x2, waking /2, at most 100 ms, 40 ms in demos), the child state, the UI's command (level pick, difficulty, Controller Pak results, pause menu, title screen "SPNP", "Map: On/Off", "Arrows: On/Off", results "SBTY", music test), then the subsystems; the round ends when the clock stops ("TITLES" cinema after a demo) | matching | |
| `startLevel__11GameSession` | start the current level (state 6 cinema for a kind-7 level, else state 5 with a random music track 0x26..0x30) | matching | |
| `func_800BE8D8` | GameSubContext::unk100 = 1 | matching | |
| `run__11GameSession` | `vfunc18`: vfunc13 | matching | |
| `func_800BE914`, `getPauseMenuState__11GameSession` | set unk88, get unk90 | matching | |
| `GameSession_Get` | the instance `gGameSession` | matching | |

## Open questions
- `GameSessionBase::pad4` is an `s32` (the loop's running flag, cleared by events 0 and 8);
  `GameSubContext::pad15C` is the picked level's flag count (`countLevelFlags`); `RouteMap::pad64` the
  pause menu's map flag ("Map: On").
- `gSelectedLevel` is read as a byte (`lbu` of its low byte) by `countLevelFlags`/`isLevelOpen`.
- `D_800B1930` (us) is inside `jtbl_800B1780`; the row stays because game_session's `.rodata` starts 8-aligned right after
  the table and `tools/sect_split.py` reads that from it. `D_800B1700` is a `const` row: seg2's load address.
- `GameSubContext::pad15C` is a `u8` (`update` stores it with `sb`; the three readers cast it): the picked level's flag
  count. `GameSubContext::unkFC` is read signed (`lb`, `blez`) in `runFrame`.

## Behaviour the drafts had wrong
- `update`: the waking cheat halves `dt` only while the state is in game; results 0x6C and 0x6D also go to the Controller Pak
  menu (pal: 0x6E, 0x6F too); pal sets `unk178` to 8 when the demo ends; the clock, the track manager and the app get the
  elapsed time/the session as an argument they ignore; the flag count was stored as a word.
- `runFrame`: nothing (the event tests are one `switch` with `case -1`).
