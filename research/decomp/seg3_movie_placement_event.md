# src/seg3/movie_placement_event — a movie event with a position and two vectors (MoviePlacementEvent)

## Summary
- Purpose: a `.cdb` event (token 0x37) with a position (token 0x33) and two vectors (token
  0x34; (1, 0, 0) and (0, 0, 1) by default). The movie only starts and stops it and tells the
  listener (slots 7/8); the getters `getOrientation__19MoviePlacementEventP5Vec3fT1`/`getPosition__19MoviePlacementEventP5Vec3f` are for the listener
  (cinema_scene's player). Same shape as the model event's placement (MovieModelEvent `pos`, `vecA`,
  `vecB`): possibly a sound or effect placement.
- Data owned: `.rodata` `_vt.19MoviePlacementEvent` (the vtable), then two 1.0f literals.
- Types: `MoviePlacementEvent` (`include/types/movie_placement_event.h`).
- Versions: identical.
- Build: `-O3` (the Makefile's `O3_SRCS`), the source in its natural order: the small functions come out
  after the larger ones, in reverse order of definition. Matches whole in both versions.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `read__19MoviePlacementEventP13GolFileParser` | reads the event | `readPlacements__5MovieP13GolFileParser` | matching | |
| `stop__19MoviePlacementEventP5MovieP13MovieListener` | `vfunc6`: stop | vtable | matching | |
| `begin__19MoviePlacementEventP5MovieP13MovieListener` | `vfunc5`: start | vtable | matching | |
| `resetPlacement__19MoviePlacementEvent`, `initPlacement__19MoviePlacementEvent` | reset the vectors (two copies) | dtor, ctor | matching | |
| `_._19MoviePlacementEvent` | destructor | vtable | matching | `_._19MoviePlacementEvent` |
| `__19MoviePlacementEvent` | constructor | `readPlacements__5MovieP13GolFileParser` | matching | `__19MoviePlacementEvent` |
| `getOrientation__19MoviePlacementEventP5Vec3fT1`, `getPosition__19MoviePlacementEventP5Vec3f` | the vectors, the position | — | matching | |
