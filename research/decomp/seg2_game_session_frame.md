# src/seg2/game_session_frame — the game session's frame (GameSession, part 1)

## Summary
- Purpose: first part of the game session `GameSession` (vtable in game_session): `vfunc13`
  (runFrame__11GameSession: the pause menu, "PARG"/"PAGA"/"PAGM" UI items, "TUDY") and `vfunc14`
  (update__11GameSession: the session's per-frame work, a 110-case switch on the UI's commands,
  "Map: On/Off", "Arrows: On/Off", "SBTY", "SPNP", "TITLES"), the level start
  (startLevel__11GameSession) and accessors.
- Strings: "NULL" first (D_800B1700, used by no function here: a header's inline literal),
  "PARG", "PAGA", "PAGM", "TUDY", "TOP", "NMC0", "NMD0", ... (stubs with the asm).
- Data: `.rodata` jtbl_800B1780 runs to 0x800B1938 in us: its last two words were split off
  as `D_800B1930` (us only; game_session's `.rodata` starts 8-aligned at its vtable, 0x800B1938).
  `.data` `gSelectedLevel`: one 0 word, then 12 bytes of junk (code).

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `runFrame__11GameSession` | `vfunc13` (`GameSession::runFrame`): the session loop until `GameSubContext::unk100` or `unk4` ends it: input events (0 quit, 8 stop, 2 toggles the pause menu "PARG", its options "PAGA" arrows / "PAGM" map from `RouteMap::unk60`/`unk64`), the level title screen (`unk5F4`, closed by A/Start or after 5000 ms), vfunc14, the track's drawing; then `waitIdle` | NON_MATCHING tier 3: 14 instructions longer | `GameSession::runFrame` (tentative: the session loop) |
| `update__11GameSession` | `vfunc14`: the frame: dt (rush x2, waking /2, at most 100 ms, 40 ms in demos), the child state, the UI's command (level pick, difficulty, Controller Pak results, pause menu, title screen "SPNP", "Map: On/Off", "Arrows: On/Off", results "SBTY", music test), then the subsystems; the round ends when the clock stops ("TITLES" cinema after a demo) | NON_MATCHING tier 3: 14 instructions longer | |
| `startLevel__11GameSession` | start the current level (state 6 cinema for a kind-7 level, else state 5 with a random music track 0x26..0x30) | NON_MATCHING tier 2 | |
| `func_800BE8D8` | GameSubContext::unk100 = 1 | matching | |
| `run__11GameSession` | `vfunc18`: vfunc13 | matching | |
| `func_800BE914`, `getPauseMenuState__11GameSession` | set unk88, get unk90 | matching | |
| `GameSession_Get` | the instance `gGameSession` | matching | |

## Open questions
- `GameSessionBase::pad4` is an `s32` (the loop's running flag, cleared by events 0 and 8);
  `GameSubContext::pad15C` is the picked level's flag count (`countLevelFlags`); `RouteMap::pad64` the
  pause menu's map flag ("Map: On").
- `gSelectedLevel` is read as a byte (`lbu` of its low byte) by `countLevelFlags`/`isLevelOpen`.
- `D_800B1930` (us) is the tail of `jtbl_800B1780` (a stub after update__11GameSession); once that
  function is C the label goes (delete the row).
