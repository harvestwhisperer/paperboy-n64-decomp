# src/seg2/tu_8F7D0 — the level-list reader (draft)

## Summary
- Purpose: `func_800C73F0(path, create)` reads the level list with a `GolBinParser`: token 0x47,
  then settings for `D_80128720` (tokens 0x48/0x49 its `unkB10` flag, 0x4A..0x4E five ints
  through `Unk_800F7678::func_800F6EC4(index, (u8)value)` into `unkB08[]`), then `D_80127490`,
  `D_80127494`, `D_80127498` (tokens 0x30, 0x2F, 0x2E; the round clock adds `D_80127490` seconds
  per `unkB05`), then `[count]` levels of `D_80127330` (`Unk_800B4860`, tu_94AA0): with `create`
  set each comes from `func_800CDA70`, else from `levels[i]`. Per level tokens 0x28..0x46 fill
  `Unk_800CDEF0`: names at 0x4 and 0xC, words at 0x14..0x38, the kind at 0x24 (tokens
  0x39..0x40 give 0, 1, 3, 2, 4, 5, 7, 6), RGB triples at 0x44/0x48/0x4C/0x50, flags at
  0x54/0x58 (0x58 and 0x1C forced while `GameSubContext::unk10` is set), and a byte list (count
  at 0x3C, `new[]` at 0x40).
- Status (pass 4): NON_MATCHING tier 2 (registers and scheduling; 0x10 bytes smaller). String
  tokens are read through a `static inline` helper (a virtual call, as in tu_4ECE0).
- Data: none of its own (`.rodata` its three jump tables).
- Versions: identical.

## Reported to the coordinator
- `Unk_800F7678` (R2's, D_80128720) fields used: `unkB05`..`unkB07`, `unkB08[8]`, `unkB10`.
