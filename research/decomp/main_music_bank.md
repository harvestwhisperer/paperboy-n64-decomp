# src/main/music_bank — MusicBank, the abstract music group base

## Summary
- Purpose: the base of the music group object (`MusMusicBank`, `mus_music_bank`): one word at 0x00,
  a vtable of six pure virtuals after the destructor. `MusicBank` is paperboy-n64's
  behaviour name (atlas `tentative`).
- Data owned: `.rodata` `_vt.9MusicBank`.
- Types: `MusicBank` in `include/types/audio.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._9MusicBank` | destructor (empty) | subclass destructor | matching | |
| `__9MusicBank` | constructor: `unk0 = 0` | subclass constructor | matching | |
| `getSongCount__9MusicBank` | returns `unk0` | | matching | |
