# src/main/tu_4CD90 — SfxSet, a named sound-effect set

## Summary
- Purpose: a sound bank (`MusSoundBank`, made by the player `gGameMusic`) with, per effect, an
  8-character name and a flag, read from the set's `.SMB` script (`tu_4ECE0`). `load__6SfxSetPCcUc`
  loads the bank `<name>` from `GAMEDATA\AUDIO\AUDION64` and the names from `GAMEDATA\AUDIO`;
  `findEffect__6SfxSetPCc` finds an effect by name (case-insensitive, `Name8_ICompare`); `unload__6SfxSet`
  unloads. Used only through the set table of `tu_4D0D0` (`allocateNames__11SfxSetTableUcUl`, `setEffectName__11SfxSetTablePCcUcUsl`,
  `findEffect__11SfxSetTablePCc`, `loadSet__11SfxSetTablePCc`, `unloadAll__11SfxSetTable`; the table is `gSfxSetTable`).
- Strings: `"GAMEDATA\AUDIO\AUDION64"`, `"GAMEDATA\AUDIO"`, `"GAMEDATA"` (current directory for
  the loads: inline `GolStream::setCurrentDir`).
- Data owned: `.rodata` the strings (literals), 3 zero bytes (`RODATA_JUNK`), junk
  (`pad/main_800054C4`).
- Types: `SfxSet` in `include/types/audio.h` (named after its constructor: no vtable).
- Versions: identical code; the junk after the strings differs (us: a stale vtable copy).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `findEffect__6SfxSetPCc` | index of a named effect, or -1 | `tu_4D0D0` | matching | |
| `freeNames__6SfxSet` | free the names | `tu_4D0D0` | matching | |
| `setEffectName__6SfxSetPCcUsl` | set effect i's name and flag | `tu_4D0D0` | matching | |
| `allocateNames__6SfxSetUl` | allocate names and flags | `tu_4D0D0` | matching | |
| `unload__6SfxSet` | unload (flags, bank) | `tu_4D0D0` | matching | |
| `load__6SfxSetPCcUc` | load bank and names | `tu_4D0D0` | matching | |
| `_._6SfxSet` | destructor (empty) | `tu_4D0D0` | NON_MATCHING tier 1: matches, waits for its mangled name | `_._6SfxSet` |
| `__6SfxSet` | constructor | `tu_4D0D0` | matching | (`__6SfxSet`) |

## Reported to the coordinator
- Renames (`auto`): `_._6SfxSet _._6SfxSet`, `__6SfxSet __6SfxSet`.
- `GolStream::setCurrentDir` is defined inline here too (and in `tu_4E9C0`, `tu_4EE50` drafts):
  drop these copies once `gol_stream.h` has the inline body (W1's item).
- `tu_DD50.h` (new): `Name8_ToString`/`Name8_ToBaseName`/`Name8_ICompare`/`Name8_MakeFileName`/
  `Name8_Copy` are 8-character name helpers (copy, strip extension, case-insensitive compare,
  `name.ext`, copy and cut at '.'); `tu_4D0D0.h` (new): the set table wrappers.
