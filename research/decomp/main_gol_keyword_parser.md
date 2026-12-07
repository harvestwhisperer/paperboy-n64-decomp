# src/main/gol_keyword_parser — GolKeywordParser, a parser with a keyword table

## Summary
- Purpose: `GolKeywordParser` (paperboy-n64's `Magpie`), a subclass of `GolTextParser`
  (paperboy-n64's `OtherBird`, a concrete `GolFileParser`). `prepare` sorts a keyword table
  (`GolKeywordParser_Entry`: length, value, name) by first letter with `qsort` and builds a
  per-letter index (`alphaIndex`, 27 entries); `vfunc21` looks a word up with `strnicmp`.
- Data owned: `.rodata` `_vt.16GolKeywordParser`.
- Types: `GolTextParser`, `GolKeywordParser`, `GolKeywordParser_Entry` added to
  `include/types/gol_file_parser.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `prepare__16GolKeywordParser` | sort and index the table | | matching | |
| `lookupKeyword__16GolKeywordParserPcl` | `vfunc21`: keyword lookup | vtable | matching | |
| `GolKeywordParser_CompareEntries` | qsort comparator (static) | `prepare` | matching | `compareByFirstLetter` (paperboy-n64; behaviour) |
| `__16GolKeywordParser` | constructor | | matching | |
| `getLastMatch__16GolKeywordParser`, `isReady__16GolKeywordParser` | accessors | | matching | |
| `_._16GolKeywordParser` | implicit destructor | | matching | |

## Reported to the coordinator
- New types `GolTextParser` (paperboy-n64 `OtherBird`, methods in `gol_text_parser`), used by
  `GolKeywordParser` here and by other workers' parser subclasses (`Corella`, `Rosella`,
  `Lorikeet`, `JabiruParrot` in paperboy-n64).
