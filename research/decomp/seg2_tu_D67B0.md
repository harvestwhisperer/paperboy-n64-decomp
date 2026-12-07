# src/seg2/tu_D67B0 — Unk_800BB740, the spin behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x2B) that spins its object about the vertical: `angle`
  grows by `rate` radians a second (kept in [0, 2 pi)), and the start direction (`dir0`, taken
  on start) turned by it is the object's direction, at rest. The rate is key 0x33 in
  sixteenths of pi, else 2 pi; `func_8010E608` sets it.
- Data owned: `.rodata` `_vt.12Unk_800BB740` (vtable), then the literals of the constructor and the two
  virtuals (they follow the vtable: an inline tail emitted by `#pragma implementation`).
- Types: `Unk_800BB740` (`include/types/unk_800BB740.h`, `#pragma interface`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800BB740` | destructor | | matching (`.set` alias) | `_._12Unk_800BB740` |
| `__12Unk_800BB740` | constructor (kind 0x2B, rate 1) | tu_D5370 | matching (inline tail, `.set` alias) | `__12Unk_800BB740` |
| `func_8010E440` | vfunc4: spins | vtable | matching (inline tail) | |
| `func_8010E55C` | vfunc3: takes the direction, reads the rate | vtable | matching (inline tail) | |
| `func_8010E608` | sets the rate (not virtual) | | matching (inline tail) | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB740 -> _vt.12Unk_800BB740`, `_._12Unk_800BB740 -> _._12Unk_800BB740`,
  `__12Unk_800BB740 -> __12Unk_800BB740`.
