# src/main/sfx_set_table — SfxSetTable, the loaded sound sets

## Summary
- Purpose: `SfxSetTable` (0x14 bytes, made by `SfxPlayer`, sfx_player, held in its `sets`),
  singleton `gSfxSetTable`: up to three `SfxSet` sound sets (sfx_set: a bank and 8-character
  effect names with a flag each). Sizes and names a set's effects (for smb_reader's `.SMB`
  reader), frees the names, finds an effect by name (returns `set << 16 | index`, or -1; for
  spb_reader's `.SPB` reader), loads a set (`new SfxSet`, `load__6SfxSetPCcUc(name, slot)`),
  unloads all (deleting them, last first).
- Strings: none. Data owned: `.data` `gSfxSetTable` (defined in the C; 12 bytes of padding after
  it, `pad/main_80076D44`).
- Types: `SfxSetTable` (`include/types/sound_front_end.h`): every function is a method now (they
  were free functions on `void*`); `SfxPlayer::unkC` is `sets`, typed.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `allocateNames__11SfxSetTableUcUl` | size set `slot` for `count` effects | smb_reader | matching | |
| `setEffectName__11SfxSetTablePCcUcUsl` | name effect `i` of set `slot`, with its flag | smb_reader | matching | |
| `freeAllNames__11SfxSetTable` | free every set's names | `SfxPlayer::attachListener__9SfxPlayer` | matching | |
| `findEffect__11SfxSetTablePCc` | find an effect by name | spb_reader | matching | |
| `loadSet__11SfxSetTablePCc` | load a set | `SfxPlayer::loadSet__9SfxPlayerPCc` | matching | |
| `unloadAll__11SfxSetTable` | unload and delete every set | `SfxPlayer::shutdown__9SfxPlayer` | matching | |
| `activate__11SfxSetTable` | activate | `SfxPlayer::startup__9SfxPlayer` | matching | |
| `_._11SfxSetTable` | destructor | | matching | |
| `__11SfxSetTable` | constructor (asm label) | | matching | |

## Reported to the coordinator
- Renames: `_._11SfxSetTable _._11SfxSetTable`, `__11SfxSetTable __11SfxSetTable` (auto).
- Call sites changed to method calls: sfx_player (`sets`), smb_reader, spb_reader.
