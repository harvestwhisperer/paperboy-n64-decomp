# src/main/gol_text_parser — GolTextParser, the do-nothing text-file parser

## Summary
- Purpose: `GolTextParser`, a `GolFileParser` whose own virtuals do nothing: `parseError` is
  empty, `nextToken` and `vfunc21` return 1, `getExtension` returns `".txt"`, `selectDriver`
  is empty. The text-file parsers of `cmb_model_part_track_data`, `gol_model_material_table`, `gol_model_base` and seg2 derive from it
  (their vtables are local copies; paperboy-n64's OtherBird).
- Strings: `"file %s\non line %d\n"` (`D_80004250`, a literal) through the global pointer
  `gTextParserErrorFormat` (.data, new row, moved out of `mus_sound_voice`'s `.data` piece; then 12 bytes of
  padding, `pad/main_80076154`), the twin of `gol_bin_parser`'s `gBinParserErrorFormat = "file %s\n"`;
  `".txt"` (`D_80004264`, a literal).
- Data owned: `.rodata` the two literals and `_vt.13GolTextParser` (new row, 0x80004270); `.data`
  `gTextParserErrorFormat`. The TU is complete: its object carries every section.
- Types: `GolTextParser` (`include/types/gol_file_parser.h`), comment corrected (it has its own
  vtable here).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `parseError__13GolTextParserl` | nothing | matching | |
| `lookupKeyword__13GolTextParserPcl` | `vfunc21`: returns 1 | matching | |
| `nextToken__13GolTextParser` | returns 1 | matching | |
| `getExtension__13GolTextParser` | `".txt"` | matching | |
| `selectDriver__13GolTextParserPCc` | nothing | matching | |
| `_._13GolTextParser` | the implicit destructor (calls `GolFileParser`'s), after the vtable | matching (compiled as `_._13GolTextParser`) | `_._13GolTextParser` |

## Reported to the coordinator
- Rename `_._13GolTextParser _._13GolTextParser` (auto; the compiler's name for the destructor; only
  this TU's vtable refers to it).
- Row `D_80004260` deleted: it was the `"%d\n"` tail of the `"file %s\non line %d\n"` literal.
- `.data` owner: `gTextParserErrorFormat` (0x80076150) is this TU's, not `mus_sound_voice`'s.
