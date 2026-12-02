# src/main/tu_4C630 — Unk_8004C158, the sound player's voices

## Summary
- Purpose: `Unk_8004C158` (0x34 bytes, no vtable; constructor `__12Unk_8004C158`, destructor
  `_._12Unk_8004C158`), the eight voices of the sound player (`Unk_8004D350::voices`, tu_4D370,
  `new Unk_8004C158[8]`). A voice takes a positioned source (`Unk_80004090`) for an effect
  `set << 16 | index` from the effect's set's bank (`func_8004BE54`; with `D_80128620->unk248`
  set, index - 1), copies the position it follows into the source each frame (or the
  listener's, `*D_80128FD8`, for sounds flagged so; zero without a listener), restarts a
  looping effect that ended (5 frames of grace, `restartDelay`), fades out x0.9 per frame
  while its owner (a seg2 object, `Unk_8004C158_Owner`) lets it (`flags & 0x200` clear and
  `func_800F9458(owner) == 0`), pauses/resumes, and gives the source back to the bank.
  Volume = sound volume (percent) x fade x player volume (percent) / 150, clamped to 0..1.
  Each start takes a serial from `D_80076D30` (the player replaces the oldest voice).
- Strings: none. `.rodata`: the float literals (1, 16, 6400 per inlined `play`; 0.9, 150, 1;
  150, 1; 1), then junk (`pad/main_8000548C`).
- Data owned: `.data` `D_80076D30` (asm while the destructor is).
- Types: `Unk_8004C158`, `Unk_8004C158_Owner` (`include/types/sfx.h`), replacing
  `Unk_8004D350_Voice`. The player's and the handles' `group`/`data`/`arg1` are the voice's
  `pos` (`Vec3f*`), `effect` and `owner`; `Unk_8004D5DC::group` is `pos`.
- Versions: identical (splat labels the constructor's 1.0 only in us).
- Emission: `isPlaying`, `play`, `setVolume`, `setDistances`, `soundSet` are `static inline`
  helpers: the ROM inlines them into earlier functions (each inlined `play` has its own copy of
  1/16/6400). `setDistances` is `Unk_80003CE8::func_8003D12C` (tu_3D640), inlined as tu_3F820
  inlines it.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004BA30` | per frame: restart delay, loop restart, follow the position | player | matching | |
| `func_8004BBE4` | fade out | player | matching | |
| `func_8004BCE0` | resume | player | matching | |
| `func_8004BD90` | pause | player | matching | |
| `func_8004BDEC` | `loop` | player | matching | |
| `func_8004BDF8` | release the source | player | matching | |
| `func_8004BE54` | take a source for an effect | player | matching | |
| `func_8004BF3C` | set the source's pitch | | matching | |
| `func_8004BF54` | empty (`extern "C"`) | | matching | |
| `func_8004BF5C` | set the source's volume | | matching | |
| `func_8004BF88` | set the volume (scaled, clamped) | player | matching | |
| `func_8004C00C` | is playing | player | matching | |
| `func_8004C050` | stop | player | matching | |
| `func_8004C09C` | play | player | matching | |
| `_._12Unk_8004C158` | destructor | `delete[]` | NON_MATCHING tier 1 (matches as `_._12Unk_8004C158`) | `_._12Unk_8004C158` |
| `__12Unk_8004C158` | constructor (asm label) | `new[]` | matching | `__12Unk_8004C158` |

## Open questions
- `D_80128FD8`'s first 12 bytes are the listener position (cast here; `Unk_80128FD8` is seg2's).
- `Unk_80128620` +0x248: while set, every effect plays the index before its own (a sound
  variant switch); +0x24C/+0x250 swap sound kinds in tu_4EE50.

## Reported to the coordinator
- Renames: `_._12Unk_8004C158 _._12Unk_8004C158` (then the TU defines `D_80076D30`),
  `__12Unk_8004C158 __12Unk_8004C158` (auto).
- tu_4D370: `func_8004D24C` matches now as `this->voices = new Unk_8004C158[NUM_VOICES];`
  (still parked: not my TU); `func_8004C770` uses `delete[] this->voices` (8 bytes short).
- `Unk_80128FD8` +0: a `Vec3f` (the listener/player position).
