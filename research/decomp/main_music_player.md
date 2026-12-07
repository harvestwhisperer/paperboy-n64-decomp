# src/main/music_player — MusicPlayer, the music player

## Summary
- Purpose: `MusicPlayer`, the singleton `gMusicPlayer` (its constructor registers it, its
  destructor clears it): starts a track through the audio system (`gGameMusic`'s
  `playSong__9GameMusicl` returns the track's `MusSong`), sets its volume from the settings
  (`gGameSettings->musicVolume`, 0..150), stops it, and keeps flags 0x01..0x08 (each set flag
  speeds the music up: tempo (10 + 2n)% of 0x500, applied by `applyTempo__11MusicPlayer` when 0x20 marks a
  change). seg2 and `game_sub_context` drive it; `SoundFrontEnd` (sound_front_end) owns it.
- Strings: `"GAMEDATA"` (`D_80005440`, `play__11MusicPlayerll`'s `setCurrentDir`): an
  `INCLUDE_RODATA` stub, because the ROM places it before `setVolume__11MusicPlayerUc`'s float literal
  (150.0f) and the compiler emits it at its use, after that literal.
- Data owned: `.data` `gMusicPlayer` (asm while the stub remains).
- Types: `MusicPlayer` (`include/types/sound_front_end.h`); `MusSong`/`Song`
  `vfunc9` takes `u16` (both the caller and the callee mask it), `GameMusic::playSong__9GameMusicl`
  returns the track (`game_music`'s definition follows), `Unk_801274A0::musicVolume` (+1).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `applyTempo__11MusicPlayer` | applies a pending tempo change (`vfunc5` playing, `vfunc9` tempo) | `update__13SoundFrontEndl` | matching | |
| `MusicPlayer_ClearTempoFlag` | clears a flag (free function on `gMusicPlayer`, as `game_sub_context` calls it) | `game_sub_context` | matching | |
| `MusicPlayer_SetTempoFlag` | sets a flag | `game_sub_context` | matching | |
| `setVolume__11MusicPlayerUc` | sets the volume (`vfunc6(volume / 150.0f)`) | `play__11MusicPlayerll`, seg2 | matching | |
| `stop__11MusicPlayer` | stops the music (`vfunc2`) | seg2 | matching | |
| `play__11MusicPlayerll` | starts a track (`vfunc1(loop)`), sets its volume, back to GAMEDATA | seg2 | matching | |
| `reset__11MusicPlayer`, `activate__11MusicPlayer` | reset / activate | `sound_front_end` | matching | |
| `_._11MusicPlayer` | destructor | | matching | |
| `__11MusicPlayer` | constructor (asm label) | | matching | |

## Open questions
- The flags 0x01..0x08 were read as volume reductions; `applyTempo__11MusicPlayer` uses them for the tempo
  (`vfunc9` is `MusHandleSetTempo`), so they speed the music up.

## Reported to the coordinator
- Renames: `_._11MusicPlayer _._11MusicPlayer`, `__11MusicPlayer __11MusicPlayer` (auto).
- Tool: modern-asn64 puts a `li.s` literal into `.rodata` at its function; the ROM has a later
  function's string first (here). If real ASN64 flushes its float pool later (at a section
  switch?), the stub could go; worth checking against other TUs.
