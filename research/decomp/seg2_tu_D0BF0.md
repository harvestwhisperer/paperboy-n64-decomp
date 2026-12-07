# src/seg2/tu_D0BF0 — Unk_800BB328, the steering behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x32) that steers its object toward its target
  (`Unk_800B9300::target`; away from it for kind 0x31, tu_D5C90's subclass) at a turn rate from
  key 0x33, around the nearest other object in the way (the effect system's
  `func_800EEBC4`; not for kind 0x33, `Unk_80109328` here), and keeps it on the ground its
  probe (tu_B78F0's `Unk_800EFEBC` at 0x10) finds, `height` (key 0x28) above it: on the ground it
  moves at the speed of key 0x32 (rate key 0x3D), in the air it falls (-16 per second²).
  Reaching the target sends key 0x3D (`func_800FB8D0`).
- Data owned: `.rodata` the float literals of vfunc4, `_vt.12Unk_800BB328` (vtable, compiled through
  `#pragma implementation`, so it is emitted while vfunc4, the key function, is asm).
- Types: `Unk_800BB328`, `Unk_80109328` (`include/types/unk_800BB328.h`, `#pragma interface`);
  borrowed `Unk_800EFEBC` (worker G).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80108810` | vfunc4: steers | vtable | NON_MATCHING tier 3 (0xAB8 vs 0xAF4) | |
| `_._12Unk_80109328` | `Unk_80109328` destructor | | matching (inline tail, `.set` alias) | `_._12Unk_80109328` |
| `__12Unk_80109328` | `Unk_80109328` constructor (kind 0x33; inlines the base's) | tu_D5370 | matching (inline tail) | `__12Unk_80109328` |
| `_._12Unk_800BB328` | destructor | tu_D5C90 | matching (inline tail) | `_._12Unk_800BB328` |
| `__12Unk_800BB328` | constructor | tu_D5370, tu_D5C90 | matching (inline tail) | `__12Unk_800BB328` |
| `func_801093F4` | vfunc3: clears the probe, reads the height | vtable | matching (inline tail) | |
| `func_80109450` | vfunc2: stores its argument | vtable | matching (inline tail) | |

The six bodies after the vtable are out-of-class `inline` definitions emitted by `#pragma
implementation` in reverse order; the subclass's constructor inlines the base's because it is
defined after it.

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB328 -> _vt.12Unk_800BB328`, `_._12Unk_80109328 -> _._12Unk_80109328`,
  `__12Unk_80109328 -> __12Unk_80109328`, `_._12Unk_800BB328 -> _._12Unk_800BB328`,
  `__12Unk_800BB328 -> __12Unk_800BB328`.
