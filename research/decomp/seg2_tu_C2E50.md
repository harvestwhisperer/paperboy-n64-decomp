# src/seg2/tu_C2E50 — Unk_800B8DA0, an empty subclass of scripted_object's game object

## Summary
- Purpose: `Unk_800B8DA0` (vtable `_vt.12Unk_800B8DA0`, constructor `__12Unk_800B8DA0`) derives from
  scripted_object's `ScriptedObject` (vtable `_vt.14ScriptedObject`, constructor `__14ScriptedObject`) and adds no
  fields; its three overrides (slots 24, 26, 57) only call the base's. The vtable is in this
  TU's `.rodata` (the key function, the destructor, is here); the class's constructor is called
  from nowhere in the asm (seg3 or a table may make it).
- Strings: none. Data owned: the vtable (stub until its rename).
- Types: `include/types/unk_800B8DA0.h`; `include/types/scripted_object.h` is a stand-in for
  worker R2's class (constructor, destructor, the three slots called here).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `_._12Unk_800B8DA0` | destructor | NON_MATCHING tier 1: matches; needs its atlas name (`_._12Unk_800B8DA0`) |
| `__12Unk_800B8DA0` | constructor | matching (label) |
| `release__12Unk_800B8DA0` | vfunc24: the base's | matching |
| `advance__12Unk_800B8DA0l` | vfunc26: the base's | matching |
| `reset__12Unk_800B8DA0` | vfunc57: the base's | matching |

## Reported to the coordinator
- Renames: `_._12Unk_800B8DA0 _._12Unk_800B8DA0`, `__12Unk_800B8DA0 __12Unk_800B8DA0`,
  `_vt.12Unk_800B8DA0 _vt.12Unk_800B8DA0` (auto).
- `ScriptedObject` stand-in: merge into R2's header (vfunc24 = `release__14ScriptedObject`, vfunc26 =
  `advance__14ScriptedObjectl`, slots 57-59 `reset__14ScriptedObject`, `perform__14ScriptedObjectlUc`, `custom__14ScriptedObjectUc`).
