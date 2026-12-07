# src/seg3/screen_fade — a screen fade

## Summary
- Purpose: `ScreenFade` (no vtable; named by its constructor), one fade of seg3's fade pool
  (screen_fade_pool): a quad over a camera's viewport (or the whole frame buffer) in a colour and
  material, whose alpha runs between opaque and clear over `duration` ticks.
- Strings: none. Data owned: the 1.0f, 1.0f, 255.0f of `draw__10ScreenFadeP15GolRenderDevice` (asm while it is
  parked), then linker junk.
- Types: `include/types/screen_fade.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `draw__10ScreenFadeP15GolRenderDevice` | draws the fade: four vertices over the viewport, alpha `t * 255`, two triangles (GolRenderDevice::vfunc46/34/47) | FC500 | NON_MATCHING tier 2: the ROM passes vfunc34 a sixth argument (0) | |
| `update__10ScreenFadeUl` | update(dt): counts down; flags it done at zero, stops it on the next update | FC500 | matching | |
| `stop__10ScreenFade` | stop: clears every field | FC500, here | matching | |
| `start__10ScreenFadeUllP11GolMaterialP13GolCameraBase` | start(duration, fadeIn, material, camera) | FC500 | matching | |
| `init__10ScreenFade` | clears every field (the constructor's) | constructor | matching | |
| `release__10ScreenFade` | stop (calls `stop__10ScreenFade`) | destructor, FC500 | matching | |
| `_._10ScreenFade` | destructor | FC500 (`delete[]`) | parked: matches; needs `_._10ScreenFade` | |
| `__10ScreenFade` | constructor | FC500 (`new[]`) | matching (asm label) | |

## Open questions
- `GolRenderDevice::vfunc34` (the textured triangle) takes a sixth argument the main
  overriders ignore: both calls here pass 0 (`sw $zero, 0x14($sp)`). No C++ calls it yet.

## Reported to the coordinator
- Renames: `_._10ScreenFade -> _._10ScreenFade`, `__10ScreenFade -> __10ScreenFade` (auto).
- `GolRenderDevice::vfunc34(v0, v1, v2, material)` -> add a sixth parameter (`s32`), in the
  overriders too (N64RenderContext, N64OffscreenDevice): evidence `draw__10ScreenFadeP15GolRenderDevice`'s two calls.
