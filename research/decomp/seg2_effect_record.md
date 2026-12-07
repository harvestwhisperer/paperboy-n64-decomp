# src/seg2/effect_record — EffectRecord constructor and destructor

## Summary
- Purpose: a small non-polymorphic record (paperboy-n64 `Koala`, `src/koala.cpp`): the
  constructor sets `unk0 = 0x27` and clears the rest; the destructor is empty.
- Data owned: none.
- Types: `EffectRecord` in `include/types/effect_record.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12EffectRecord` | destructor (frees when bit 0 of the flag is set) | | matching | |
| `__12EffectRecord` | constructor | | matching | |
