# src/main/tu_4C060 — Unk_8004B74C, the sound front end

## Summary
- Purpose: `Unk_8004B74C`, singleton `D_80076B50` (constructor registers, destructor clears).
  `func_8004B460` starts it: a new `Unk_8004D350` (tu_4D370, 0x20 bytes) loads the sound
  effect banks "General", then the level's two (tables `D_80076B54`/`D_80076C34`, 8-byte names
  indexed by `D_8006AB10->unkE4`) or "ui" when `D_801258D0`'s virtual says no level is on,
  then a third name; a new `Unk_8004BA10` (tu_4C370) is the music player. Then pause/resume
  (`unk4`), per-frame update (`func_8004B63C`: the audio system's `vfunc13`, the banks, the
  music), and teardown (`func_8004B69C` deletes both).
- Strings: "General", "ui" (asm, with `func_8004B460`); `D_8000542C` (us only).
- Data owned: `.data` `D_80076B50`, `D_80076B54`, `D_80076C34` (asm).
- Types: new `Unk_8004B74C` (`include/types/unk_8004b74c.h`).
- Versions: `D_8000542C` is us only.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_8004B460` | start: banks and music player | asm (needs `Unk_8004D350`, `D_801258D0` types) | |
| `func_8004B594` | `sounds->func_8004CE60()` | asm (tu_4D370's class) | |
| `func_8004B5B4` | `unk4` (paused) | matching | |
| `func_8004B5C0`, `func_8004B5FC` | resume / pause the banks | asm (tu_4D370's class) | |
| `func_8004B63C` | per-frame update | asm | |
| `func_8004B69C` | teardown (deletes the music player and the banks) | asm (needs the two destructor renames) | |
| `func_8004B700` | `sounds->func_8004D1C0()` | asm | |
| `_._12Unk_8004B74C` | destructor | NON_MATCHING tier 1 (matches as `_._12Unk_8004B74C`) | `_._12Unk_8004B74C` |
| `__12Unk_8004B74C` | constructor (asm label) | matching | `__12Unk_8004B74C` |

## Reported to the coordinator
- Renames: `_._12Unk_8004B74C _._12Unk_8004B74C`, `__12Unk_8004B74C __12Unk_8004B74C` (auto).
- The rest needs W5's `Unk_8004D350` (tu_4D370: constructor `func_8004D350`, destructor
  `_._12Unk_8004D350`, methods `func_8004D22C`, `func_8004D24C`, `func_8004CE60`, `func_8004CC2C`,
  `func_8004CC90`, `func_8004CF78`, `func_8004C770`, `func_8004D1C0`) and a type for seg2's
  `D_801258D0`.
