# src/main/tu_4C060 — Unk_8004B74C, the sound front end

## Summary
- Purpose: `Unk_8004B74C`, singleton `D_80076B50` (constructor registers, destructor clears).
  `func_8004B460` starts it: a new `Unk_8004D350` (tu_4D370, the sound player) loads the sound
  sets "General", then the level's two (tables `D_80076B54`/`D_80076C34`, 8-byte names
  indexed by `D_8006AB10->unkE4`: Const, Trailer, Wild, Docks, Haunted, Boss1..3, Misc,
  Tesla, Grave, Alien) or "ui" when `D_801258D0` (seg2's `Unk_800B1B40`) says no level is on
  (`vfunc8`), then registers the "game" sounds (`func_8004CED4`, the `.SPB` table); a new
  `Unk_8004BA10` (tu_4C370) is the music player. Then pause/resume (`unk4`), per-frame update
  (`func_8004B63C`: the audio manager's `vfunc13`, the sound player, the music), and teardown
  (`func_8004B69C` deletes both).
- Strings: "General", "ui", "game" (literals of `func_8004B460`); 3 bytes of linker junk after
  "game" (`RODATA_JUNK`), then 12 (`pad/main_80005434`).
- Data owned: `.data` `D_80076B50`, `D_80076B54`, `D_80076C34` (asm while `func_8004B63C` is).
- Types: `Unk_8004B74C` (`include/types/unk_8004b74c.h`), all methods declared;
  `include/types/unk_800b1b40.h` (seg2's state object at `D_801258D0`, see below).
- Versions: identical (splat labels "game" differently in pal only).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004B460` | start: sound sets and music player | seg2 | matching | |
| `func_8004B594` | `sounds->func_8004CE60()` | seg2 | matching | |
| `func_8004B5B4` | `unk4` (paused) | seg2 | matching | |
| `func_8004B5C0`, `func_8004B5FC` | resume / pause the sound effects | seg2 | matching | |
| `func_8004B63C` | per-frame update | seg2 | NON_MATCHING tier 1 (`this`/`arg` registers swapped) | |
| `func_8004B69C` | teardown (deletes the music player and the sound player) | seg2 | matching | |
| `func_8004B700` | `sounds->func_8004D1C0()` | seg2 | matching | |
| `_._12Unk_8004B74C` | destructor | | matching | |
| `__12Unk_8004B74C` | constructor (asm label) | | matching | |

## Open questions
- `func_8004B63C`'s argument is passed on to `Unk_8004D350::func_8004CF78`, which ignores it.
- The tables' C is ready (`char D_80076B54[28][8] = { "Const", ... }`); it goes in once
  `func_8004B63C` matches and the TU defines its `.data`.

## Reported to the coordinator
- Renames: `_._12Unk_8004B74C _._12Unk_8004B74C`, `__12Unk_8004B74C __12Unk_8004B74C` (auto).
- New `include/types/unk_800b1b40.h`: seg2's `Unk_800B1B40` (vtable `_vt.12Unk_800B1B40`, tu_885D0,
  S4's), only its layout (vptr at 0xC) and slots with their asm labels; `vfunc8` (`func_800C064C`)
  returns 0 in the base. `src/seg2/tu_885D0.h` gains `extern Unk_800B1B40* D_801258D0;`.
- `Unk_8004D350` signatures: `func_8004D22C(const char* name)`, `func_8004CED4(const char*)`,
  `func_8004CF78(s32)` (unused argument); `Unk_8004DDA0::func_8004DB90(const char*)`.
