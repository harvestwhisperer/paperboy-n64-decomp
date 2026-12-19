# src/main/sound_system_base — AudioDriver, the sound player interface, and Song

## Summary
- Purpose: the base class of the libmus sound player (`MusAudioDriver`, `mus_audio_driver`): flags at
  0x00 (bit 0 initialised), two singly linked listener lists (`unk4` linked by `next`,
  `unk8` "active" linked by `activeNext`), two floats `unkC`/`unk10` (1.0). Defines the list
  operations (`vfunc11`/`vfunc12` add/remove an active listener, `removeListener__11AudioDriverP13SoundListener`/
  `addListener__11AudioDriverP13SoundListener` remove/add a listener), `vfunc2` (reset), the constructor and destructor,
  and the inline accessors.
- The TU is the `#pragma implementation` of `include/types/audio_driver.h`: that is why it
  carries the vtable and the inline destructor of `Song` (the song player's abstract
  base; nothing here uses it), and why `mus_song`'s destructor calls `_._4Song`
  instead of a local copy.
- Data owned: `.rodata` `_vt.4Song`, `_vt.11AudioDriver`, the literals `1.0f`
  (`D_80003C70`, `D_80003C74`, scope `literal`), then junk (`pad/main_80003C78`).
- Types: `AudioDriver`, `Song` (was `MusSong_Base`), `SoundListener` in
  `include/types/audio_driver.h`.
- Versions: identical.
- Emission: the vtables precede the literals, so every body from `vfunc2` on is inline: the
  constructor, destructor and `vfunc2` are `inline` in the .cpp, the accessors in the header
  (defined in reverse ROM order), `~Song` in class.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `deactivateListener__11AudioDriverP13SoundListener` | `vfunc12(l)`: unlink `l` from the active list | vtable | matching | |
| `activateListener__11AudioDriverP13SoundListener` | `vfunc11(l)`: push `l` on the active list unless present | vtable | matching | |
| `removeListener__11AudioDriverP13SoundListener` | unlink `l` from the listener list, return it (or NULL) | `MusAudioDriver::vfunc10` | matching | |
| `addListener__11AudioDriverP13SoundListener` | push `l` on the listener list unless present | none seen | matching | |
| `shutdown__11AudioDriver` | `vfunc2`: reset flags, active list, floats | destructor, `MusAudioDriver::vfunc2` | matching | |
| `_._11AudioDriver` | destructor (`vfunc2`) | subclass destructor | matching | |
| `__11AudioDriver` | constructor | subclass constructor | matching | |
| `_._4Song` | `Song`'s destructor (empty) | `_._7MusSong` | matching | |
| `isMono__11AudioDriver`…`isInitialized__11AudioDriver` | flag accessors: test/clear/set bit 2, test bit 1, test bit 0 | none seen | matching | |
| `getMusicVolume__11AudioDriver`…`setSoundVolume__11AudioDriverf` | get/set `unk10`, `unkC` | none seen | matching | |

## Open questions
- What `unkC`/`unk10` scale (both 1.0 at reset: master volumes?), and flag bits 1 and 2.

## Reported to the coordinator
- Renames: none.
- `MusSong_Base` is `Song` (its vtable and destructor are the atlas's
  `_vt.4Song`/`_._4Song`); forward declarations of `MusSong_Base`
  remain in `include/types/app.h`, `gol_file_source.h`, `game_session_base.h`,
  `render/draw_state.h` (harmless, could go).
