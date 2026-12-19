# src/seg2/udb_reader — the level-list reader

## Summary
- Purpose: `Udb_Read(path, create)` reads the level list with a `GolBinParser`: token 0x47,
  then settings for `gRoute` (tokens 0x48/0x49 its `unkB10` flag, 0x4A..0x4E five ints
  through `Route::setThreshold__5RoutelSc(index, (u8)value)` into `unkB08[]`), then `gSecondsPerSubscriber`,
  `gPerfectTimeBonus`, `gDeliveryTimeBonus` (tokens 0x30, 0x2F, 0x2E; the round clock adds `gSecondsPerSubscriber` seconds
  per `unkB05`), then `[count]` levels of `gLevelTable` (`LevelTable`, level_table): with `create`
  set each comes from `addLevel__10LevelTable`, else from `levels[i]`. Per level tokens 0x28..0x46 fill
  `LevelInfo`: names at 0x4 and 0xC, words at 0x14..0x38, the kind at 0x24 (tokens
  0x39..0x40 give 0, 1, 3, 2, 4, 5, 7, 6), RGB triples at 0x44/0x48/0x4C/0x50, flags at
  0x54/0x58 (0x58 and 0x1C forced while `GameSubContext::unk10` is set), and a byte list (count
  at 0x3C, `new[]` at 0x40).
- Matching. The one function compiles to the same code at `-O2` and `-O3`; built `-O2`. The sections outside the token loops go
  through a `GolFileParser*` of their block, the loops use the object; `mode` is set through an inline setter.
- Data: none of its own (`.rodata` its three jump tables).
- Versions: identical.

## Reported to the coordinator
- `Route` (R2's, gRoute) fields used: `unkB05`..`unkB07`, `unkB08[8]`, `unkB10`.
- `Route::setThreshold` takes a `u8` (the caller masks the value): its name should be `setThreshold__5RoutelUc`; the header keeps the old
  one through an asm label until the rename.
