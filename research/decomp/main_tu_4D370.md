# src/main/tu_4D370 — Unk_8004D350, the sound-effect player

## Summary
- Purpose: the sound player (singleton `D_80076D50`): eight voices (`tu_4C630`'s 0x34-byte
  class, W1), the sound registry and the bank list (`tu_4E790`, `tu_4E3C0`), an object of
  `tu_4C630` at 0xC, the audio driver's listener (`Unk_80000830::vfunc9`, W6) which
  `func_8004CAA4` moves to the object at `D_80128FD8` every frame, and a master volume (u8,
  100). Voices are found by channel group and sound data; a new sound takes a free voice, a
  finished one, or the oldest that may be cut (`startTime` at 0x30). Handles
  (`Unk_8004D5DC`, `tu_4DF80`) drive it; `tu_4C060` (W1) creates and runs it. Subsystem
  overview: `main_tu_4DF80.md`.
- Data owned: `.rodata` `D_800054D0`/`D_800054DC` (default forward/up vectors, still stubs);
  `.data` `D_80076D50` (moved here from `tu_4DF80`).
- Types: `Unk_8004D350`, `Unk_8004D350_Voice` and `Unk_8004D350_Listener` (views of W1's and
  W6's classes) in `include/types/sfx.h`; `tu_4C630.h` declares the voice functions.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8004C770`, `func_8004D24C` | shut down / start up | NON_MATCHING tier 3 (voice array with cookie) |
| `func_8004C8B8` | start a sound | NON_MATCHING tier 2 |
| `func_8004CAA4` | listener follows `D_80128FD8` | NON_MATCHING tier 2 |
| `func_8004CC2C`, `func_8004CC90`, `func_8004CE60`, `func_8004CED4`, `func_8004CEF4`, `func_8004CF78`, `func_8004CFE8`, `func_8004D22C` | per-voice loops, volume, per-frame update | matching |
| `func_8004CCF4`, `func_8004CDC0`, `func_8004D054`, `func_8004D0B8`, `func_8004D11C`, `func_8004D1C0` | volume / query / stop by group | NON_MATCHING tier 1-2 |
| `_._12Unk_8004D350` | destructor | NON_MATCHING tier 1 (rename pending: `_._12Unk_8004D350`) |
| `func_8004D350` | constructor | matching (label) |

## Reported to the coordinator
- `Unk_80128FD8` (the object at `D_80128FD8`) has its position at 0 and orientation through
  slot 17 (two vectors), like `GolWorldEntity`: probably a `GolWorldEntity` subclass.
- `Unk_80000830::vfunc11` (`func_8003C7D0`, W6) takes the listener as an argument.
- W1: `tu_4C630`'s voice (0x34, constructor `__12Unk_8004C158`) and the 0x14 class (constructor
  `__12Unk_8004C74C`); `Unk_8004D350_Voice` lists the fields this TU reads.
