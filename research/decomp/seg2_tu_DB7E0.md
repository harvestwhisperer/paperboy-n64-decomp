# src/seg2/tu_DB7E0 — Unk_80113994, an attachable sphere

## Summary
- Purpose: a sphere (centre, radius) that can be attached (flags bit 0) to a parent object:
  attached, its centre is an offset in the parent entity's frame (GolWorldEntity vfunc14/15
  turn it to and from world space). No vtable.
- Data owned: `.rodata` the 1.0 literal (`D_800BBA90`, scope literal), junk after it
  (`pad/seg2_800BBA94`).
- Types: `Unk_80113994`, `Unk_80113994_Parent` (`include/types/unk_80113994.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80113400` | sets the parent, keeping the world centre | matching |
| `func_801135A4` | point inside | matching |
| `func_801136E0` | sets the world centre | NON_MATCHING tier 1 |
| `func_801137C0` | world centre | NON_MATCHING tier 1 |
| `func_80113894` | attach/detach, keeping the world centre | matching |
| `func_801138F4`, `func_80113940` | copy from another | matching |
| `func_80113960`, `func_80113968` | empty | matching |
| `_._12Unk_80113994`, `__12Unk_80113994` | destructor, constructor | matching (aliases) |

## Open questions
- The parent's class (position at 0, a world object at 0x5C) is unknown.
