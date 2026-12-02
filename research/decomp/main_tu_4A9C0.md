# src/main/tu_4A9C0 — Unk_800052E0, a parser with a keyword table

## Summary
- Purpose: `Unk_800052E0` (paperboy-n64's `Magpie`), a subclass of `Unk_800400C0`
  (paperboy-n64's `OtherBird`, a concrete `GolFileParser`). `prepare` sorts a keyword table
  (`Unk_800052E0_Entry`: length, value, name) by first letter with `qsort` and builds a
  per-letter index (`alphaIndex`, 27 entries); `vfunc21` looks a word up with `strnicmp`.
- Data owned: `.rodata` `_vt.12Unk_800052E0`.
- Types: `Unk_800400C0`, `Unk_800052E0`, `Unk_800052E0_Entry` added to
  `include/types/gol_file_parser.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `prepare__12Unk_800052E0` | sort and index the table | | matching | |
| `func_80049F18` | `vfunc21`: keyword lookup | vtable | matching | |
| `func_8004A00C` | qsort comparator (static) | `prepare` | matching | `compareByFirstLetter` (paperboy-n64; behaviour) |
| `__12Unk_800052E0` | constructor | | matching | |
| `getLastMatch__12Unk_800052E0`, `isReady__12Unk_800052E0` | accessors | | matching | |
| `_._12Unk_800052E0` | implicit destructor | | matching | |

## Reported to the coordinator
- New types `Unk_800400C0` (paperboy-n64 `OtherBird`, methods in `tu_40CC0`), used by
  `Unk_800052E0` here and by other workers' parser subclasses (`Corella`, `Rosella`,
  `Lorikeet`, `JabiruParrot` in paperboy-n64).
