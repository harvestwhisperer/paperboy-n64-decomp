# src/seg2/tu_D7A70 — Unk_800BB930, the circling behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x30) that circles its object about a centre: vfunc3 takes
  the object's orientation (`up` 0x70, `side` 0x7C = dir x up), speed (key 0x32), height (key
  0x28), turn rate (key 0x33 in sixteenths of pi, else 2 pi) and centre (its first sphere,
  `func_800F9550(unk10C or 0)`, with that sphere's radius; else its home position, radius 20);
  the update (0x8D4 bytes) is still asm.
- Data owned: `.rodata` the asm functions' literals (`D_800BB8EC` stub), `_vt.12Unk_800BB930` (vtable:
  a stub, `_vt.12Unk_800BB930` set to it, while vfunc3, the key function, is asm).
- Types: `Unk_800BB930` (`include/types/unk_800BB930.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8010F690` | vfunc3: takes centre, speed, rate | vtable | NON_MATCHING tier 3 (0x1E0 vs 0x1F0) | |
| `func_8010F880` | vfunc4: circles | vtable | asm | |
| `_._12Unk_800BB930` | destructor | | matching (`.set` alias) | `_._12Unk_800BB930` |
| `__12Unk_800BB930` | constructor (kind 0x30) | tu_D5370 | matching (asm label) | `__12Unk_800BB930` |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB930 -> _vt.12Unk_800BB930`, `_._12Unk_800BB930 -> _._12Unk_800BB930`,
  `__12Unk_800BB930 -> __12Unk_800BB930`.
- Left as asm: `func_8010F880` (no draft).
- tu_BFF50's class (R1): `func_800F9550(index)` returns `&spheres[index]` (0x78, 0x18-byte
  `Unk_80113994`), `func_800F9ECC` its byte 0x67.
