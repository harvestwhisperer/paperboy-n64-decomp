# src/main/gol_file_parser — GolFileParser, the token-file parser base

## Summary
- Purpose: `GolFileParser` (Lego Racers name, tentative), a `RomFile` that reads typed tokens
  (`ParrotToken`): fast paths in `readFloat`/`readInt` decode straight from the archive
  driver's data, otherwise `nextToken` (subclass). Repeat/array/struct token sequences
  (`nextRepeatedToken`, the array sequence `sArrayTokenSequence`), expect/brace helpers, error
  formatting (`ioError` with "I/O error occurred\nfile %s\n", `errorMessage` from the table
  `gParseErrorMessages`).
- Built `-O3`: `readFloat`, `readInt`, `expectToken` in place, the rest is the tail in reverse source order. Whole.
- Strings: the parser error messages (`gIoErrorFormat`, `gParseErrorMessages`), "" (the asserts), ".txt" (`getExtension`).
- Data owned: `.rodata` the strings, jump tables, `_vt.13GolFileParser`, `sArrayTokenSequence` (static const array);
  `.data` `gIoErrorFormat`, `gParseErrorMessages`.
- Types: `GolFileParser`, `ParrotToken`, `GolStreamBufferView` in `include/types/gol_file_parser.h`
  (asm labels added to ten methods paperboy-n64 named but the atlas keeps as placeholders).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `readFloat__13GolFileParser` | | | matching | |
| `readInt__13GolFileParser` | | | matching (open: what stood between storing `intValue` and the common `return` of the TOKEN_INT case; `do { } while (0)` gives the ROM's order) | |
| `expectToken__13GolFileParserl` … `init__13GolFileParser` | | | matching | |
| `_._13GolFileParser`, `__13GolFileParser` | | | matching | |
| `getString__13GolFileParser` … `readToken__13GolFileParserl` | accessors and expect helpers | | matching | `getInt__13GolFileParser` (994), `getFloat` (9A0), `pushBack` (9B8), `getCurrentType` (9C4), `getPath` (9D0), `expectCloseBrace` (A4C), `expectOpenBrace` (A68), `expectCloseBracket` (A84), `expectOpenBracket` (AA0), `readToken__13GolFileParserl` (ABC) — paperboy-n64, tentative |
