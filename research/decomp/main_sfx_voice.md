# src/main/sfx_voice — SfxVoice, the sound player's voices

## Summary
- Purpose: `SfxVoice` (0x34 bytes, no vtable; constructor `__8SfxVoice`, destructor
  `_._8SfxVoice`), the eight voices of the sound player (`SfxPlayer::voices`, sfx_player,
  `new SfxVoice[8]`). A voice takes a positioned source (`MusSoundSource`) for an effect
  `set << 16 | index` from the effect's set's bank (`assign__8SfxVoiceP10GameObjectP5Vec3flP8SfxSound`; with `gCheatCodes->unk248`
  set, index - 1), copies the position it follows into the source each frame (or the
  listener's, `*gPlayer`, for sounds flagged so; zero without a listener), restarts a
  looping effect that ended (5 frames of grace, `restartDelay`), fades out x0.9 per frame
  while its owner (a seg2 object, `SfxVoice_Owner`) lets it (`flags & 0x200` clear and
  `isBoss__10GameObject(owner) == 0`), pauses/resumes, and gives the source back to the bank.
  Volume = sound volume (percent) x fade x player volume (percent) / 150, clamped to 0..1.
  Each start takes a serial from `gSfxVoiceSerial` (the player replaces the oldest voice).
- Strings: none. `.rodata`: the float literals (1, 16, 6400 per inlined `play`; 0.9, 150, 1;
  150, 1; 1), then junk (`pad/main_8000548C`).
- Data owned: `.data` `gSfxVoiceSerial` (asm while the destructor is).
- Types: `SfxVoice`, `SfxVoice_Owner` (`include/types/sfx.h`), replacing
  `SfxPlayer_Voice`. The player's and the handles' `group`/`data`/`arg1` are the voice's
  `pos` (`Vec3f*`), `effect` and `owner`; `SfxHandle::group` is `pos`.
- Versions: identical (splat labels the constructor's 1.0 only in us).
- Emission: `isPlaying`, `play`, `setVolume`, `setDistances`, `soundSet` are `static inline`
  helpers: the ROM inlines them into earlier functions (each inlined `play` has its own copy of
  1/16/6400). `setDistances` is `SoundSource::setDistances__11SoundSourceff` (sound_source), inlined as mus_sound_bank
  inlines it.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__8SfxVoice` | per frame: restart delay, loop restart, follow the position | player | matching | |
| `fadeOut__8SfxVoice` | fade out | player | matching | |
| `resume__8SfxVoice` | resume | player | matching | |
| `pause__8SfxVoice` | pause | player | matching | |
| `isLooping__8SfxVoice` | `loop` | player | matching | |
| `release__8SfxVoice` | release the source | player | matching | |
| `assign__8SfxVoiceP10GameObjectP5Vec3flP8SfxSound` | take a source for an effect | player | matching | |
| `setPitch__8SfxVoicef` | set the source's pitch | | matching | |
| `func_8004BF54` | empty (`extern "C"`) | | matching | |
| `setSourceVolume__8SfxVoicef` | set the source's volume | | matching | |
| `setVolume__8SfxVoicef` | set the volume (scaled, clamped) | player | matching | |
| `isPlaying__8SfxVoice` | is playing | player | matching | |
| `stop__8SfxVoice` | stop | player | matching | |
| `play__8SfxVoice` | play | player | matching | |
| `_._8SfxVoice` | destructor | `delete[]` | NON_MATCHING tier 1 (matches as `_._8SfxVoice`) | `_._8SfxVoice` |
| `__8SfxVoice` | constructor (asm label) | `new[]` | matching | `__8SfxVoice` |

## Open questions
- `gPlayer`'s first 12 bytes are the listener position (cast here; `Player` is seg2's).
- `Unk_80128620` +0x248: while set, every effect plays the index before its own (a sound
  variant switch); +0x24C/+0x250 swap sound kinds in srb_reader.

## Reported to the coordinator
- Renames: `_._8SfxVoice _._8SfxVoice` (then the TU defines `gSfxVoiceSerial`),
  `__8SfxVoice __8SfxVoice` (auto).
- sfx_player: `startup__9SfxPlayer` matches now as `this->voices = new SfxVoice[NUM_VOICES];`
  (still parked: not my TU); `shutdown__9SfxPlayer` uses `delete[] this->voices` (8 bytes short).
- `Player` +0: a `Vec3f` (the listener/player position).
