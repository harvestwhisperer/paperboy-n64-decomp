# src/main/tu_2C6A0 — Unk_8002BD80, a display-list buffer

## Summary
- Purpose: `Unk_8002BD80` (paperboy-n64 `Bowerbird`, no vtable): an F3DEX2 display list of
  `capacity` `Gfx` words, allocated from the heap `D_80072BB0`; open/close (optional full sync,
  end, writeback), branch to another list, reserve space, toggle clipping.
- Data owned: `.data` `D_80072BB0` (the heap id, -1 = default, set by `func_8002BD30`); `.rodata`
  the `""` assert literal, then three junk bytes (`RODATA_JUNK`, per version) and
  `pad/main_80002904`.
- Versions: identical code; the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `disableClipping__12Unk_8002BD80`, `enableClipping__12Unk_8002BD80` | `G_CLIPPING` off / on | | matching | |
| `close__12Unk_8002BD80l` | end the list, write back the cache | | matching | |
| `branch__12Unk_8002BD80P12Unk_8002BD80` | `gSPDisplayList` to another list | | matching | |
| `func_8002BC14` | commit `n` reserved words | | matching | |
| `reserve__12Unk_8002BD80PP3GfxUl`, `clear__12Unk_8002BD80`, `open__12Unk_8002BD80lUl` | reserve, free, allocate | | matching | |
| `func_8002BD30` | set the allocation heap | | matching | |
| `_._12Unk_8002BD80`, `__12Unk_8002BD80` | destructor, constructor | | matching | |
