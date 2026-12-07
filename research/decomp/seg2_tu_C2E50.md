# src/seg2/tu_C2E50 — Unk_800B8DA0, an empty subclass of tu_C2F00's game object

## Summary
- Purpose: `Unk_800B8DA0` (vtable `_vt.12Unk_800B8DA0`, constructor `__12Unk_800B8DA0`) derives from
  tu_C2F00's `Unk_800B9300` (vtable `_vt.12Unk_800B9300`, constructor `func_80101E00`) and adds no
  fields; its three overrides (slots 24, 26, 57) only call the base's. The vtable is in this
  TU's `.rodata` (the key function, the destructor, is here); the class's constructor is called
  from nowhere in the asm (seg3 or a table may make it).
- Strings: none. Data owned: the vtable (stub until its rename).
- Types: `include/types/unk_800B8DA0.h`; `include/types/unk_800B9300.h` is a stand-in for
  worker R2's class (constructor, destructor, the three slots called here).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `_._12Unk_800B8DA0` | destructor | NON_MATCHING tier 1: matches; needs its atlas name (`_._12Unk_800B8DA0`) |
| `__12Unk_800B8DA0` | constructor | matching (label) |
| `func_800FAAC8` | vfunc24: the base's | matching |
| `func_800FAAE4` | vfunc26: the base's | matching |
| `func_800FAB00` | vfunc57: the base's | matching |

## Reported to the coordinator
- Renames: `_._12Unk_800B8DA0 _._12Unk_800B8DA0`, `__12Unk_800B8DA0 __12Unk_800B8DA0`,
  `_vt.12Unk_800B8DA0 _vt.12Unk_800B8DA0` (auto).
- `Unk_800B9300` stand-in: merge into R2's header (vfunc24 = `func_800FB21C`, vfunc26 =
  `func_800FB360`, slots 57-59 `func_80101C78`, `func_800FFCF4`, `func_80100E50`).
