# src/seg2/tu_CFE20 — Unk_800BA890, a collectable that touches its list

## Summary
- Purpose: a subclass of tu_C2F00's `Unk_800B9300` (made by tu_BA380's `func_800F3AF8`). Each
  update (vfunc26) it walks its object groups (`groups`, 0xE8) with tu_B8300's iterator and sends
  message 0x3B to every object it touches (`func_800F7DC0`); vfunc59 hands it to the player:
  key 0x3A says what it is (1: an item checked with key 0x37 and `func_80106DA0`; 10: a count
  in `GameSubContext` 0xFE/0xFF; else `func_80106EA4`), then sound 0xD2 (0xAE) and it goes.
- Data owned: `.rodata` `_vt.12Unk_800BA890`, its vtable (emitted with vfunc59, the key function).
- Types: `Unk_800BA890` (`include/types/unk_800BA890.h`); uses the borrowed `Unk_800B9300`,
  `Unk_800B8BC8` and `Unk_800F0B74` headers (workers R1/R2).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80107A40` | vfunc59: the player takes it | vtable | matching (emits the vtable) | |
| `_._12Unk_800BA890` | destructor | vtable | matching (`.set` alias) | `_._12Unk_800BA890` |
| `__12Unk_800BA890` | constructor | tu_BA380 | matching (asm label) | `__12Unk_800BA890` |
| `func_80107C58` | vfunc24: base | vtable | matching | |
| `func_80107C74` | vfunc26: message 0x3B to every touched object | vtable | matching | |
| `func_80107D9C` | vfunc57: base | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.12Unk_800BA890 -> _vt.12Unk_800BA890`, `_._12Unk_800BA890 -> _._12Unk_800BA890`,
  `__12Unk_800BA890 -> __12Unk_800BA890`.
- Player flags 0x80000 and 0x100000 are set in `Unk_80128FD8::actions` (0x254).
- `Unk_800CB950` gained an inline constructor from two `Unk_800B4700*`.
- `Unk_80128FD8` (game.h): added `func_80106DA0(s32)`, `func_80106EA4(s32)` (tu_CA860).
