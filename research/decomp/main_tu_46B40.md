# src/main/tu_46B40 — GolFileParser, the token-file parser base

## Summary
- Purpose: `GolFileParser` (Lego Racers name, tentative), a `RomFile` that reads typed tokens
  (`ParrotToken`): fast paths in `readFloat`/`readInt` decode straight from the archive
  driver's data, otherwise `nextToken` (subclass). Repeat/array/struct token sequences
  (`nextRepeatedToken`, the array sequence `D_80004D50`), expect/brace helpers, error
  formatting (`ioError` with "I/O error occurred\nfile %s\n", `errorMessage` from the table
  `D_80076644`).
- Strings: the parser error messages (`D_80004A80`…, through `.data` `D_80076640`/`D_80076644`),
  "" (`D_80004C10`, assert), ".txt" and "" (`D_80004C14`).
- Data owned: `.rodata` the strings above (stubs), compiler literals and jump tables,
  `_vt.13GolFileParser`, `D_80004D50` (static const array); `.data` `D_80076640`,
  `D_80076644` (asm while `readInt` is).
- Types: `GolFileParser`, `ParrotToken`, `ParrotDriver` in `include/types/gol_file_parser.h`
  (asm labels added to ten methods paperboy-n64 named but the atlas keeps as placeholders).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `readFloat__13GolFileParser` | | | matching | |
| `readInt__13GolFileParser` | | | NON_MATCHING tier 2: TOKEN_INT case one instruction short | |
| `expectToken__13GolFileParserl` … `init__13GolFileParser` | | | matching | |
| `_._13GolFileParser`, `__13GolFileParser` | | | matching | |
| `func_8004698C` … `readToken__13GolFileParserl` | accessors and expect helpers | | matching | `getInt__13GolFileParser` (994), `getFloat` (9A0), `pushBack` (9B8), `getCurrentType` (9C4), `getPath` (9D0), `expectCloseBrace` (A4C), `expectOpenBrace` (A68), `expectCloseBracket` (A84), `expectOpenBracket` (AA0), `readToken__13GolFileParserl` (ABC) — paperboy-n64, tentative |
