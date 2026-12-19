# Game bugs

Bugs in the original code, as the decompiled C shows them. The C keeps them (the build must
match); each entry says what happens and whether it can trigger. Research notes per TU have
the details.

| Where | Function | What | Triggers? |
|---|---|---|---|
| `n64_render_context` | `open__16N64RenderContextP12N64DrawStateP14N64FrameBufferll` (`N64RenderContext`'s open) | Starts the pre-NMI thread (`N64RenderContext_PreNmiThread`) with the *base* of its 0x400-byte stack (`sPreNmiThreadStack`) as the stack top: the stack grows down from there over the `.bss` before it (`sPreNmiThread`, the thread's own `OSThread`, and what precedes it) instead of into the array. | Every boot; harmless as long as the thread stays shallow: it only waits for the pre-NMI message, then calls `osViBlack`/`osViSetYScale` (pal) and clears a flag. |
| `n64_billboard` | `drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx` (`N64Billboard` billboard draw) | The TMEM address of the texture (`addr`, from locking it with `vfunc2`) is fetched only when the texture changed, but the tile loads that use it also run when it did not and the billboard has several frames: `addr` is then uninitialised. Also, the vertex index keeps counting across batches of 32 vertices, so more than 8 quads would index past the vertex cache. | Not in practice: each billboard's texture is loaded once per frame and strips have at most 8 frames. |
