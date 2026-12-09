# src/seg2/tu_D01A0 — Unk_800BAA70, a plain ScriptedObject

## Summary
- Purpose: a subclass of scripted_object's `ScriptedObject` (made by game_object_manager's `makeClass13Object__17GameObjectManagerP12ObjectRecord`) whose
  three virtuals only call the base. tu_D03F0 is the same class shape.
- Data owned: `.rodata` `_vt.12Unk_800BAA70`, its vtable (compiled).
- Types: `Unk_800BAA70` (`include/types/unk_800BAA70.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800BAA70` | destructor | vtable | matching (`.set` alias) | `_._12Unk_800BAA70` |
| `__12Unk_800BAA70` | constructor | game_object_manager | matching (asm label) | `__12Unk_800BAA70` |
| `release__12Unk_800BAA70` | vfunc24: base | vtable | matching | |
| `advance__12Unk_800BAA70l` | vfunc26: base | vtable | matching | |
| `reset__12Unk_800BAA70` | vfunc57: base | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BAA70 -> _vt.12Unk_800BAA70`, `_._12Unk_800BAA70 -> _._12Unk_800BAA70`,
  `__12Unk_800BAA70 -> __12Unk_800BAA70`.
