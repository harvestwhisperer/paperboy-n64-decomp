# src/seg3/screen_fade_pool — the fade pool

## Summary
- Purpose: `ScreenFadePool` (no vtable; named by its constructor), an array of screen fades
  (`ScreenFade`, screen_fade) allocated on the module's heap. The cinema player (cinema_scene) owns
  one: it sizes it (`init__14ScreenFadePooll`), updates and draws it every frame and stops all fades;
  fade elements (`CinemaFade`, cinema_fade) start and stop single fades.
- Strings: `""` (`__assert`), followed by linker junk (`RODATA_JUNK`, then `pad/seg3_80129DF4`).
- Data owned: `gScreenFadePoolHeapId`, the module's heap id (-1; set by `ScreenFadePool_SetHeapId` from the seg3
  loader), followed by linker junk. It stays asm while the constructor and destructor do.
- Types: `include/types/screen_fade_pool.h`.
- Versions: none (pal's junk bytes differ).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `init__14ScreenFadePooll` | init(count): drops the old fades, `new[]`s `count` on the heap, asserts | F5C80 | matching | |
| `ScreenFadePool_SetHeapId` | sets the heap id | game_state (seg3 loader) | matching | |
| `stopAll__14ScreenFadePool` | stops every running fade | F5C80 | matching | |
| `draw__14ScreenFadePoolP15GolRenderDevice` | draws every running fade | F5C80 | matching | |
| `update__14ScreenFadePooll` | updates every running fade | F5C80 | matching | |
| `isRunning__14ScreenFadePool` | whether any fade runs | — | matching | |
| `stopFade__14ScreenFadePoolP10ScreenFade` | stops one fade if it runs | FB9B0 | matching | |
| `startFade__14ScreenFadePoolUllP11GolMaterialP13GolCameraBase` | starts a fade in the first free slot (NULL if none) | FB9B0 | matching | |
| `release__14ScreenFadePool` | releases the fades (`delete[]`) | destructor | matching | |
| `_._14ScreenFadePool` | destructor | F5C80 | parked: matches; needs `_._14ScreenFadePool` | |
| `__14ScreenFadePool` | constructor | F5C80 | matching (asm label) | |

Loops over the fades take the element as `(T*)(i * sizeof(T) + (u32)fades)` through a
`static inline` accessor, which gives the ROM's unrotated loops and offset-first `addu`.

## Reported to the coordinator
- Renames: `_._14ScreenFadePool -> _._14ScreenFadePool`, `__14ScreenFadePool -> __14ScreenFadePool` (auto).
