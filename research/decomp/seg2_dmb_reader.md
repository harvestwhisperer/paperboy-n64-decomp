# src/seg2/dmb_reader — the `.DMB` reader

## Summary
- Purpose: `Dmb_Read(name)` reads `<name>.DMB` into the entry table `gDemoRecording`
  (`DemoRecording`, demo_recording): tokens 0x2A pool size, 0x2B `unk0`, 0x27 two ints
  (`setHeader__13DemoRecordingll`), 0x2C the entries: `[count]` (`allocate__13DemoRecordingll(count, poolSize)`), then per
  entry `{ 0x2D repeat, 0x2E float (up to two), 0x2F [n] { n pairs: key token - 0x33, int } }`;
  then rewinds the table. Called by game_session's `create__11GameSessionPCcl` (game state setup).
- Strings: `".DMB"`.
- Data owned: `.rodata` `D_800B1F40` (`".DMB"`, scope `literal`; the rest of its word is junk,
  `RODATA_JUNK`; then `pad/seg2_800B1F48`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Dmb_Read` | read `<name>.DMB` | game_session | matching | |
