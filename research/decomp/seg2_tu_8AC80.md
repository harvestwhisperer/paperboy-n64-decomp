# src/seg2/tu_8AC80 — the `.DMB` reader

## Summary
- Purpose: `func_800C28A0(name)` reads `<name>.DMB` into the entry table `D_801272E0`
  (`Unk_800CB588`, tu_93480): tokens 0x2A pool size, 0x2B `unk0`, 0x27 two ints
  (`func_800CB2A8`), 0x2C the entries: `[count]` (`func_800CB45C(count, poolSize)`), then per
  entry `{ 0x2D repeat, 0x2E float (up to two), 0x2F [n] { n pairs: key token - 0x33, int } }`;
  then rewinds the table. Called by tu_86D20's `func_800BE9EC` (game state setup).
- Strings: `".DMB"`.
- Data owned: `.rodata` `D_800B1F40` (`".DMB"`, scope `literal`; the rest of its word is junk,
  `RODATA_JUNK`; then `pad/seg2_800B1F48`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800C28A0` | read `<name>.DMB` | tu_86D20 | matching | |
