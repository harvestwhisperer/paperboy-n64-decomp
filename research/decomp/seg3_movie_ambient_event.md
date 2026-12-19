# src/seg3/movie_ambient_event — the movie's ambient-colour event (MovieAmbientEvent)

## Summary
- Purpose: a `.cdb` ambient event (token 0x35): while it runs, its colour is the movie's ambient colour;
  token 0x3C makes it flicker, as the light event's does (movie_light_event).
- Data owned: `.rodata` 33.333328f (ms per frame), `_vt.17MovieAmbientEvent` (the vtable).
- Types: `MovieAmbientEvent` (`include/types/movie_ambient_event.h`). Constructor (inlined in movie's
  `readAmbients__5MovieP13GolFileParser`) and destructor are implicit.
- TU boundary: cut from the head of movie. The vtable lies before movie's 16-aligned `""`, and the text ends on a
  16-byte boundary at `read__5MovieP11GolMovieSetP13GolFileParser`.
- Versions: identical.
- Build: `-O3`. Matches whole in both versions.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `read__17MovieAmbientEventP13GolFileParser` | reads the event | matching |
| `update__17MovieAmbientEventl` | `vfunc2`: flicker | matching |
| `stop__17MovieAmbientEventP5MovieP13MovieListener` | `vfunc6`: stop (removes the colour) | matching |
| `begin__17MovieAmbientEventP5MovieP13MovieListener` | `vfunc5`: start (sets the colour) | matching |
| `_._17MovieAmbientEvent` | implicit destructor | matching |
