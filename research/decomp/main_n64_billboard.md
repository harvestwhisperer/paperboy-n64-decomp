# src/main/n64_billboard — N64Billboard, a billboard drawn as a strip of texture frames

## Summary
- Purpose: methods of `N64Billboard : GolBillboard` (vtable `_vt.12N64Billboard`, in n64_platform's
  `.rodata`; slot 20 is this TU's `setImage__12N64BillboardP11GolMaterialfff`, every other slot is GolBillboard's). Its
  texture is a strip of 32-texel-high frames; `vfunc20` picks the frame width and a static quad
  vertex table from the texture width, `buildMatrix__12N64BillboardP5Vec3fT1P5Mat4f` builds the camera-facing matrix, and
  `drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx` (called by `N64RenderContext::vfunc45`) draws every frame as a quad, loading
  each frame's tile into TMEM (CI4/CI8 with a 16/256-colour TLUT, RGBA16/32).
- Strings: `""` (`D_800031B0`, the `__assert` message), scope `literal`.
- Data owned: `.rodata` literals 0.5, 1.0 (`D_800031B4`/`B8`, literal), 65536.0 (`D_800031BC`,
  still in the asm of `drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx`). `.data` `gBillboardQuads1`/`gBillboardQuads2`/`gBillboardQuads3`/
  `gBillboardQuads4`: `Vtx` quad tables for 1/2/3/4 frames per row (32/64/96/128 vertices; unit quads
  in y/z, texture coordinates per frame), still asm while `drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx` is a draft.
- Types: `N64Billboard` (new, `include/types/scene/n64_billboard.h`, `#pragma interface` so the
  compiler leaves its vtable to n64_platform): `frameHeight` 0x58, `frameWidth` 0x5C, `verts` 0x60,
  `frameSize` 0x64 (frame width in texels), `frames` 0x66.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `setImage__12N64BillboardP11GolMaterialfff` | `vfunc20`: GolBillboard's, then frames per row (1..4) and vertex table by texture width (32..256), asserts the height is a multiple of 32; frame size and count | vtable `_vt.12N64Billboard` | matching | |
| `buildMatrix__12N64BillboardP5Vec3fT1P5Mat4f` | the billboard's matrix: normal = -look (made perpendicular to `unk3C` when flag 2), right = axis × normal scaled by the frame width, axis scaled by the frame height, origin at the entity minus half its size; returns 1 | `drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx` | matching | |
| `drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx` | draw: matrix (guMtxF2L), material through `N64RenderContext::emitMaterial__16N64RenderContextP11GolMaterialPP3Gfx`, TLUT, then per frame a texture tile load and two triangles, vertices in batches of 32 | `N64RenderContext::vfunc45` | NON_MATCHING tier 2: `verts` stays in a register where the ROM spills it | |
| `setAnimEntry__12N64BillboardP21GolModelMaterialTablelfff` | forwards to `GolBillboard::setAnimatedImage__12GolBillboardP21GolModelMaterialTablelfff` (set animation entry) | none in the ROM's main segment | matching | |

## Open questions
- `drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx`: the TMEM address (`addr`, from locking the texture) is only fetched when the
  texture changed, but tiles are also loaded when it did not and the billboard has several
  frames: the address is then uninitialised. The vertex index keeps counting across batches of
  32 vertices, so more than 8 quads would index past the vertex cache. Both look like bugs that
  never trigger (one texture per billboard per frame, at most 8 frames).
- The render tile's size is set separately (`gDPSetTileSize(0, 0, w-1, 31)` after the load),
  not by gbi's `gDPLoadTextureTile`.

## Reported to the coordinator
- `FennecEntry` (`gol_billboard.h`) is a `GolMaterial`: `unk0` is its texture (`linked`), `flags`
  at 4 (`& 0x1100` as in `GolModelEntity::vfunc9`).
- `N64RenderContext::vfunc45` should call `((N64Billboard*)billboard)->drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx(this, ...)`;
  then drop the extern "C" `drawQuad__12N64BillboardP16N64RenderContextP14N64DisplayListP5Vec3fT3P3Mtx` from `n64_billboard.h` and the `SRC_MAIN_TU_38BD0_CPP` guard.
- `N64Billboard`'s vtable and constructor are in n64_platform (W5): its class header is new here.
