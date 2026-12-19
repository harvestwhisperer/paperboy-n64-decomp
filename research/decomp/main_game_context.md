# src/main/game_context — GameContext, the game object

## Summary
- Purpose: `GameContext` (paperboy-n64's name, behaviour) creates the app (`N64App`)
  with the title `Paperboy` and the archive name `gArchiveName` (`"game.jam"`), sets the display
  mode, starts the audio manager (`GameMusic`, dir `GAMEDATA\AUDIO`, 0x14 channels), DMAs
  seg2 in (`seg2_ROM_START`..`seg3_ROM_START` → `D_800B1700`..`D_80129690`), sets every
  subsystem's heap id, runs seg2's static constructors (`Seg2_RunConstructors`), loops
  `Game_RunState` (the game state machine, `game_state_machine`) while `unk54.unkB4`, then runs seg2's
  (empty) destructor list.
- Strings: `"game.jam"` (first literal: `gArchiveName` is a global `char*` to it),
  `"Paperboy"`, `"GAMEDATA\\AUDIO"`, `"GAMEDATA"`.
- Built `-O3`: `mainLoop` is in place, the rest the tail, so the source has `createApp` ("Paperboy") before `startup`.
- Data owned: `.rodata` the strings, `_vt.11GameContext` (compiled), the constructor's floats
  80 and 4 (literals); `.data` frame dimensions `D_8006AAF0..F8` (320, 240, 16),
  `gArchiveName` (`"game.jam"`), `gCameraFar` (127.0f), `gGameContextPtr` (the instance pointer),
  `gGameSubContext` (the `GameSubContext` pointer; it may be `game_close_archives`/`game_sub_context`'s first `.data`:
  16-aligned, set by `GameSubContext`'s constructor).
- Types: `GameContext` (`include/types/game.h`).
- Versions: `startup__11GameContext` calls `osViBlack(1)` in pal only.
- Emission: everything is ordinary except the constructor and the accessors after it, which
  are `inline` (reverse order) so the constructor's floats follow the vtable as in the ROM.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `mainLoop__11GameContext` | load seg2, set heaps, run the game | matching |
| `Seg2_RunDestructors` | run seg2's static destructors | matching |
| `Seg2_RunConstructors` | run seg2's static constructors | matching |
| `shutdown__11GameContext` | stop audio, release the display | matching |
| `startup__11GameContext` | set the display mode, start audio | matching |
| `run__11GameContext` | run | matching |
| `destroyApp__11GameContext` | delete the app | matching |
| `createApp__11GameContextlPPUc` | create the app | matching |
| `_._11GameContext`, `__11GameContext` | destructor, constructor | matching |
| `getSubContext__11GameContext`…`usesBinaryFiles__11GameContext` | accessors | matching |

## Open questions
- `"game.jam"` was thought unreferenced: `gArchiveName` (`.data`) points to it, and
  `createApp__11GameContextlPPUc` passes it to the app's `vfunc2`.
