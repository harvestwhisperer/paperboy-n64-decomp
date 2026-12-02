# src/seg2/tu_8F7D0 — the level-list reader (asm)

## Summary
- Purpose: `func_800C73F0(path, create)` reads the level list with a `GolBinParser`: token 0x47,
  then settings for `D_80128720` (tokens 0x48/0x49 its 0xB10 flag, 0x4A..0x4E five ints through
  `func_800F6EC4(owner, index, (u8)value)`), then `D_80127490`, `D_80127494`, `D_80127498`
  (tokens 0x30, 0x2F, 0x2E), then `[count]` level entries of `D_80127330` (`Unk_80127330`,
  tu_94AA0): with `create` set each comes from `func_800CDA70`, else from `unk4C[i]`. Per entry
  tokens 0x28..0x46: names at 0x4 and 0xC (`func_800CDE30`, `func_8000D2FC`), words at
  0x14..0x38, a kind at 0x24 (tokens 0x39..0x40 give 0, 1, 3, 2, 4, 5, 7, 6), RGB byte triples
  at 0x44/0x48/0x4C/0x50, flags at 0x54/0x58 (0x58 and 0x1C forced while
  `GameSubContext::unk10` is set), and a byte list (count at 0x3C, `new[]` at 0x40).
- Status: asm. Writing it needs the fields of `Unk_80127330_Entry` (game.h, S4's tu_94AA0
  class), which only has `unk20`/`unk24` named; reported instead of changed.

## Reported to the coordinator
- `Unk_80127330_Entry` fields (0x5C bytes at least): 0x04 char[8] name, 0x0C char[8], 0x14,
  0x18, 0x1C, 0x20, 0x24 (kind), 0x28, 0x2C, 0x30, 0x34, 0x38 words, 0x3C u8 count, 0x40 u8*
  list, 0x44/0x48/0x4C/0x50 three-byte colours, 0x54, 0x58 words.
