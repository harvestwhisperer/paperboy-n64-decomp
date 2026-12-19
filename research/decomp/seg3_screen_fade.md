# src/seg3/screen_fade — a screen fade

## Summary
- Purpose: `ScreenFade` (no vtable; named by its constructor), one fade of seg3's fade pool
  (screen_fade_pool): a quad over a camera's viewport (or the whole frame buffer) in a colour and
  material, whose alpha runs between opaque and clear over `duration` ticks.
- Strings: none. Data owned: the 1.0f, 1.0f, 255.0f of `draw__10ScreenFadeP15GolRenderDevice` (literals),
  then linker junk.
- Types: `include/types/screen_fade.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `draw__10ScreenFadeP15GolRenderDevice` | draws the fade: four vertices over the viewport, alpha `t * 255`, two triangles (`setAlphaOverride`, `drawScreenTriangle`, `clearAlphaOverride`) | FC500 | matching | |
| `update__10ScreenFadeUl` | update(dt): counts down; flags it done at zero, stops it on the next update | FC500 | matching | |
| `stop__10ScreenFade` | stop: clears every field | FC500, here | matching | |
| `start__10ScreenFadeUllP11GolMaterialP13GolCameraBase` | start(duration, fadeIn, material, camera) | FC500 | matching | |
| `init__10ScreenFade` | clears every field (the constructor's) | constructor | matching | |
| `release__10ScreenFade` | stop (calls `stop__10ScreenFade`) | destructor, FC500 | matching | |
| `_._10ScreenFade` | destructor | FC500 (`delete[]`) | matching | |
| `__10ScreenFade` | constructor | FC500 (`new[]`) | matching | |

## Notes
- Built `-O3`; the TU matches whole.
