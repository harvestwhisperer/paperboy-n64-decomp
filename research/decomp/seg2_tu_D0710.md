# src/seg2/tu_D0710 — Unk_800BB200, the behaviour base

## Summary
- Purpose: the base class of the behaviours tu_D5370's factory makes and deletes (tu_D07B0 ..
  tu_D9020): a kind (`kind`, 0x27 here; each subclass's constructor sets its own), the object it
  drives (`obj`, an `Unk_800B9300`), then the vtable. vfunc1 sets both; vfunc2 takes a parameter
  (a target, a leader...), vfunc3 starts, vfunc4 updates; all do nothing here. The destructor is
  not virtual: the factory (`func_8010D23C`) deletes through this class.
- Data owned: `.rodata` `_vt.12Unk_800BB200` (vtable, compiled; the junk after it is `pad/seg2_800BB238`).
- Types: `Unk_800BB200` (`include/types/unk_800BB200.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._12Unk_800BB200` | destructor | subclasses, tu_D5370 | matching (`.set` alias) | `_._12Unk_800BB200` |
| `__12Unk_800BB200` | constructor | subclasses | matching (asm label) | `__12Unk_800BB200` |
| `func_80108380` | vfunc4 (update): nothing | vtables | matching | |
| `func_80108388` | vfunc3 (start): nothing | vtables | matching | |
| `func_80108390` | vfunc2(arg): nothing | vtables | matching | |
| `func_80108398` | nothing | tu_D5370 (before deleting) | matching | |
| `func_801083A0` | vfunc1: sets kind and object | vtables | matching | |
| `func_801083AC` | kind | | matching | |
| `func_801083B8` | vfunc6: nothing | vtables | matching | |
| `func_801083C0` | vfunc5: nothing | vtables | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB200 -> _vt.12Unk_800BB200`, `_._12Unk_800BB200 -> _._12Unk_800BB200`,
  `__12Unk_800BB200 -> __12Unk_800BB200`.
