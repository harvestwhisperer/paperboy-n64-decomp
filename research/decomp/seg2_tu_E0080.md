# src/seg2/src/seg2/tu_E0080 — Unk_800BC640, not drawn

## Summary
- Purpose: an `Unk_800BC580` (tu_DE960) of one track object, loaded with resource mask
  0x606; links each material to its `D_80129050` entry by name. Made by the factory `Unk_800BC3F0` (tu_DDF60).
- Data owned: `.rodata` the vtable `D_800BC640` (compiled).
- Types: `Unk_800BC640` (`include/types/unk_800BC640.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80117CA0` | vfunc4: 0 | matching |
| `func_80117CA8` | vfunc3: 0 | matching |
| `func_80117CB0` | vfunc2: unloads the track object | matching |
| `func_80117CF8` | vfunc6: loads it | matching |
| `func_80117E00`, `func_80117E24` | destructor, constructor | matching |

## Reported to the coordinator
- Renames: `D_800BC640 -> _vt.12Unk_800BC640`, `func_80117E00 -> _._12Unk_800BC640`, `func_80117E24 -> __12Unk_800BC640`.
