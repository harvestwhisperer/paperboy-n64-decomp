# src/seg2/tu_92F70 — Unk_800B4700, Unk_800B4A50 with one word

## Summary
- Purpose: `Unk_800B4700`, an `Unk_800B4A50` (tu_98440) with a word at 0x34 (-1 when built).
  The player's world entity (tu_BFF50, vtable `_vt.12Unk_800B8BC8`, constructor `__12Unk_800B8BC8`)
  derives from it.
- Data owned: `.rodata` `_vt.12Unk_800B4700`, `_vt.12Unk_800B4700`. The class declares no virtual but
  its destructor, which is not compiled in the default build, yet cc1pln64 emits the vtable here
  (global) with the constructor: the compiled vtable stands in for the stub in both builds.
- Types: `include/types/unk_800B4700.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800B4700` | destructor | vtable, `_._12Unk_800B8BC8` | NON_MATCHING tier 1 (matches; needs its rename) | `_._12Unk_800B4700` |
| `func_800CABB4` | constructor (asm label): `unk34 = -1` | `__12Unk_800B8BC8` | matching | `__12Unk_800B4700` |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B4700 _vt.12Unk_800B4700`, `_._12Unk_800B4700 _._12Unk_800B4700`; optionally
  `func_800CABB4 __12Unk_800B4700`.
