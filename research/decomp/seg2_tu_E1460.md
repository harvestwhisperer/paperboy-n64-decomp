# src/seg2/tu_E1460 — Unk_800BC6D0, the base of the Master.EDB effects

## Summary
- Purpose: the base class of the seven effect classes `Unk_801198C8::func_80119430` makes from
  Master.EDB records (types 0x10000..0x70000). Derives from tu_DBDA0's `Unk_800BBAA0` (one
  word, then the vptr; S3's TU: defined here in `include/types/unk_800BBAA0.h` so the family
  builds). The base's `unk0` holds the effect's current resource handle (`Unk_800CAA20*`,
  set by slot 11, cleared by slot 12, which also tells the master).
- Fields: `next` (effects of one owner form a list; slots 3/4 pass on down it), `owner`
  (`Unk_800BC6D0_Owner`, the world entity that made it), `record`, `type`, `priority` (s8,
  orders the slots of a `Unk_8011C9A4` list), `unk1C` (on/off: slots 9/10).
- Data owned: `.rodata` vtable `_vt.12Unk_800BC6D0` (12 slots; the word after it is junk).
- Types: `include/types/unk_800BC6D0.h`, `unk_800BBAA0.h`, `unk_800BC6D0_owner.h`.
- Emission: the ROM has the overridden slots first (12, 11, 10, 9, 4, 3, 2, 6), the vtable,
  then destructor, constructor, accessors, slots 8 and 7: the inline tail of a class whose
  vtable is emitted here. Until the renames, `#pragma interface` keeps the vtable asm and
  every body is ordinary, in ROM order.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80119080` | slot 12: tells the master (`func_801195D8`), clears the handle | slot 3/11 | matching |  |
| `func_801190B4` | slot 11: sets the handle; runs slot 12 when off | subclasses | matching |  |
| `func_801190EC`, `func_801190F4` | slots 10/9: clear/set `unk1C` |  | matching |  |
| `func_80119100` | slot 4: passes on to `next` |  | matching |  |
| `func_80119138` | slot 3 (dt): passes on, then starts/stops against the master |  | matching |  |
| `func_801191D4` | slot 2: the base's |  | matching |  |
| `func_801191F0` | slot 6 (type, owner, record): stores them, base slot 1 | factory | matching |  |
| `_._12Unk_800BC6D0`, `func_80119238` | destructor, constructor | subclasses | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_800BC6D0`, `__12Unk_800BC6D0` |
| `func_80119280`..`func_801192D4` | accessors (priority, on-and-active, active, on, next, record) | none (inline tail) | matching |  |
| `func_801192E0`, `func_801192E8` | slots 8/7: empty |  | matching |  |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
