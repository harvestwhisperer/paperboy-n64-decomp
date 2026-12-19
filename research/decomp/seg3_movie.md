# src/seg3/movie — the movie (Movie)

## Summary
- Purpose: a movie of a `.cdb` movie set: reads its events by kind (cameras 0x29, models 0x2E,
  MoviePlacementEvent 0x37, ambient colours 0x35, lights 0x3A; frame rate 0x3B, length 0x2C), sorts
  them by start and by end, and plays them: `advance__5Moviel` advances the time (`dt` ms times
  `rate`), starts/stops the events whose times it passes (`startStopEvents__5MovieUlUl`), updates the running
  ones once per frame (`updateEvents__5Moviel`), loops or ends; `draw__5MovieP15GolRenderDeviceUl` draws through a camera
  of the camera stack with the ambient colour and up to three lights. cinema_state (the cinema
  game state) plays it.
- Data owned: `.rodata` `""`, the jump table, 1.0f;
  `.data` `gMovieHeapId` (heap id of the events, setter `Movie_SetHeapId`).
- Types: `Movie` (`include/types/gol_movie_set.h`).
- Versions: identical.
- Build: `-O3` (the Makefile's `O3_SRCS`), the source in its natural order: the small functions come out
  after the larger ones, in reverse order of definition. Matches whole in both versions.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `read__5MovieP11GolMovieSetP13GolFileParser` | movie: read, sort | matching | |
| `release__5Movie` | movie: free | matching | |
| `advance__5Moviel` | movie: advance | matching | |
| `draw__5MovieP15GolRenderDeviceUl` | movie: draw | matching | |
| `startStopEvents__5MovieUlUl` | start/stop events between two times | matching | |
| `Movie_SetHeapId` | heap id setter | matching | |
| `getTopCamera__5Movie` | the top camera | matching | |
| `findModels__5Movie` | find the model events' models | matching | |
| `removeLight__5MovieP16DirectionalLight`, `addLight__5MovieP16DirectionalLight` | remove / add a light | matching | |
| `removeAmbient__5MovieP11PackedColor`, `setAmbient__5MovieP11PackedColor` | clear / set the ambient colour | matching | |
| `removeCamera__5MovieP13GolCameraBase`, `pushCamera__5MovieP13GolCameraBase` | remove / push a camera | matching | |
| `unlinkEvent__5MovieP10MovieEvent`, `linkEvent__5MovieP10MovieEvent` | unlink / link a running event | matching | |
| `updateEvents__5Moviel` | update the running events | matching | |
| `setViewport__5MovieP8Viewport` | set the viewport | matching | |
| `stop__5Movie`, `rewind__5Movie`, `play__5Movie` | stop, rewind, play | matching | |
| `readLights__5MovieP13GolFileParser`…`readCameras__5MovieP13GolFileParser` | read the lights, ambients, Unk_8012CB30s, models, cameras | matching | |
| `clear__5Movie` | clear | matching | |
| `_._5Movie` | destructor | matching | `_._5Movie` |
| `__5Movie` | constructor | matching | `__5Movie` |

## Open questions
- `ambient`/`activeLights` are passed to `GolRenderDevice::vfunc12`/`vfunc13` as `ColorRGBA*` /
  `DirectionalLight*` (casts): see directional_light's note.

## Reported to the coordinator
- Class: the movie has its own constructor, so by the rule its name is `Movie`
  (`Movie` is the forward declaration pass 5 gave it).
- `GolRenderDevice::vfunc59() -> vfunc59(s32)`: the movie passes 4 (`draw__5MovieP15GolRenderDeviceUl`); the base's
  empty body (gol_render_device) takes the parameter.
- cinema_state calls `draw__5MovieP15GolRenderDeviceUl` as a method now; `gGameContextPtr->unk48->unk78` (app.h) is a
  `GolRenderDevice*` (cast there).
