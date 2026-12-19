# src/main/mus_sound_voice — MusSoundVoice, a sound effect voice

## Summary
- Purpose: one libmus effect of a sound bank (`MusSoundBank`): effect number, volume and pan
  (0..0x100), frequency offset in semitones, priority, handle; flags 1 in use, 2 playing,
  4 looping, 8 paused. `vfunc1(loop)` starts it (`MusFxBankSetSingle`/`MusPtrBankSetSingle` with
  the bank's banks, `MusStartEffect2`, then frequency, volume × the player's sfx volume, pan);
  `vfunc2` stops; `vfunc4`/`vfunc5`/`vfunc6` set volume, pan (centred when the player's flag 4,
  mono, is set) and pitch (a ratio, through the semitone table `gSemitoneTable`).
  `resume__13MusSoundVoice`/`pause__13MusSoundVoice` resume/pause, `poll__13MusSoundVoice` polls `MusHandleAsk`,
  `release__13MusSoundVoice` releases.
- Data owned: `.rodata` the vtable (atlas `_vt.13MusSoundVoice`), literals 1024, 128, 128, junk
  (`pad/main_8000424C`); `.data` `gSemitoneTable`, 2048 floats `12 * log2(i / 1024)` in pairs.
- Types: `MusSoundVoice`, `SoundVoice` in `include/types/mus_sound_voice.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `getBank__13MusSoundVoice` | `vfunc8`: bank | vtable | matching | |
| `resume__13MusSoundVoice` | resume (restart a looping sound) | `MusSoundBank::resume__12MusSoundBank`, `MusSoundSource` | matching | |
| `pause__13MusSoundVoice` | pause | `MusSoundBank::pause__12MusSoundBank`, `MusSoundSource` | matching | |
| `poll__13MusSoundVoice` | poll: clear playing flags when libmus is done | `MusSoundBank::poll__12MusSoundBank` | matching | |
| `setPriority__13MusSoundVoicel` | `vfunc7`: set priority | vtable | matching | |
| `setPitch__13MusSoundVoicef` | `vfunc6`: set pitch | vtable | matching | |
| `setPan__13MusSoundVoicef` | `vfunc5`: set pan | vtable | matching | |
| `setVolume__13MusSoundVoicef` | `vfunc4`: set volume | vtable | matching | |
| `isPlaying__13MusSoundVoice` | `vfunc3`: playing? | vtable | matching | |
| `stop__13MusSoundVoice` | `vfunc2`: stop | vtable | matching | |
| `start__13MusSoundVoicel` | `vfunc1(loop)`: start | vtable | matching | |
| `release__13MusSoundVoice` | release | destructor, bank | matching | |
| `init__13MusSoundVoicel` | init for an effect | bank | matching | |
| `_._13MusSoundVoice` | destructor | vtable, `MusSoundSource` destructor | matching | `_._13MusSoundVoice` |
| `__13MusSoundVoice` | constructor | bank, `MusSoundSource` | matching | `__13MusSoundVoice` |
| `getOwner__13MusSoundVoice`…`getNext__13MusSoundVoice` | bank, in use?, set bank, set/get next | | matching | |

## Notes
- Built `-O3` (pass 15), whole: every function is in the deferred tail, so the source is the reverse of the ROM, and the
  vtable comes before every literal.
- `start` reads the effect number into a local, then has a compiled-out assertion (`DEBUG_ASSERT`; its condition is a
  guess): the loop note is a barrier for the scheduler, which else loads the priority first.
- `gSemitoneTable` is the six-decimal text of 12 * log2(i / 1024) for even `i`, each value twice.
