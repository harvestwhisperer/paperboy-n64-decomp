# src/main/tu_3BEB0 — Unk_80003A08, a 16-bit surface attached to another (paperboy-n64 `Tenrec`)

## Summary
- Purpose: `GolAttachedSurface` subclass: `func_8003B2FC` allocates a 16-bit buffer the size of a
  source surface and keeps the source (0x30); `func_8003B2B0` frees it. `func_8003B3A0` sets its
  heap id `D_800740C0`.
- Data owned: `.rodata` `""` (literal), `_vt.12Unk_80003A08`, junk after (`pad/main_80003A78`);
  `.data` `D_800740C0` (heap id, -1), defined in C now that the TU is complete (junk after:
  `pad/main_800740C4`).
- Types: `Unk_80003A08` in `include/types/unk_80003A08.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8003B2B0` | free the buffer, clear the size | matching |
| `func_8003B2FC` | allocate a 16-bit copy of a surface's size | matching |
| `func_8003B3A0` | static: set the heap id | matching |
| `_._12Unk_80003A08` | destructor | matching |
| `__12Unk_80003A08` | constructor | matching |
