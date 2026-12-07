# src/seg3/material_anim_track — material animation tracks (MaterialAnimTrack)

## Summary
- Purpose: a track that flips a model's material through keys (`MaterialKey`: a material and
  the frame it starts on): keys `first`..`first + count - 1` over `length` frames at `rate`
  frames per millisecond (`setTiming__17MaterialAnimTrackllll` takes frames per second), setting entry `index` of a
  `GolModelMaterialTable`; flags 1 set up, 2 playing, 4 looping. The `.mab` resources
  (MaterialAnim, material_anim) hold arrays of them; the movie's model events (movie_model_event) and the
  world (world) start and update them.
- Data owned: `.rodata` 1000.0f (literal; junk after it is `pad/`).
- Types: `MaterialAnimTrack` (`include/types/material_anim_track.h`); the keys are seg2's `MaterialKey`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status |
|---|---|---|---|
| `getMaterialAt__17MaterialAnimTracklP11MaterialKey` | the material at time `t` | — | matching |
| `update__17MaterialAnimTracklP11MaterialKeyl` | advances by `dt`, sets the material (stops at the end unless looping) | movie_model_event, material_anim | matching |
| `seekEnd__17MaterialAnimTrack` | seek to the last frame | — | matching |
| `seekStart__17MaterialAnimTrack` | seek to the first frame | — | matching |
| `stop__17MaterialAnimTrack` | stop | — | matching |
| `start__17MaterialAnimTrackP21GolModelMaterialTablell` | start on a material table entry | movie_model_event, world | matching |
| `clear__17MaterialAnimTrack` | clear | | matching |
| `copyTiming__17MaterialAnimTrackP17MaterialAnimTrack` | copy the range and rate of another track | material_anim | matching |
| `setTiming__17MaterialAnimTrackllll` | set range, length, rate | material_anim | matching |
| `__17MaterialAnimTrack` | constructor | material_anim | matching (`asm` label) |

## Reported to the coordinator
- Renames: `__17MaterialAnimTrack -> __17MaterialAnimTrack` (auto).
- `update__17MaterialAnimTracklP11MaterialKeyl` takes a fourth argument it ignores (the key count its callers pass).
