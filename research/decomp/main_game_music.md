# src/main/game_music — GameMusic, the game's audio manager (paperboy-n64 `StructWW`)

## Summary
- Purpose: the game's subclass of the music player `MusAudioDriver` (`mus_audio_driver`). A singleton
  (`gGameMusic`, set by the constructor, cleared by the destructor, returned by
  `instance__9GameMusic`). `open__9GameMusicl` starts it: initializes the player, creates a music group and
  loads `GAMEMSC` from `GAMEDATA\AUDIO\AUDION64`; `playSong__9GameMusicl` starts song N (`unk80`),
  `stopSong__9GameMusic` stops it, `close__9GameMusic` shuts everything down.
- Strings: `"GAMEDATA\\AUDIO\\AUDION64"`, `"GAMEMSC"`, `"GAMEDATA"` (directory and file
  names; compiler literals, atlas scope `literal`).
- Data owned: `.rodata` the three strings and `_vt.9GameMusic` (then junk,
  `pad/main_800008A8`); `.data` `gGameMusic` (the instance, defined in C now that the TU is
  complete; junk after it is `pad/main_8006AB24`).
- Types: `GameMusic` in `include/types/audio.h`.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `stopSong__9GameMusic` | stops and frees the current song | | matching | |
| `playSong__9GameMusicl` | changes directory, starts song `arg1` | game | matching | |
| `close__9GameMusic` | stops, frees the group, shuts the player down | `GameContext::shutdown__11GameContext` | matching | |
| `open__9GameMusicl` | starts the player, loads `GAMEMSC` | `GameContext::startup__11GameContext` | matching | |
| `_._9GameMusic` | destructor: clears the instance | vtable | matching | |
| `__9GameMusic` | constructor: sets the instance | `GameContext::startup__11GameContext` | matching | |
| `instance__9GameMusic` | returns the instance | | matching | |

## Notes
- The directory changes are `GolStream::setCurrentDir`, an inline that copies into
  `gGolStreamCurrentDir` (the `if (src)` test survives inlining). Its body is in the TU for now (see the
  report: it belongs in `include/types/gol_stream.h`).
