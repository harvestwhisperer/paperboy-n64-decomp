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
  (`pad/main_8000424C`); `.data` `gSemitoneTable`, 2048 floats `12 * log2(i / 1024)` in pairs
  (stays asm while the TU has stubs).
- Types: `MusSoundVoice`, `SoundVoice` in `include/types/mus_sound_voice.h`
  (`#pragma interface`: the vtable stays asm, the bodies are ordinary, in ROM order).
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
| `start__13MusSoundVoicel` | `vfunc1(loop)`: start | vtable | NON_MATCHING tier 1 (argument load order) | |
| `release__13MusSoundVoice` | release | destructor, bank | matching | |
| `init__13MusSoundVoicel` | init for an effect | bank | matching | |
| `_._13MusSoundVoice` | destructor | vtable, `MusSoundSource` destructor | NON_MATCHING tier 1: matches, waits for its mangled name | `_._13MusSoundVoice` |
| `__13MusSoundVoice` | constructor | bank, `MusSoundSource` | NON_MATCHING tier 1: matches, waits for the vtable's name | `__13MusSoundVoice` |
| `getOwner__13MusSoundVoice`…`getNext__13MusSoundVoice` | bank, in use?, set bank, set/get next | | matching | |

## Reported to the coordinator
- Renames (all `auto`): `_vt.13MusSoundVoice _vt.13MusSoundVoice`, `_._13MusSoundVoice _._13MusSoundVoice`,
  `__13MusSoundVoice __13MusSoundVoice` (vtable, destructor, constructor of the class). After them the
  destructor and constructor drafts compile as they are (drop the asm label on the constructor).
