# src/seg2/tu_E3380 — Unk_8011AFC4 constructor and destructor

## Summary
- Purpose: a small non-polymorphic record (paperboy-n64 `Koala`, `src/koala.cpp`): the
  constructor sets `unk0 = 0x27` and clears the rest; the destructor is empty.
- Data owned: none.
- Types: `Unk_8011AFC4` in `include/types/unk_8011AFC4.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_8011AFC4` | destructor (frees when bit 0 of the flag is set) | | matching | |
| `__12Unk_8011AFC4` | constructor | | matching | |
