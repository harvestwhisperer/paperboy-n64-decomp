# src/main/tu_4ECE0 — the `.SMB` reader (effect names of a sound set)

## Summary
- Purpose: `func_8004E0E0(name, slot)` parses `<name>.SMB` with a `GolBinParser`: `[count] {`
  then per effect a string (the effect name, cut at '.', `func_8000D270`) and a token 0x29 or
  0x2A (the effect's flag), stored into set `slot` of the table `D_80076D40`
  (`func_8004C4D0`/`func_8004C4FC`, `tu_4D0D0`). Called by `Unk_8004C4B0::func_8004C360`.
- Strings: `"SMB"` (sound effect name list, the file's extension), then junk
  (`pad/main_80005524`).
- Versions: identical code; the junk after the string differs.
- Matching notes: the second token read is a virtual `nextToken` call through a pointer (an
  inline string reader), and the closing `expectToken(6)` goes through an inline
  `expectCloseBrace`: both as file-local inline helpers.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004E0E0` | read `<name>.SMB` into set `slot` | `tu_4CD90` | matching | |
