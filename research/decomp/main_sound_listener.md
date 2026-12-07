# src/main/sound_listener — SoundListener, the sound listener's constructor

## Summary
- Purpose: the constructor of the 0x50-byte listener the sound player allocates
  (`MusAudioDriver::vfunc9`, seg3 `__11CinemaScene`): position and velocity zero, three
  orientation axes (1,0,0), (0,0,1), (0,1,0), speed of sound 343.0 and its half 171.5 (the
  Doppler clamp, `sound_source`), `unk44 = 1`.
- Data owned: `.rodata` the literals `1.0f`, `343.0f`, `171.5f` (scope `literal`), then junk
  (`pad/main_80003B9C`).
- Types: `SoundListener` in `include/types/audio_driver.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `__13SoundListener` | constructor | `MusAudioDriver::vfunc9`, seg3 `__11CinemaScene` | matching | (class: listener, tentative) |

## Open questions
- `unk18`/`unk24`/`unk30`: which axis is which. The pan in `sound_source` takes the dot product of
  the source direction with `unk30`.
