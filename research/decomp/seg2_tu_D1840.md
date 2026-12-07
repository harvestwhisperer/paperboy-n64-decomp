# src/seg2/tu_D1840 — Unk_800BB4B0, the behaviour that drives the player

## Summary
- Purpose: an `Unk_800BB200` (kind 0x3A) made for the player (`D_80128FD8`): it keeps
  pointers to six of the player's ground probes (player + 0x260 + 0x6C * i), a timer (0x294
  frames, restarted by `func_8010CE08` unless the player is busy, `func_80106110`), start and
  two more positions. Its update (`func_80109894`, 0x3270 bytes: the largest function of the
  pass) and vfunc3/vfunc6 are still asm. `func_8010CE7C` puts a point on the ground within 10
  units (the effect system's ray, `func_800EFC40`); `func_8010CB68` probes two grounds (the
  player's alternative ground `0x234`) and picks one; tu_B4920 calls `func_8010CE7C`.
- Data owned: `.rodata` the literals of the asm functions, `_vt.12Unk_800BB4B0` (vtable: an
  `INCLUDE_RODATA` stub, the header's `#pragma interface` keeping the compiler from emitting
  it, because the ROM has it before the constructor's literals), 10.0 of `func_8010CE7C`;
  `.data` `D_80129010` (stub).
- Types: `Unk_800BB4B0` (`include/types/unk_800BB4B0.h`); free functions in `tu_D1840.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80109460` | vfunc3 | vtable | asm | |
| `func_801096A4` | vfunc6 | vtable, `func_8010CE08` | asm | |
| `func_80109894` | vfunc4: drives the player (0x3270 bytes) | vtable | asm | |
| `func_8010CB04` | vfunc1: base, then the start positions | vtable | matching | |
| `func_8010CB68` | picks the ground of two probes | `func_80109894` | asm (needs the player's field 0x234) | |
| `_._12Unk_800BB4B0` | destructor | | matching (`.set` alias) | `_._12Unk_800BB4B0` |
| `__12Unk_800BB4B0` | constructor (kind 0x3A) | tu_D5370 | NON_MATCHING tier 1 | `__12Unk_800BB4B0` |
| `func_8010CE08` | restarts the timer | | matching | |
| `func_8010CE7C` | puts a point on the ground | tu_B4920, this TU | matching | |
| `func_8010CF3C`, `func_8010CF48`, `func_8010CF68` | getters (0x94, 0x88, 0x7C) | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB4B0 -> _vt.12Unk_800BB4B0`, `_._12Unk_800BB4B0 -> _._12Unk_800BB4B0`,
  `__12Unk_800BB4B0 -> __12Unk_800BB4B0`.
- Fields of the player (R3): six `Unk_800EFEBC` probes at 0x260 + 0x6C * i, a word at 0x234
  (`func_8010CB68`). The constructor uses a file-local `playerProbe` accessor until then.
- Borrowed `Unk_800EFF10` (G): `func_800EFC40` (ray), `func_800EFCCC`.
- Left as asm: `func_80109460`, `func_801096A4`, `func_80109894`, `func_8010CB68` (no draft).
