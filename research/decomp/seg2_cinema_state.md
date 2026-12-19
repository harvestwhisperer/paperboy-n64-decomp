# src/seg2/cinema_state — game state 6: the cinema (CinemaState)

## Summary
- Purpose: plays the movies of a `.CDB` movie set ("PBOY.CDB"/"PGRL.CDB" by the player's
  sex, directory `MOVIES\<cinema>`) with seg3's player (cinema_scene) and movie set (movie_set);
  "CINEMA.LDB"/".LDF", screen "ECIN". `gCinemaMovieIndex` is the index of the movie playing,
  `gCinemaSkip` a skip flag. At the end of "FTONE"/"FTTWO"/"FTTHREE"/"GAMEEND" sets the
  music (playEndingMusic__11CinemaState: tracks 0x20..0x23). Uses seg3 (`vfunc1` is the base's).
- Data: `.rodata` "", "TITLES"..., "FTONE", "FTTWO", "FTTHREE", "GAMEEND", a table
  of 9 name pointers, copied to the stack by `update`, the vtable.
- Types: `include/types/cinema_state.h` (0x238 bytes).

## Functions (ROM order)
Built `-O3`, whole. Source order: `CinemaState_GetMovieIndex`, constructor, destructor, `enter`, `update`, `playEndingMusic`, `exit`,
`draw` (the tail, reversed).
| Function | What |
|---|---|
| `enter__11CinemaState` | loads the movie set and the player, makes the UI, starts the first movie |
| `update__11CinemaStatel` | next movie; after the last, attract mode's next cinema (nine names; the girl's for 2/4/6/8), or the "TITLES" loop from movie 4, or back to the state left |
| `draw__11CinemaState` | draws the movie |
| `exit__11CinemaState` | deletes the objects |
| `playEndingMusic__11CinemaState` | music for the ending cinemas |
| `_._11CinemaState`, `__11CinemaState` | destructor (deletes player and movie set), constructor |
| `CinemaState_GetMovieIndex` | `gCinemaMovieIndex` |

`enter`: as in memcard_state; `gGameMusic` is read through an inline getter (loaded after the stack arguments), which also freed the
saved register the draft had for the directory's name. `update`: `gGameSettings` is held in two locals set on consecutive
lines, one for each arm; the next cinema's index is loaded, then stepped (`next = sub->unk5E0; next++;`).

`movies->listener` is the player (`CinemaScene` derives from `MovieListener`: its vtable's first 12 slots).
