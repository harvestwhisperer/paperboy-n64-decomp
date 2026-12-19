# Game bugs

Bugs in the original code, as the decompiled C shows them. The C keeps them (the build must
match); each entry says what happens and whether it can trigger. Research notes per TU have
the details.

| Where | Function | What | Triggers? |
|---|---|---|---|
| `n64_render_context` | `open__16N64RenderContextP12N64DrawStateP14N64FrameBufferll` (`N64RenderContext`'s open) | Starts the pre-NMI thread (`N64RenderContext_PreNmiThread`) with the *base* of its 0x400-byte stack (`sPreNmiThreadStack`) as the stack top: the stack grows down from there over the `.bss` before it (`sPreNmiThread`, the thread's own `OSThread`, and what precedes it) instead of into the array. | Every boot; harmless as long as the thread stays shallow: it only waits for the pre-NMI message, then calls `osViBlack`/`osViSetYScale` (pal) and clears a flag. |
| `n64_billboard` | `drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx` (`N64Billboard` billboard draw) | The TMEM address of the texture (`addr`, from locking it with `vfunc2`) is fetched only when the texture changed, but the tile loads that use it also run when it did not and the billboard has several frames: `addr` is then uninitialised. Also, the vertex index keeps counting across batches of 32 vertices, so more than 8 quads would index past the vertex cache. | Not in practice: each billboard's texture is loaded once per frame and strips have at most 8 frames. |
| `gol_draw_state` | `GolDrawState::isDitherFilter` | Tests 0x40, the gamma-dither bit, like `isGammaDither`; the dither filter's bit is 0x80 (`enableDitherFilter`). | Nothing calls it. |
| `gol_camera_base` | `GolCameraBase::buildWindowFrustum` | Stores the whole far width and height in `farHalfWidth`/`farHalfHeight`, where `buildFrustum` stores the halves. | With a window camera, for whoever reads those two fields. |
| `n64_model` | `N64Model::computeMaxDlSize` | Sizes the display list of each leaf of the BSP tree from the model's whole command list, not the leaf's run. | Every sorted model: it reserves more than it needs, nothing worse. |
| `text_renderer` | `TextRenderer::getGlyphBearing` | Indexes `objs`, one object per text colour, with a glyph's index. | Nothing calls it. |
| `input_device` | `InputDevice::removeListener` | Closes the gap by copying `listeners[i + 1]` up to i = 3, one slot past the four: the last slot takes the word after the array. | Harmless: `listenerCount` no longer covers that slot. |
| `gol_bmp_file` | `GolBmpFile`'s 4-byte palette read | Allocates 3 bytes per palette entry and reads 4. | Only for a palette too large for the object's own buffer. |
