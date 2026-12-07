# src/seg2/tu_D85A0 — Unk_800BB998, a behaviour with a ground probe

## Summary
- Purpose: an `Unk_800BB200` (kind 0x28) with a ground probe (0xC) and a start velocity at
  0x78 (vfunc3: along the object's direction at key 0x32's speed, or from the object's model
  data when `obj->world->obj->animEntity` has some: `0x8C`, flags `0x68 & 0x20000`, `0xB4` /
  `0x98`); its update (0x7A8 bytes) is still asm.
- Data owned: `.rodata` `D_800BB970` and the asm functions' literals, `_vt.12Unk_800BB998` (vtable: a
  stub, `_vt.12Unk_800BB998` set to it, while vfunc3, the key function, is asm).
- Types: `Unk_800BB998` (`include/types/unk_800BB998.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801101C0` | vfunc4 | vtable | asm | |
| `func_80110968` | vfunc3: the start velocity | vtable | asm | |
| `_._12Unk_800BB998` | destructor | | matching (`.set` alias) | `_._12Unk_800BB998` |
| `__12Unk_800BB998` | constructor (kind 0x28) | tu_D5370 | matching (asm label) | `__12Unk_800BB998` |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB998 -> _vt.12Unk_800BB998`, `_._12Unk_800BB998 -> _._12Unk_800BB998`,
  `__12Unk_800BB998 -> __12Unk_800BB998`.
- Left as asm: `func_801101C0`, `func_80110968` (no drafts).
