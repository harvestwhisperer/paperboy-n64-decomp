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
- Types: `SoundSource` in `include/types/sound_source.h` (`#pragma interface`).
- Versions: identical.
- Emission: the vtable precedes the literals of `vfunc6` and the constructor, and no virtual is
  defined before it; the compiler only emits such a vtable under `#pragma implementation`, with
  every later body deferred (inline, reverse order). Since `vfunc6` is parked, the vtable stays
  `INCLUDE_RODATA` and the header is interface-only, so all bodies are ordinary, in ROM order.
  (With the three drafts matched, `#pragma implementation` plus inline bodies in reverse ROM order
  emits the whole TU; checked function by function.)

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `computeWithoutListener__11SoundSource` | outputs without a listener | `vfunc6` | NON_MATCHING tier 2 (zero constant register) | |
| `computeForListener__11SoundSourceP13SoundListener` | outputs for one listener | `vfunc6` | NON_MATCHING tier 2 (one more saved register) | |
| `getVolume__11SoundSource` | volume / player's sfx volume (`AudioDriver::unkC`) | | matching | |
| `setVolume__11SoundSourcef` | set volume × player's sfx volume | `MusSoundBank::vfunc8`/`vfunc9` | matching | |
| `setPriority__11SoundSourcel`…`start__11SoundSourcel` | `vfunc5`…`vfunc1`: defaults (empty / 0) | vtable | matching | |
| `update__11SoundSourceP13SoundListener` | `vfunc6(listeners)`: mix over listeners | `MusSoundSource::vfunc6` | NON_MATCHING tier 1 (init order of three accumulators) | |
| `_._11SoundSource`, `__11SoundSource` | destructor, constructor | `MusSoundSource` | matching | |
| `setDistances__11SoundSourceff` | set min/max distance (squared) | | matching | |
| `getVelocity__11SoundSourceP5Vec3f`…`setPosition__11SoundSourceP5Vec3f` | get/set velocity, get/set position | | matching | |
| `getOutPan__11SoundSource`…`getOutVolume__11SoundSource` | get pan, out pitch, pitch; set pitch; get out volume | | matching | |

## Open questions
- `vfunc6`'s accumulators: GCC gives the ROM's registers only with an init order that is not the
  ROM's (tried every declaration/initialisation order and chained assignments).
