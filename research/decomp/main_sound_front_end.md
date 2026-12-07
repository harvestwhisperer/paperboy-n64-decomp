# src/main/sound_front_end — SoundFrontEnd, the sound front end

## Summary
- Purpose: `SoundFrontEnd`, singleton `gSoundFrontEnd` (constructor registers, destructor clears).
  `start__13SoundFrontEnd` starts it: a new `SfxPlayer` (sfx_player, the sound player) loads the sound
  sets "General", then the level's two (tables `gLevelSoundSetsA`/`gLevelSoundSetsB`, 8-byte names
  indexed by `gGameSubContext->unkE4`: Const, Trailer, Wild, Docks, Haunted, Boss1..3, Misc,
  Tesla, Grave, Alien) or "ui" when `gGameState` (seg2's `GameState`) says no level is on
  (`vfunc8`), then registers the "game" sounds (`loadSounds__9SfxPlayerPCc`, the `.SPB` table); a new
  `MusicPlayer` (music_player) is the music player. Then pause/resume (`unk4`), per-frame update
  (`update__13SoundFrontEndl`: the audio manager's `vfunc13`, the sound player, the music), and teardown
  (`shutdown__13SoundFrontEnd` deletes both).
- Strings: "General", "ui", "game" (literals of `start__13SoundFrontEnd`); 3 bytes of linker junk after
  "game" (`RODATA_JUNK`), then 12 (`pad/main_80005434`).
- Data owned: `.data` `gSoundFrontEnd`, `gLevelSoundSetsA`, `gLevelSoundSetsB` (asm while `update__13SoundFrontEndl` is).
- Types: `SoundFrontEnd` (`include/types/sound_front_end.h`), all methods declared;
  `include/types/unk_800b1b40.h` (seg2's state object at `gGameState`, see below).
- Versions: identical (splat labels "game" differently in pal only).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `start__13SoundFrontEnd` | start: sound sets and music player | seg2 | matching | |
| `stopAllSounds__13SoundFrontEnd` | `sounds->stopAll__9SfxPlayer()` | seg2 | matching | |
| `isPaused__13SoundFrontEnd` | `unk4` (paused) | seg2 | matching | |
| `resume__13SoundFrontEnd`, `pause__13SoundFrontEnd` | resume / pause the sound effects | seg2 | matching | |
| `update__13SoundFrontEndl` | per-frame update | seg2 | NON_MATCHING tier 1 (`this`/`arg` registers swapped) | |
| `shutdown__13SoundFrontEnd` | teardown (deletes the music player and the sound player) | seg2 | matching | |
| `attachListener__13SoundFrontEnd` | `sounds->attachListener__9SfxPlayer()` | seg2 | matching | |
| `_._13SoundFrontEnd` | destructor | | matching | |
| `__13SoundFrontEnd` | constructor (asm label) | | matching | |

## Open questions
- `update__13SoundFrontEndl`'s argument is passed on to `SfxPlayer::update__9SfxPlayerl`, which ignores it.
- The tables' C is ready (`char gLevelSoundSetsA[28][8] = { "Const", ... }`); it goes in once
  `update__13SoundFrontEndl` matches and the TU defines its `.data`.

## Reported to the coordinator
- Renames: `_._13SoundFrontEnd _._13SoundFrontEnd`, `__13SoundFrontEnd __13SoundFrontEnd` (auto).
- New `include/types/unk_800b1b40.h`: seg2's `GameState` (vtable `_vt.9GameState`, game_state,
  S4's), only its layout (vptr at 0xC) and slots with their asm labels; `vfunc8` (`isInGame__9GameState`)
  returns 0 in the base. `src/seg2/game_state.h` gains `extern GameState* gGameState;`.
- `SfxPlayer` signatures: `loadSet__9SfxPlayerPCc(const char* name)`, `loadSounds__9SfxPlayerPCc(const char*)`,
  `update__9SfxPlayerl(s32)` (unused argument); `SfxRegistry::loadTable__11SfxRegistryPCc(const char*)`.
