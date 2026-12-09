# src/seg2/tu_D03F0 — Unk_800BAE30, a plain ScriptedObject

## Summary
- Purpose: a subclass of scripted_object's `ScriptedObject` (made by game_object_manager's `makeClass15Object__17GameObjectManagerP12ObjectRecord`) whose
  three virtuals only call the base (the same shape as tu_D01A0's).
- Data owned: `.rodata` `_vt.12Unk_800BAE30`, its vtable (compiled).
- Types: `Unk_800BAE30` (`include/types/unk_800BAE30.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800BAE30` | destructor | vtable | matching (`.set` alias) | `_._12Unk_800BAE30` |
| `__12Unk_800BAE30` | constructor | game_object_manager | matching (asm label) | `__12Unk_800BAE30` |
| `release__12Unk_800BAE30` | vfunc24: base | vtable | matching | |
| `advance__12Unk_800BAE30l` | vfunc26: base | vtable | matching | |
| `reset__12Unk_800BAE30` | vfunc57: base | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BAE30 -> _vt.12Unk_800BAE30`, `_._12Unk_800BAE30 -> _._12Unk_800BAE30`,
  `__12Unk_800BAE30 -> __12Unk_800BAE30`.
