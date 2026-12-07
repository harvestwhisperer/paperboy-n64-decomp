# src/main/mus_song — MusSong, a song

## Summary
- Purpose: one song of a music group (`MusMusicBank`, `mus_music_bank`), 0x28 bytes (paperboy-n64
  `StructWW`): `load__7MusSongPCc(name)` loads `<name>.bin` (name up to 8 characters) in 0x1000-byte
  reads into a buffer from heap `gSongHeapId`; `vfunc1(loop)` starts it with `MusStartSong` at
  volume × the player's music volume (`AudioDriver::unk10`, reached through the group's
  `vfunc6`); `vfunc2` stops; `vfunc3` pauses with a fade-out (volume −0x20 per audio frame,
  `MusAudioDriver::syncAudioThread__14MusAudioDriver` waits for the audio thread); `vfunc4` resumes; `vfunc6`/`vfunc7`
  set volume and pan (0..0x100); `vfunc9` sets the tempo; `unload__7MusSong` stops and frees.
  Flags: 1 loaded, 2 playing, 4 looping, 8 paused.
- Strings: `".bin"` (song file suffix), `""` (assert).
- Data owned: `.rodata` the strings, the local copy of `_vt.12Unk_80000AE0` (`D_80003FA0`,
  static), `_vt.7MusSong`, literals 128, 128, junk (`pad/main_80004088`); `.data`
  `gSongHeapId` (heap id, -1) and zeros (`pad/main_80074134`). The TU carries every section now.
- Types: `MusSong` in `include/types/mus_song.h`; its base `Song` in
  `include/types/audio_driver.h`.
- Versions: identical.
- Emission: the vtables precede the literals of `vfunc7`/`vfunc6`, so `load__7MusSongPCc`,
  `vfunc9`, `MusSong_SetHeapId`, `vfunc8` are ordinary and the rest `inline`, in reverse ROM order;
  the accessors are inline in the header (defined before `GolFile`'s implicit destructor
  is synthesised, so they come out after it). The header is included ahead of `gol_stream.h`:
  the local copy of `GolFile`'s vtable precedes this class's in the ROM, and vtables come
  out in reverse order of class definition.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__7MusSongPCc` | load `<name>.bin` | `MusMusicBank::vfunc4` | matching | |
| `setTempo__7MusSongUs` | `vfunc9(tempo)` | vtable | matching | |
| `MusSong_SetHeapId` | set heap id `gSongHeapId` | `pak_note_name` | matching | |
| `func_8003E438` | `vfunc8`: empty | vtable | matching | |
| `setPan__7MusSongf`, `setVolume__7MusSongf` | `vfunc7(pan)`, `vfunc6(volume)` | vtable | matching | |
| `isPlaying__7MusSong` | `vfunc5`: playing? | vtable | matching | |
| `resume__7MusSong`, `pause__7MusSong` | `vfunc4` resume, `vfunc3` pause (fade out) | vtable | matching | |
| `stop__7MusSong`, `play__7MusSongl` | `vfunc2` stop, `vfunc1(loop)` start | vtable | matching | |
| `unload__7MusSong` | stop and free | destructor, group | matching | |
| `_._7MusSong`, `__7MusSong` | destructor, constructor | group | matching | |
| `func_8003E924` | local copy of `GolFile`'s destructor | `load__7MusSongPCc` | matching (compiler-made) | |
| `getOwner__7MusSong`…`getNext__7MusSong` | owner, loaded?, set owner, set/get next | | matching | |

## Notes
- `Song::~Song` is now defined in `sound_system_base` (not in class): the destructor here
  calls it out of line.
