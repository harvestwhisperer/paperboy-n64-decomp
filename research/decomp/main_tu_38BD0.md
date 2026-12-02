# src/main/tu_38BD0 — Unk_800031C0, a billboard drawn as a strip of texture frames

## Summary
- Purpose: methods of `Unk_800031C0 : GolBillboard` (vtable `_vt.12Unk_800031C0`, in tu_39890's
  `.rodata`; slot 20 is this TU's `func_80037FD0`, every other slot is GolBillboard's). Its
  texture is a strip of 32-texel-high frames; `vfunc20` picks the frame width and a static quad
  vertex table from the texture width, `func_8003816C` builds the camera-facing matrix, and
  `func_800383C0` (called by `N64RenderContext::vfunc45`) draws every frame as a quad, loading
  each frame's tile into TMEM (CI4/CI8 with a 16/256-colour TLUT, RGBA16/32).
- Strings: `""` (`D_800031B0`, the `__assert` message), scope `literal`.
- Data owned: `.rodata` literals 0.5, 1.0 (`D_800031B4`/`B8`, literal), 65536.0 (`D_800031BC`,
  still in the asm of `func_800383C0`). `.data` `D_80072C80`/`D_80072E80`/`D_80073280`/
  `D_80073880`: `Vtx` quad tables for 1/2/3/4 frames per row (32/64/96/128 vertices; unit quads
  in y/z, texture coordinates per frame), still asm while `func_800383C0` is a draft.
- Types: `Unk_800031C0` (new, `include/types/scene/unk_800031C0.h`, `#pragma interface` so the
  compiler leaves its vtable to tu_39890): `frameHeight` 0x58, `frameWidth` 0x5C, `verts` 0x60,
  `frameSize` 0x64 (frame width in texels), `frames` 0x66.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80037FD0` | `vfunc20`: GolBillboard's, then frames per row (1..4) and vertex table by texture width (32..256), asserts the height is a multiple of 32; frame size and count | vtable `_vt.12Unk_800031C0` | matching | |
| `func_8003816C` | the billboard's matrix: normal = -look (made perpendicular to `unk3C` when flag 2), right = axis × normal scaled by the frame width, axis scaled by the frame height, origin at the entity minus half its size; returns 1 | `func_800383C0` | matching | |
| `func_800383C0` | draw: matrix (guMtxF2L), material through `N64RenderContext::func_80034F64`, TLUT, then per frame a texture tile load and two triangles, vertices in batches of 32 | `N64RenderContext::vfunc45` | NON_MATCHING tier 2: `verts` stays in a register where the ROM spills it | |
| `func_80038C5C` | forwards to `GolBillboard::func_801253CC` (set animation entry) | none in the ROM's main segment | matching | |

## Open questions
- `func_800383C0`: the TMEM address (`addr`, from locking the texture) is only fetched when the
  texture changed, but tiles are also loaded when it did not and the billboard has several
  frames: the address is then uninitialised. The vertex index keeps counting across batches of
  32 vertices, so more than 8 quads would index past the vertex cache. Both look like bugs that
  never trigger (one texture per billboard per frame, at most 8 frames).
- The render tile's size is set separately (`gDPSetTileSize(0, 0, w-1, 31)` after the load),
  not by gbi's `gDPLoadTextureTile`.

## Reported to the coordinator
- `FennecEntry` (`gol_billboard.h`) is a `GolMaterial`: `unk0` is its texture (`linked`), `flags`
  at 4 (`& 0x1100` as in `GolModelEntity::vfunc9`).
- `N64RenderContext::vfunc45` should call `((Unk_800031C0*)billboard)->func_800383C0(this, ...)`;
  then drop the extern "C" `func_800383C0` from `tu_38BD0.h` and the `SRC_MAIN_TU_38BD0_CPP` guard.
- `Unk_800031C0`'s vtable and constructor are in tu_39890 (W5): its class header is new here.
