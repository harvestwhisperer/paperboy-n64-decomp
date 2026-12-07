# src/main/n64_frame_buffer — N64FrameBuffer, the double-buffered frame buffer

## Summary
- Purpose: `N64FrameBuffer : GolDisplaySurface` (paperboy-n64 `StructYYSubA8Inner1`): two 16-bit
  RGBA5551 buffers (`unk18` front, `unk38` back) allocated from the heap `gFrameBufferHeapId`; slot 14
  allocates both, clears them, unblanks the VI on the draw state's first swap and shows the front
  one; slot 6 swaps; slot 13 copies front to back.
- Data owned: `.data` `gFrameBufferHeapId` (the heap id, -1 = default, set by `N64FrameBuffer_SetHeapId`); `.rodata`
  the `""` literal passed to the allocation assert, `_vt.14N64FrameBuffer`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `fillBuffers__14N64FrameBufferUl` | fill both buffers with a colour | | matching | |
| `copyFrontToBack__14N64FrameBufferPvssl` | `vfunc13`: copy front to back | vtable | matching | |
| `lock__14N64FrameBufferPPUcPll` | `vfunc2`: lock the back buffer | vtable | matching | |
| `swapBuffers__14N64FrameBufferl` | `vfunc6`: swap | vtable | matching | |
| `N64FrameBuffer_SetHeapId` | set the allocation heap | | matching | |
| `release__14N64FrameBuffer` | `vfunc15`: free both buffers | vtable, dtor | matching | |
| `allocate__14N64FrameBufferP12GolDrawStatellUl` | `vfunc14`: allocate and show | vtable | matching | |
| `_._14N64FrameBuffer`, `__14N64FrameBuffer` | destructor, constructor | | matching | |
