# src/main/tu_DD50 — string helpers (fixed-point parse, 8/12-character names) and the random table

## Summary
- Purpose: free C-style helpers: a decimal-to-20.12 fixed-point parser, 8- and 12-character name
  fields (copy, read as a string, cut at the extension, case-insensitive compare), `name.ext`
  building, bounded append, and the seed of the game's table-driven random numbers.
- Strings: `"."` (`D_80000CE0`, a literal) and `D_80000CE4`, a one-byte zero array standing for
  `""` where a name is NULL. It has to be a global array defined after the functions: a `""`
  literal (or a `static const` array, which the compiler turns into one) would come before
  `"."`. Then 3 bytes of junk (`RODATA_JUNK`) and the pad `pad/main_80000CE8`.
- Data owned: `.data` `D_8006ADE0` (1024 random numbers 0..1023, `u16`) and `D_8006B5E0` (its
  read index; callers inline `idx = (idx + 1) & 0x3FF; D_8006ADE0[idx]`), then 12 zero bytes
  (`pad/main_8006B5E4`). The unreferenced cosine table at 0x8006B5F0 now starts `tu_E2C0`'s
  `.data` (new row `D_8006B5F0`; that TU's acos table `D_8006C5F0` follows it).
- Types: none.
- Versions: identical.
- Source: paperboy-n64 `src/DD50.cpp` (its `str_to_fixed` draft now matches).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8000D150` | parses "[-]int[.frac]" as 20.12 fixed point, returned as a float | none | matching | |
| `func_8000D270` | copies an 8-char name, NULs every dot | ~70 (seg2/seg3 loaders) | matching | |
| `func_8000D2C0` | reads an 8-char field as a string (NULL: "") | ~20 | matching | |
| `func_8000D2FC` | the same, cut at a dot (tests only the first char: bug) | ~50 | matching | |
| `func_8000D374` | case-insensitive compare of two 8-char fields | ~25 | matching | |
| `func_8000D438` | `strncpy(dst, src, 12)` | none | matching | |
| `func_8000D454` | `func_8000D2C0` for 12 chars | none | matching | |
| `func_8000D490` | `func_8000D2FC` for 12 chars | none | matching | |
| `func_8000D508` | `func_8000D374` for 12 chars | none | matching | |
| `func_8000D5CC` | builds "name.ext" (8-char name) | ~30 | matching | |
| `func_8000D620` | appends while `strlen(dst) < maxLen` | `tu_90C10`, `tu_BA380` | matching | |
| `func_8000D690` | seeds `D_8006B5E0` from `osGetTime` | none | matching | |

## Open questions
- `func_8000D374`, `func_8000D508`, `func_8000D620` keep paperboy-n64's m2c-shaped loops; the
  plain `while (n--)` forms tried here differ in block layout.

## Reported to the coordinator
- Nothing to rename on evidence (paperboy-n64's `filename_*`/`str_to_fixed` are nicknames).
- `.data` owner: the cosine table `D_8006B5F0` moves from `tu_DD50`'s piece to `tu_E2C0`'s
  (open item of phase 5).
