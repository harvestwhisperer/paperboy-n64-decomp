# src/main/tu_40CC0 — Unk_800400C0, the do-nothing text-file parser

## Summary
- Purpose: `Unk_800400C0`, a `GolFileParser` whose own virtuals do nothing: `parseError` is
  empty, `nextToken` and `vfunc21` return 1, `getExtension` returns `".txt"`, `selectDriver`
  is empty. The text-file parsers of `tu_21010`, `tu_21F80`, `tu_23450` and seg2 derive from it
  (their vtables are local copies; paperboy-n64's OtherBird).
- Strings: `"file %s\non line %d\n"` (`D_80004250`, a literal) through the global pointer
  `D_80076150` (.data, new row, moved out of `tu_40790`'s `.data` piece; then 12 bytes of
  padding, `pad/main_80076154`), the twin of `tu_40D10`'s `D_80076160 = "file %s\n"`;
  `".txt"` (`D_80004264`, a literal).
- Data owned: `.rodata` the two literals and `_vt.12Unk_800400C0` (new row, 0x80004270); `.data`
  `D_80076150`. The TU is complete: its object carries every section.
- Types: `Unk_800400C0` (`include/types/gol_file_parser.h`), comment corrected (it has its own
  vtable here).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `parseError__12Unk_800400C0l` | nothing | matching | |
| `func_800400C8` | `vfunc21`: returns 1 | matching | |
| `nextToken__12Unk_800400C0` | returns 1 | matching | |
| `getExtension__12Unk_800400C0` | `".txt"` | matching | |
| `selectDriver__12Unk_800400C0PCc` | nothing | matching | |
| `_._12Unk_800400C0` | the implicit destructor (calls `GolFileParser`'s), after the vtable | matching (compiled as `_._12Unk_800400C0`) | `_._12Unk_800400C0` |

## Reported to the coordinator
- Rename `_._12Unk_800400C0 _._12Unk_800400C0` (auto; the compiler's name for the destructor; only
  this TU's vtable refers to it).
- Row `D_80004260` deleted: it was the `"%d\n"` tail of the `"file %s\non line %d\n"` literal.
- `.data` owner: `D_80076150` (0x80076150) is this TU's, not `tu_40790`'s.
