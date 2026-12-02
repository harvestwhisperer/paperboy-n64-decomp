# src/main/tu_318E0 — N64RenderContext, the N64 render device (paperboy-n64 `318E0.c`)

## Summary
- Purpose: the `GolRenderDevice` implementation for the N64 (0xCD50 bytes; display lists,
  frame buffers). paperboy-n64 matched only two empty virtuals; the rest stays asm.
- Data owned: `.rodata` `_vt.16N64RenderContext` and the TU's literals (asm).
- Types: `N64RenderContext` in `include/types/render/gol_render_device.h`.
- Versions: `func_80036108` is us-only.
- Language: paperboy-n64 kept this TU as C; here it stays C++. The two ported functions are
  methods (`vfunc33`, `vfunc52`) and compile to the same bytes. The vtable is not emitted while
  the key method (`vfunc1`, `func_80036A68`) is asm.

## Functions
| Function | What | Status |
|---|---|---|
| `func_80036418` | `vfunc33`: empty | matching |
| `func_80036A60` | `vfunc52`: empty | matching |
| the other 91 | | asm |
