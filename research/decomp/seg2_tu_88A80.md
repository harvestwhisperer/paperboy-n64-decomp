# src/seg2/tu_88A80 — game state 6: the cinema (CinemaState)

## Summary
- Purpose: plays the movies of a `.CDB` movie set ("PBOY.CDB"/"PGRL.CDB" by the player's
  sex, directory `MOVIES\<cinema>`) with seg3's player (tu_F5C80) and movie set (tu_10A650);
  "CINEMA.LDB"/".LDF", screen "ECIN". `gCinemaMovieIndex` is the index of the movie playing,
  `gCinemaSkip` a skip flag. At the end of "FTONE"/"FTTWO"/"FTTHREE"/"GAMEEND" sets the
  music (playEndingMusic__11CinemaState: tracks 0x20..0x23). Uses seg3 (`vfunc1` is the base's).
- Data: `.rodata` "", "TITLES"..., "FTONE", "FTTWO", "FTTHREE", "GAMEEND", `D_800B1C18` (a table
  of 9 name pointers, copied to the stack by vfunc6), the vtable.
- Types: `include/types/cinema_state.h` (0x238 bytes).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `enter__11CinemaState` | `vfunc3`: load the movie set and player | asm (seg3 classes) |
| `update__11CinemaStatel` | `vfunc6`: next movie, end of the cinema | asm |
| `draw__11CinemaState` | `vfunc5`: draw the movie | matching |
| `exit__11CinemaState` | `vfunc4`: exit | matching |
| `playEndingMusic__11CinemaState` | music for the ending cinemas (a non-virtual method) | matching (its four strings are literals; update__11CinemaStatel reaches them through `const_syms.ld`) |
| `_._11CinemaState`, `__11CinemaState` | destructor (deletes player and movie set), constructor | asm: need tu_F5C80's player class `Unk_8012D950` (constructor `__11CinemaScene`, 0x228 bytes, its destructor in vtable slot 13 after the 12 movie-listener slots of `MovieListener`) |
| `CinemaState_GetMovieIndex` | `gCinemaMovieIndex` | matching |

## Reported to the coordinator
- Renames: `_vt.11CinemaState -> _vt.11CinemaState`, `__11CinemaState -> __11CinemaState`,
  `_._11CinemaState -> _._11CinemaState`.

## Pass 6 (W1)
- The movie set is `GolMovieSet` (tu_10A650), the movie `Movie` (tu_108B60):
  `vfunc5` calls `movie->draw__5MovieP15GolRenderDeviceUl` now. `enter__11CinemaState` sets `movies->listener` to the
  player: the player class derives from `MovieListener` (its vtable's first 12 slots).
- Still asm: `enter__11CinemaState`, `update__11CinemaStatel`, the constructor and the destructor (all use the
  player class, worker A's).
