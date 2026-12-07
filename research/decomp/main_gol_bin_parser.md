# src/main/gol_bin_parser — GolBinParser, the binary token-file parser

## Summary
- Purpose: `GolBinParser` (Lego Racers name, tentative), the `GolFileParser` for binary token
  files (default extension ".bin"): `selectDriver` builds the path (adding or replacing the
  extension) and opens the stream; `nextToken` decodes one token (strings, ints, floats,
  fixed-point and byte forms, repeat/array/struct-definition tokens; see `ParrotToken`).
- Strings: "file %s\n" (`D_80004320`, through `gBinParserErrorFormat`: the error message prefix), ""
  (assert), ".bin".
- Data owned: `.rodata` "file %s\n", "", ".bin", the `nextToken` jump table, three float
  constants (1/4096, 1/32, 1/127), `_vt.12GolBinParser`, junk (`pad/main_80004448`); `.data`
  `gBinParserErrorFormat` (defined in the C as a string pointer, which places "file %s\n" first), padding
  (`pad/main_80076164`).
- Types: `GolBinParser` in `include/types/gol_bin_parser.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `selectDriver__12GolBinParserPCc` | build path, open | vtable | matching | |
| `nextToken__12GolBinParser` | decode one token | vtable | matching | |
| `parseError__12GolBinParserl` | format message, assert | vtable | matching | |
| `lookupKeyword__12GolBinParserPcl` | `vfunc21`: returns 1 | vtable | matching | |
| `readBytes__12GolBinParserl`, `readStructDef__12GolBinParser` | | | matching | |
| `getExtension__12GolBinParser` | the set extension or ".bin" | vtable | matching | |
| `close__12GolBinParser`, `resetStream__12GolBinParser` | | | matching | |
| `__12GolBinParser`, `_._12GolBinParser` | constructor, implicit destructor | | matching | |
