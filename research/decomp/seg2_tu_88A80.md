# src/seg2/tu_88A80 — game state 6: the cinema (Unk_800B1C40)

## Summary
- Purpose: plays the movies of a `.CDB` movie set ("PBOY.CDB"/"PGRL.CDB" by the player's
  sex, directory `MOVIES\<cinema>`) with seg3's player (tu_F5C80) and movie set (tu_10A650);
  "CINEMA.LDB"/".LDF", screen "ECIN". `D_801258E0` is the index of the movie playing,
  `D_801258E4` a skip flag. At the end of "FTONE"/"FTTWO"/"FTTHREE"/"GAMEEND" sets the
  music (func_800C0F40: tracks 0x20..0x23). Uses seg3 (`vfunc1` is the base's).
- Data: `.rodata` "", "TITLES"..., "FTONE", "FTTWO", "FTTHREE", "GAMEEND", `D_800B1C18` (a table
  of 9 name pointers, copied to the stack by vfunc6), the vtable.
- Types: `include/types/unk_800B1C40.h` (0x238 bytes).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800C06A0` | `vfunc3`: load the movie set and player | asm (seg3 classes) |
| `func_800C0AAC` | `vfunc6`: next movie, end of the cinema | asm |
| `func_800C0E18` | `vfunc5`: draw the movie | matching |
| `func_800C0E84` | `vfunc4`: exit | matching |
| `func_800C0F40` | music for the ending cinemas (a non-virtual method) | matching (its four strings are literals; func_800C0AAC reaches them through `const_syms.ld`) |
| `_._12Unk_800B1C40`, `__12Unk_800B1C40` | destructor (deletes player and movie set), constructor | asm: need tu_F5C80's player class `Unk_8012D950` (constructor `func_8012D950`, 0x228 bytes, its destructor in vtable slot 13 after the 12 movie-listener slots of `Unk_8013F998`) |
| `func_800C1110` | `D_801258E0` | matching |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B1C40 -> _vt.12Unk_800B1C40`, `__12Unk_800B1C40 -> __12Unk_800B1C40`,
  `_._12Unk_800B1C40 -> _._12Unk_800B1C40`.

## Pass 6 (W1)
- The movie set is `Unk_80142D84` (tu_10A650), the movie `Unk_80142D84_Movie` (tu_108B60):
  `vfunc5` calls `movie->func_80141484` now. `func_800C06A0` sets `movies->listener` to the
  player: the player class derives from `Unk_8013F998` (its vtable's first 12 slots).
- Still asm: `func_800C06A0`, `func_800C0AAC`, the constructor and the destructor (all use the
  player class, worker A's).
