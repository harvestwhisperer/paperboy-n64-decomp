# src/seg2/tu_D04A0 — Unk_800BB018, an Unk_800B9300 carrying a world object

## Summary
- Purpose: a subclass of tu_C2F00's `Unk_800B9300` (made by tu_BA380's `func_800F2E90`, which
  sets `carried` with `func_8010817C`): the carried world object moves and turns with it
  (vfunc31/32 forward to its entity) and goes back to the factory (`D_801294E0`) on release
  (vfunc24), renamed "COLLIDE" meanwhile when `unk70->unk90` is set.
- Strings: "COLLIDE" (`D_800BB010`, a literal now).
- Data owned: `.rodata` "COLLIDE", `_vt.12Unk_800BB018` (vtable, compiled); the junk after the vtable is
  the new piece `pad/seg2_800BB1F8` (`tools/obj_fit.py`).
- Types: `Unk_800BB018` (`include/types/unk_800BB018.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801080C0` | vfunc31: turns the carried object too | vtable | matching | |
| `func_80108124` | vfunc32: moves the carried object too | vtable | matching | |
| `func_8010817C` | sets `carried` | tu_BA380 | matching | |
| `_._12Unk_800BB018` | destructor | vtable | matching (`.set` alias) | `_._12Unk_800BB018` |
| `__12Unk_800BB018` | constructor | tu_BA380 | matching (asm label) | `__12Unk_800BB018` |
| `func_801081DC` | vfunc24: hands `carried` back | vtable | matching | |
| `func_8010829C` | vfunc26: base, then the world object's update | vtable | matching | |
| `func_801082E8` | vfunc57: base, flags 0x100 | vtable | matching | |
| `func_80108318` | `carried` | | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BB018 -> _vt.12Unk_800BB018`, `_._12Unk_800BB018 -> _._12Unk_800BB018`,
  `__12Unk_800BB018 -> __12Unk_800BB018`.
