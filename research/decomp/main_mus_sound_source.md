# src/main/mus_sound_source — MusSoundSource, a positioned sound effect

## Summary
- Purpose: a sound source (`SoundSource`) driving an embedded voice (`MusSoundVoice` at 0x40),
  0x68 bytes; the sound bank keeps 48 of them (`sourcePool`) and a list of allocated ones
  (`sources`, linked by `next`). `vfunc6(listeners)` runs the base computation and passes volume,
  pan and pitch to the voice; the other virtuals forward to the voice (start with volume 0,
  stop, playing?, priority); `init__14MusSoundSourcel(effect)` resets the source and takes the voice.
- Data owned: `.rodata` the vtable (atlas `_vt.14MusSoundSource`), literals 1.0, 8, 1024, junk
  (`pad/main_800040DC`).
- Types: `MusSoundSource` in `include/types/mus_sound_source.h`.
- Built `-O3`: the small functions stand in the source in reverse ROM order (constructor first); the vtable is compiled.
- Versions: identical.
- Emission note: `MusSoundBank::vfunc8`/`vfunc9` (`mus_sound_bank`) inline `setBank__14MusSoundSourceP12MusSoundBank` and
  `setNext__14MusSoundSourceP14MusSoundSource`, so the original header probably had these accessors inline, emitted here
  under `#pragma implementation` (which would also explain the vtable before `init__14MusSoundSourcel`'s
  literals). The C here writes the fields directly in those callers.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `getBank__14MusSoundSource` | `vfunc4`: bank | vtable | matching | |
| `update__14MusSoundSourceP13SoundListener` | `vfunc6(listeners)`: update the voice | vtable (`MusSoundBank::update__12MusSoundBankP13SoundListener`) | matching | |
| `isPlaying__14MusSoundSource`, `stop__14MusSoundSource`, `start__14MusSoundSourcel` | `vfunc3` playing?, `vfunc2` stop, `vfunc1(loop)` start | vtable | matching | |
| `releaseVoice__14MusSoundSource` | release the voice | bank | matching | |
| `init__14MusSoundSourcel` | reset for an effect | bank | matching | |
| `_._14MusSoundSource` | destructor | vtable | NON_MATCHING tier 1: matches, waits for its mangled name | `_._14MusSoundSource` |
| `__14MusSoundSource` | constructor | `__12MusSoundBank` | NON_MATCHING tier 1: matches, waits for the vtable's name | `__14MusSoundSource` |
| `resume__14MusSoundSource`, `pause__14MusSoundSource`, `poll__14MusSoundSource` | resume, pause, poll the voice | bank | matching | |
| `setPriority__14MusSoundSourcel` | `vfunc5(priority)` | vtable | matching | |
| `isInUse__14MusSoundSource`…`getNext__14MusSoundSource` | in use?, set bank (and the voice's), set/get next | bank (inlined there) | matching | |

## Reported to the coordinator
- Renames (all `auto`): `_vt.14MusSoundSource _vt.14MusSoundSource`, `_._14MusSoundSource _._14MusSoundSource`,
  `__14MusSoundSource __14MusSoundSource`.
