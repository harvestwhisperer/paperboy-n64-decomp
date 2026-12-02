# src/seg2/tu_E50C0 — Unk_800BCA78, the effect of Master.EDB type 0x70000

## Summary
- Purpose: a list-5 resource (`Unk_8011C34C` record) driven through tu_E0240
  (`func_80117E60`, `func_80118C3C` with three colours `D_800BCAF0`..`D_800BCAF8`); keeps a
  ring of random offsets from tu_DD50's table (`randomSigned`, inlined twice with its own
  literals).
- Data owned: literals, the vtable, the three colours (still stubs; the last carries junk).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011CCE0`, `func_8011CE3C` | slot 6 (set-up), slot 4 (draw/update) | vtable | asm (not drafted) |  |
| `func_8011D234`, `func_8011D2D8` | refill all / one random offset |  | matching |  |
| `func_8011D360`..`func_8011D49C` | slots 12, 11, 10, 9, an empty function, slots 3, 2 | vtable | matching |  |
| destructor, constructor |  | factory | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_800BCA78`, `__12Unk_800BCA78` |
| `func_8011D534`, `func_8011D53C` | slots 8/7: empty | vtable | matching |  |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
