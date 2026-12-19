# src/main/sound_source — SoundSource, the sound source (3D attenuation, pan, Doppler)

## Summary
- Purpose: a sound source with an input volume and pitch, a position and velocity, and the
  outputs it computes for a voice: volume attenuated by distance (full up to `minDist2`, silent
  from `maxDist2`, squared distances; linear in between with a listener, inverse-square without
  one), pan from the side component (±0.7 by the sign of the listener's `unk30` axis), and the
  Doppler pitch `pitch * c / (c - v)` with `c` the speed of sound (343, `v` clamped at 171.5).
  `vfunc6(listeners)` mixes the result over all active listeners (loudest volume, volume-weighted
  pan and pitch); without listeners the position is taken relative to the origin.
- Strings: none. Literals: 0.7, -0.7, -1, 171.5, 343, 1.0, 8, 1024.
- Data owned: `.rodata` the literals, `_vt.11SoundSource`, then junk (`pad/main_80003D38`).
- Types: `SoundSource` in `include/types/sound_source.h`.
- Versions: identical.
- Emission: built `-O3` (pass 15), whole: `computeWithoutListener` and `computeForListener` in place, the rest the reversed
  tail, the vtable between their literals.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `computeWithoutListener__11SoundSource` | outputs without a listener | `vfunc6` | matching | |
| `computeForListener__11SoundSourceP13SoundListener` | outputs for one listener | `vfunc6` | matching | |
| `getVolume__11SoundSource` | volume / player's sfx volume (`AudioDriver::unkC`) | | matching | |
| `setVolume__11SoundSourcef` | set volume × player's sfx volume | `MusSoundBank::vfunc8`/`vfunc9` | matching | |
| `setPriority__11SoundSourcel`…`start__11SoundSourcel` | `vfunc5`…`vfunc1`: defaults (empty / 0) | vtable | matching | |
| `update__11SoundSourceP13SoundListener` | `vfunc6(listeners)`: mix over listeners | `MusSoundSource::vfunc6` | matching | |
| `_._11SoundSource`, `__11SoundSource` | destructor, constructor | `MusSoundSource` | matching | |
| `setDistances__11SoundSourceff` | set min/max distance (squared) | | matching | |
| `getVelocity__11SoundSourceP5Vec3f`…`setPosition__11SoundSourceP5Vec3f` | get/set velocity, get/set position | | matching | |
| `getOutPan__11SoundSource`…`getOutVolume__11SoundSource` | get pan, out pitch, pitch; set pitch; get out volume | | matching | |

## Notes
- The pan is `x * 0.7f` or `x * -0.7f` in the two arms of an `if` (merged later), then `+ 0.0f`.
- `dot` sums in steps (`d = ..; d += ..; d += ..`): the one-expression form changes the registers of everything around it.
- `update` stores `outVolume` before the two divisions: that order gives the accumulators' registers.
