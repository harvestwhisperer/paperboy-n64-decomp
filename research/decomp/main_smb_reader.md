# src/main/smb_reader — the `.SMB` reader (effect names of a sound set)

## Summary
- Purpose: `SfxSet_ReadSmb(name, slot)` parses `<name>.SMB` with a `GolBinParser`: `[count] {`
  then per effect a string (the effect name, cut at '.', `Name8_Copy`) and a token 0x29 or
  0x2A (the effect's flag), stored into set `slot` of the table `gSfxSetTable`
  (`allocateNames__11SfxSetTableUcUl`/`setEffectName__11SfxSetTablePCcUcUsl`, `sfx_set_table`). Called by `SfxSet::load__6SfxSetPCcUc`.
- Strings: `"SMB"` (sound effect name list, the file's extension), then junk
  (`pad/main_80005524`).
- Versions: identical code; the junk after the string differs.
- Matching notes: the second token read is a virtual `nextToken` call through a pointer (an
  inline string reader), and the closing `expectToken(6)` goes through an inline
  `expectCloseBrace`: both as file-local inline helpers.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `SfxSet_ReadSmb` | read `<name>.SMB` into set `slot` | `sfx_set` | matching | |
