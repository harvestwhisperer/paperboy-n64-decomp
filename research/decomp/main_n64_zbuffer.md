# src/main/n64_zbuffer — N64ZBuffer, a 16-bit surface attached to another (paperboy-n64 `Tenrec`)

## Summary
- Purpose: `GolAttachedSurface` subclass: `allocate__10N64ZBufferlP10GolSurface` allocates a 16-bit buffer the size of a
  source surface and keeps the source (0x30); `free__10N64ZBuffer` frees it. `setHeapId__10N64ZBufferl` sets its
  heap id `gZBufferHeapId`.
- Data owned: `.rodata` `""` (literal), `_vt.10N64ZBuffer`, junk after (`pad/main_80003A78`);
  `.data` `gZBufferHeapId` (heap id, -1), defined in C now that the TU is complete (junk after:
  `pad/main_800740C4`).
- Types: `N64ZBuffer` in `include/types/n64_z_buffer.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `free__10N64ZBuffer` | free the buffer, clear the size | matching |
| `allocate__10N64ZBufferlP10GolSurface` | allocate a 16-bit copy of a surface's size | matching |
| `setHeapId__10N64ZBufferl` | static: set the heap id | matching |
| `_._10N64ZBuffer` | destructor | matching |
| `__10N64ZBuffer` | constructor | matching |
