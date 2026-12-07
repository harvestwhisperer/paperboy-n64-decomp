# src/main/mus_music_bank — MusMusicBank, a music group (paperboy-n64 `StructVV`)

## Summary
- Purpose: the `MusicBank` implementation: `vfunc1(name)` opens `<name>.mbk`, reads a
  count and that many 8-character song names (`readSongNames__12MusMusicBankP7RomFile`); `vfunc4(i)` creates a song
  player `MusSong` for name i and pushes it on `unk14`; `vfunc5` unlinks and deletes one;
  `resumeSongs__12MusMusicBank`/`pauseSongs__12MusMusicBank` pause/resume all; linked in its owner's list
  (`getOwner`/`setNext`...). `MusMusicBank_SetHeapId` sets the heap id `gMusicBankHeapId`.
- Strings: `".mbk"` (music bank suffix), `""` (assert); compiler literals.
- Data owned: `.rodata` the strings, `_vt.12MusMusicBank`, the compiler's local copy of
  `_vt.12Unk_80000AE0` (`D_80003F00`, static; from `vfunc1`'s file object), junk after
  (`pad/main_80003F88`).
- Types: `MusMusicBank` in `include/types/audio.h` (`vfunc6` declared first: it is the key
  method that makes the TU emit the vtable).
- Versions: identical.
- Emission: `.mbk` precedes `""` in the ROM, so `vfunc1` was compiled before
  `readSongNames__12MusMusicBankP7RomFile`: inline functions expand (and emit their strings) where they are defined but
  their code goes after the vtable. Matching layout: `readSongNames__12MusMusicBankP7RomFile`, `vfunc6`,
  `MusMusicBank_SetHeapId` ordinary and last in the source; everything else `inline`, first, in reverse
  ROM order.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `readSongNames__12MusMusicBankP7RomFile` | read the song names | matching |
| `getDriver__12MusMusicBank` | `vfunc6`: owner | matching |
| `MusMusicBank_SetHeapId` | set heap id `gMusicBankHeapId` | matching |
| `resumeSongs__12MusMusicBank` | pause all songs | matching |
| `pauseSongs__12MusMusicBank` | resume all songs | matching |
| `isLoaded__12MusMusicBank` | `vfunc3`: loaded? | matching |
| `destroySong__12MusMusicBankP7MusSong` | `vfunc5`: delete a song | matching |
| `createSong__12MusMusicBankl` | `vfunc4`: new song i | matching |
| `unload__12MusMusicBank` | `vfunc2`: free | matching |
| `load__12MusMusicBankPCc` | `vfunc1`: load `<name>.mbk` | matching |
| `_._12MusMusicBank` | destructor | matching |
| `__12MusMusicBank` | constructor | matching |
| `getOwner`/`setOwner`/`setNext`/`getNext` | list links | matching |
| `func_8003E22C` | local copy of `GolFile`'s destructor | matching |
