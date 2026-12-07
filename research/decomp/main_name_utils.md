# src/main/name_utils — string helpers (fixed-point parse, 8/12-character names) and the random table

## Summary
- Purpose: free C-style helpers: a decimal-to-20.12 fixed-point parser, 8- and 12-character name
  fields (copy, read as a string, cut at the extension, case-insensitive compare), `name.ext`
  building, bounded append, and the seed of the game's table-driven random numbers.
- Strings: `"."` (`D_80000CE0`, a literal) and `gEmptyName`, a one-byte zero array standing for
  `""` where a name is NULL. It has to be a global array defined after the functions: a `""`
  literal (or a `static const` array, which the compiler turns into one) would come before
  `"."`. Then 3 bytes of junk (`RODATA_JUNK`) and the pad `pad/main_80000CE8`.
- Data owned: `.data` `gRandTable` (1024 random numbers 0..1023, `u16`) and `gRandIndex` (its
  read index; callers inline `idx = (idx + 1) & 0x3FF; gRandTable[idx]`), then 12 zero bytes
  (`pad/main_8006B5E4`). The unreferenced cosine table at 0x8006B5F0 now starts `math`'s
  `.data` (new row `gCosTable`; that TU's acos table `gAcosTable` follows it).
- Types: none.
- Versions: identical.
- Source: paperboy-n64 `src/DD50.cpp` (its `str_to_fixed` draft now matches).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Str_ParseFixed` | parses "[-]int[.frac]" as 20.12 fixed point, returned as a float | none | matching | |
| `Name8_Copy` | copies an 8-char name, NULs every dot | ~70 (seg2/seg3 loaders) | matching | |
| `Name8_ToString` | reads an 8-char field as a string (NULL: "") | ~20 | matching | |
| `Name8_ToBaseName` | the same, cut at a dot (tests only the first char: bug) | ~50 | matching | |
| `Name8_ICompare` | case-insensitive compare of two 8-char fields | ~25 | matching | |
| `Name12_Copy` | `strncpy(dst, src, 12)` | none | matching | |
| `Name12_ToString` | `Name8_ToString` for 12 chars | none | matching | |
| `Name12_ToBaseName` | `Name8_ToBaseName` for 12 chars | none | matching | |
| `Name12_ICompare` | `Name8_ICompare` for 12 chars | none | matching | |
| `Name8_MakeFileName` | builds "name.ext" (8-char name) | ~30 | matching | |
| `Str_AppendBounded` | appends while `strlen(dst) < maxLen` | `track_obj_manager`, `game_object_manager` | matching | |
| `Rand_Seed` | seeds `gRandIndex` from `osGetTime` | none | matching | |

## Open questions
- `Name8_ICompare`, `Name12_ICompare`, `Str_AppendBounded` keep paperboy-n64's m2c-shaped loops; the
  plain `while (n--)` forms tried here differ in block layout.

## Reported to the coordinator
- Nothing to rename on evidence (paperboy-n64's `filename_*`/`str_to_fixed` are nicknames).
- `.data` owner: the cosine table `gCosTable` moves from `name_utils`'s piece to `math`'s
  (open item of phase 5).
