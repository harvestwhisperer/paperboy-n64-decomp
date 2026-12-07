# src/seg2/tu_D5D70 — Unk_800BB640, the roll behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x3C) whose object rolls along the ground at the speed it
  got on start (key 0x32, along its direction): on the ground it stands on the ground's normal,
  unless that is steeper than 60 degrees (then it steps back by three times its last step, up
  to five times) or `unk70->unk98` has 0x2000; in the air it falls (-16).
- Data owned: `.rodata` the function-static `{0, 0, 1}` (`D_800BB620`, a stub while vfunc4 is
  parked), vfunc4's literals, `_vt.12Unk_800BB640` (vtable, compiled).
- Types: `Unk_800BB640` (`include/types/unk_800BB640.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8010D990` | vfunc4: rolls | vtable | NON_MATCHING tier 3 (0x470 vs 0x494) | |
| `_._12Unk_800BB640` | destructor | | matching (`.set` alias) | `_._12Unk_800BB640` |
| `__12Unk_800BB640` | constructor (kind 0x3C) | tu_D5370 | matching (asm label) | `__12Unk_800BB640` |
| `func_8010DE90` | vfunc3: sets off at key 0x32's speed | vtable | matching (static inline `vec3_scale`) | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB640 -> _vt.12Unk_800BB640`, `_._12Unk_800BB640 -> _._12Unk_800BB640`,
  `__12Unk_800BB640 -> __12Unk_800BB640`.
- Borrowed `Unk_800B8BC8_Sub` (what `Unk_800B8BC8::unk70` points to): `u16 unk98` at 0x98.
