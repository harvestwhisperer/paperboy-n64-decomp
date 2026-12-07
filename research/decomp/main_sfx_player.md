# src/main/sfx_player — SfxPlayer, the sound-effect player

## Summary
- Purpose: the sound player (singleton `gSfxPlayer`): eight voices (`sfx_voice`'s 0x34-byte
  class, W1), the sound registry and the bank list (`sfx_registry`, `sfx_bank_list`), an object of
  `sfx_voice` at 0xC, the audio driver's listener (`GameMusic::vfunc9`, W6) which
  `updateListener__9SfxPlayer` moves to the object at `gPlayer` every frame, and a master volume (u8,
  100). Voices are found by channel group and sound data; a new sound takes a free voice, a
  finished one, or the oldest that may be cut (`startTime` at 0x30). Handles
  (`SfxHandle`, `sfx_handle`) drive it; `sound_front_end` (W1) creates and runs it. Subsystem
  overview: `main_sfx_handle.md`.
- Data owned: `.rodata` `sDefaultListenerForward`/`sDefaultListenerUp` (default forward/up vectors, still stubs);
  `.data` `gSfxPlayer` (moved here from `sfx_handle`).
- Types: `SfxPlayer`, `SfxPlayer_Voice` and `SfxPlayer_Listener` (views of W1's and
  W6's classes) in `include/types/sfx.h`; `sfx_voice.h` declares the voice functions.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `shutdown__9SfxPlayer`, `startup__9SfxPlayer` | shut down / start up | NON_MATCHING tier 3 (voice array with cookie) |
| `play__9SfxPlayerP10GameObjectP5Vec3flP8SfxSound` | start a sound | NON_MATCHING tier 2 |
| `updateListener__9SfxPlayer` | listener follows `gPlayer` | NON_MATCHING tier 2 |
| `resumeAll__9SfxPlayer`, `pauseAll__9SfxPlayer`, `stopAll__9SfxPlayer`, `loadSounds__9SfxPlayerPCc`, `setVolume__9SfxPlayerUc`, `update__9SfxPlayerl`, `updateVoices__9SfxPlayer`, `loadSet__9SfxPlayerPCc` | per-voice loops, volume, per-frame update | matching |
| `setSoundVolume__9SfxPlayerP10GameObjectP5Vec3flP8SfxSoundf`, `isSoundPlaying__9SfxPlayerP10GameObjectP5Vec3flP8SfxSound`, `stopLoopingAt__9SfxPlayerP5Vec3f`, `stopAt__9SfxPlayerP5Vec3f`, `stopSound__9SfxPlayerP5Vec3fl`, `attachListener__9SfxPlayer` | volume / query / stop by group | NON_MATCHING tier 1-2 |
| `_._9SfxPlayer` | destructor | NON_MATCHING tier 1 (rename pending: `_._9SfxPlayer`) |
| `__9SfxPlayer` | constructor | matching (label) |

## Reported to the coordinator
- `Player` (the object at `gPlayer`) has its position at 0 and orientation through
  slot 17 (two vectors), like `GolWorldEntity`: probably a `GolWorldEntity` subclass.
- `GameMusic::vfunc11` (`activateListener__11AudioDriverP13SoundListener`, W6) takes the listener as an argument.
- W1: `sfx_voice`'s voice (0x34, constructor `__8SfxVoice`) and the 0x14 class (constructor
  `__11SfxSetTable`); `SfxPlayer_Voice` lists the fields this TU reads.
