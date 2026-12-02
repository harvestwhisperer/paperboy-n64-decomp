# src/main/tu_9E10 — Unk_80000830, the game's audio manager (paperboy-n64 `StructWW`)

## Summary
- Purpose: the game's subclass of the music player `Unk_80003E38` (`tu_3DE40`). A singleton
  (`D_8006AB20`, set by the constructor, cleared by the destructor, returned by
  `func_800094A0`). `func_80009350` starts it: initializes the player, creates a music group and
  loads `GAMEMSC` from `GAMEDATA\AUDIO\AUDION64`; `func_80009270` starts song N (`unk80`),
  `func_80009210` stops it, `func_800092F8` shuts everything down.
- Strings: `"GAMEDATA\\AUDIO\\AUDION64"`, `"GAMEMSC"`, `"GAMEDATA"` (directory and file
  names; compiler literals, atlas scope `literal`).
- Data owned: `.rodata` the three strings and `_vt.12Unk_80000830` (then junk,
  `pad/main_800008A8`); `.data` `D_8006AB20` (the instance, defined in C now that the TU is
  complete; junk after it is `pad/main_8006AB24`).
- Types: `Unk_80000830` in `include/types/audio.h`.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80009210` | stops and frees the current song | | matching | |
| `func_80009270` | changes directory, starts song `arg1` | game | matching | |
| `func_800092F8` | stops, frees the group, shuts the player down | `GameContext::func_80007D70` | matching | |
| `func_80009350` | starts the player, loads `GAMEMSC` | `GameContext::func_80007DE0` | matching | |
| `_._12Unk_80000830` | destructor: clears the instance | vtable | matching | |
| `__12Unk_80000830` | constructor: sets the instance | `GameContext::func_80007DE0` | matching | |
| `func_800094A0` | returns the instance | | matching | |

## Notes
- The directory changes are `GolStream::setCurrentDir`, an inline that copies into
  `D_80076404` (the `if (src)` test survives inlining). Its body is in the TU for now (see the
  report: it belongs in `include/types/gol_stream.h`).
