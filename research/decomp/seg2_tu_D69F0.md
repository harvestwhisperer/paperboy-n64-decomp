# src/seg2/tu_D69F0 — Unk_800BB7B8, the bounce behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x35) whose object falls (gravity 16) and bounces on the
  ground its probe finds: on the ground it loses the velocity into the ground (and, with flags
  bit 9, its direction's part along the normal) and 5% a frame; landing on ground with normal
  z > 0.45 sends key 0x88 (and 0x87 below -0.5 vertical speed). Each update it drives the
  player's effect `effect` (key 0x42) on the object (`Unk_800B9300::func_80100F78`, then
  `Unk_800BC8F8::func_8011A760`). A zero frame time counts as 30 ms.
- Data owned: `.rodata` vfunc4's literals, `_vt.12Unk_800BB7B8` (vtable, compiled; vfunc3 is declared
  first so it is the key function while vfunc4 is parked).
- Types: `Unk_800BB7B8` (`include/types/unk_800BB7B8.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8010E610` | vfunc4: falls and bounces | vtable | NON_MATCHING tier 2 (an extra saved float register) | |
| `func_8010EAA4` | vfunc3: clears the probe, reads key 0x42 | vtable | matching | |
| `_._12Unk_800BB7B8` | destructor | | matching (`.set` alias) | `_._12Unk_800BB7B8` |
| `__12Unk_800BB7B8` | constructor (kind 0x35) | tu_D5370 | matching (asm label) | `__12Unk_800BB7B8` |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB7B8 -> _vt.12Unk_800BB7B8`, `_._12Unk_800BB7B8 -> _._12Unk_800BB7B8`,
  `__12Unk_800BB7B8 -> __12Unk_800BB7B8`.
- New `src/seg2/tu_B78F0.h` (worker G's TU) with `D_801286B0` (the `Unk_800EFF10` singleton).
- The draft calls `func_80100F78` on `D_80128FD8` through a cast to `Unk_800B9300*` until the
  player class derives from it (R3).
