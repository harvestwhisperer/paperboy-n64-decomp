# src/seg2/tu_D6680 — Unk_800BB700, the rise behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x3B) that raises its object's target (the object itself if
  it has none) by `speed` (key 0x32, read on start) per second.
- Data owned: `.rodata` `_vt.12Unk_800BB700` (vtable), then the literal 0.001 (after the vtable: the two
  virtuals are an inline tail emitted by `#pragma implementation`).
- Types: `Unk_800BB700` (`include/types/unk_800BB700.h`, `#pragma interface`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800BB700` | destructor | | matching (`.set` alias) | `_._12Unk_800BB700` |
| `__12Unk_800BB700` | constructor (kind 0x3B) | tu_D5370 | matching (asm label) | `__12Unk_800BB700` |
| `func_8010E304` | vfunc4: raises the target | vtable | matching (inline tail) | |
| `func_8010E384` | vfunc3: speed = key 0x32 | vtable | matching (inline tail) | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB700 -> _vt.12Unk_800BB700`, `_._12Unk_800BB700 -> _._12Unk_800BB700`,
  `__12Unk_800BB700 -> __12Unk_800BB700`.
