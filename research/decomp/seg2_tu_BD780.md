# src/seg2/tu_BD780 — Unk_800B88D0, a billboard round object

## Summary
- Purpose: `Unk_800B88D0` (`include/types/unk_800B88D0.h`, 0x164 bytes) derives from
  `Unk_800B9300` (tu_C2F00): it is shown as its track object's billboard, keeps its own
  direction and up vectors (normalized on set, default (1,0,0) and (0,0,1)), moves the
  billboard and its children with it, and adds one virtual (vfunc60, the billboard's
  position, else its own).
- Data owned: `.rodata` the vtable `_vt.12Unk_800B88D0` (60 slots), 1.0f for the constructor
  (`D_800B8AB8`, both `INCLUDE_RODATA` while the constructor is parked).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800F53A0` | vfunc32: set position (billboard, self, children) | vtable | matching | |
| `func_800F5434` | vfunc60: position of the billboard | vtable | matching | |
| `func_800F5474` | vfunc31: set direction and up (normalized) | vtable | matching | |
| `func_800F54B8` | vfunc30: get direction and up | vtable | matching | |
| `_._12Unk_800B88D0` | destructor | vtable | NON_MATCHING tier 1: needs its atlas name | `_._12Unk_800B88D0` |
| `func_800F5514` | constructor | none found | NON_MATCHING tier 1: needs the vtable's name | `__12Unk_800B88D0` |
| `func_800F5568` | vfunc24: Unk_800B9300's | vtable | matching | |
| `func_800F5584` | vfunc26: Unk_800B9300's | vtable | matching | |
| `func_800F55A0` | vfunc57: Unk_800B9300's | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B88D0 -> _._12Unk_800B88D0`, `_vt.12Unk_800B88D0 -> _vt.12Unk_800B88D0` (auto).
