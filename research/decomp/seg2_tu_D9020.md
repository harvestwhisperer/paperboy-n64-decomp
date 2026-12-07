# src/seg2/tu_D9020 — Unk_800BB9E8, a ground-probing behaviour

## Summary
- Purpose: an `Unk_800BB200` (kind 0x34) that on start sets its object off along its direction
  at `speed` (key 0x32; `func_8011127C` sets it) and clears its ground probe (0x14); the update
  (`func_80110C40`, 0x51C bytes, the ground probe and the object's sphere/effect, still asm)
  moves it.
- Data owned: `.rodata` the update's literals, `_vt.12Unk_800BB9E8` (vtable, compiled: vfunc2 is
  declared first so it is the key function).
- Types: `Unk_800BB9E8` (`include/types/unk_800BB9E8.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80110C40` | vfunc4: moves on the ground | vtable | asm | |
| `_._12Unk_800BB9E8` | destructor | | matching (`.set` alias) | `_._12Unk_800BB9E8` |
| `__12Unk_800BB9E8` | constructor (kind 0x34) | tu_D5370 | matching (asm label) | `__12Unk_800BB9E8` |
| `func_801111C8` | vfunc3: sets off at key 0x32's speed | vtable | matching | |
| `func_80111274` | vfunc2: stores its argument | vtable | matching | |
| `func_8011127C` | sets the speed | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB9E8 -> _vt.12Unk_800BB9E8`, `_._12Unk_800BB9E8 -> _._12Unk_800BB9E8`,
  `__12Unk_800BB9E8 -> __12Unk_800BB9E8`.
- Left as asm: `func_80110C40` (no draft).
