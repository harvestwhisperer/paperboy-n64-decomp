# src/main/sfx_set — SfxSet, a named sound-effect set

## Summary
- Purpose: a sound bank (`MusSoundBank`, made by the player `gGameMusic`) with, per effect, an
  8-character name and a flag, read from the set's `.SMB` script (`smb_reader`). `load__6SfxSetPCcUc`
  loads the bank `<name>` from `GAMEDATA\AUDIO\AUDION64` and the names from `GAMEDATA\AUDIO`;
  `findEffect__6SfxSetPCc` finds an effect by name (case-insensitive, `Name8_ICompare`); `unload__6SfxSet`
  unloads. Used only through the set table of `sfx_set_table` (`allocateNames__11SfxSetTableUcUl`, `setEffectName__11SfxSetTablePCcUcUsl`,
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
| `findEffect__6SfxSetPCc` | index of a named effect, or -1 | `sfx_set_table` | matching | |
| `freeNames__6SfxSet` | free the names | `sfx_set_table` | matching | |
| `setEffectName__6SfxSetPCcUsl` | set effect i's name and flag | `sfx_set_table` | matching | |
| `allocateNames__6SfxSetUl` | allocate names and flags | `sfx_set_table` | matching | |
| `unload__6SfxSet` | unload (flags, bank) | `sfx_set_table` | matching | |
| `load__6SfxSetPCcUc` | load bank and names | `sfx_set_table` | matching | |
| `_._6SfxSet` | destructor (empty) | `sfx_set_table` | NON_MATCHING tier 1: matches, waits for its mangled name | `_._6SfxSet` |
| `__6SfxSet` | constructor | `sfx_set_table` | matching | (`__6SfxSet`) |

## Reported to the coordinator
- Renames (`auto`): `_._6SfxSet _._6SfxSet`, `__6SfxSet __6SfxSet`.
- `GolStream::setCurrentDir` is defined inline here too (and in `spb_reader`, `srb_reader` drafts):
  drop these copies once `gol_stream.h` has the inline body (W1's item).
- `name_utils.h` (new): `Name8_ToString`/`Name8_ToBaseName`/`Name8_ICompare`/`Name8_MakeFileName`/
  `Name8_Copy` are 8-character name helpers (copy, strip extension, case-insensitive compare,
  `name.ext`, copy and cut at '.'); `sfx_set_table.h` (new): the set table wrappers.
