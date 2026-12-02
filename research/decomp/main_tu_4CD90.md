# src/main/tu_4CD90 — Unk_8004C4B0, a named sound-effect set

## Summary
- Purpose: a sound bank (`Unk_80004100`, made by the player `D_8006AB20`) with, per effect, an
  8-character name and a flag, read from the set's `.SMB` script (`tu_4ECE0`). `func_8004C360`
  loads the bank `<name>` from `GAMEDATA\AUDIO\AUDION64` and the names from `GAMEDATA\AUDIO`;
  `func_8004C190` finds an effect by name (case-insensitive, `func_8000D374`); `func_8004C2E0`
  unloads. Used only through the set table of `tu_4D0D0` (`func_8004C4D0`, `func_8004C4FC`,
  `func_8004C590`, `func_8004C618`, `func_8004C67C`; the table is `D_80076D40`).
- Strings: `"GAMEDATA\AUDIO\AUDION64"`, `"GAMEDATA\AUDIO"`, `"GAMEDATA"` (current directory for
  the loads: inline `GolStream::setCurrentDir`).
- Data owned: `.rodata` the strings (literals), 3 zero bytes (`RODATA_JUNK`), junk
  (`pad/main_800054C4`).
- Types: `Unk_8004C4B0` in `include/types/audio.h` (named after its constructor: no vtable).
- Versions: identical code; the junk after the strings differs (us: a stale vtable copy).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004C190` | index of a named effect, or -1 | `tu_4D0D0` | matching | |
| `func_8004C20C` | free the names | `tu_4D0D0` | matching | |
| `func_8004C244` | set effect i's name and flag | `tu_4D0D0` | matching | |
| `func_8004C2A0` | allocate names and flags | `tu_4D0D0` | matching | |
| `func_8004C2E0` | unload (flags, bank) | `tu_4D0D0` | matching | |
| `func_8004C360` | load bank and names | `tu_4D0D0` | matching | |
| `_._12Unk_8004C4B0` | destructor (empty) | `tu_4D0D0` | NON_MATCHING tier 1: matches, waits for its mangled name | `_._12Unk_8004C4B0` |
| `__12Unk_8004C4B0` | constructor | `tu_4D0D0` | matching | (`__12Unk_8004C4B0`) |

## Reported to the coordinator
- Renames (`auto`): `_._12Unk_8004C4B0 _._12Unk_8004C4B0`, `__12Unk_8004C4B0 __12Unk_8004C4B0`.
- `GolStream::setCurrentDir` is defined inline here too (and in `tu_4E9C0`, `tu_4EE50` drafts):
  drop these copies once `gol_stream.h` has the inline body (W1's item).
- `tu_DD50.h` (new): `func_8000D2C0`/`func_8000D2FC`/`func_8000D374`/`func_8000D5CC`/
  `func_8000D270` are 8-character name helpers (copy, strip extension, case-insensitive compare,
  `name.ext`, copy and cut at '.'); `tu_4D0D0.h` (new): the set table wrappers.
