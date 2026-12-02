# Game bugs

Bugs in the original code, as the decompiled C shows them. The C keeps them (the build must
match); each entry says what happens and whether it can trigger. Research notes per TU have
the details.

| Where | Function | What | Triggers? |
|---|---|---|---|
| `tu_318E0` | `func_80031B58` (`N64RenderContext`'s open) | Starts the pre-NMI thread (`func_80036108`) with the *base* of its 0x400-byte stack (`D_800ADD20`) as the stack top: the stack grows down from there over the `.bss` before it (`D_800ADB70`, the thread's own `OSThread`, and what precedes it) instead of into the array. | Every boot; harmless as long as the thread stays shallow: it only waits for the pre-NMI message, then calls `osViBlack`/`osViSetYScale` (pal) and clears a flag. |
| `tu_38BD0` | `func_800383C0` (`Unk_800031C0` billboard draw) | The TMEM address of the texture (`addr`, from locking it with `vfunc2`) is fetched only when the texture changed, but the tile loads that use it also run when it did not and the billboard has several frames: `addr` is then uninitialised. Also, the vertex index keeps counting across batches of 32 vertices, so more than 8 quads would index past the vertex cache. | Not in practice: each billboard's texture is loaded once per frame and strips have at most 8 frames. |
