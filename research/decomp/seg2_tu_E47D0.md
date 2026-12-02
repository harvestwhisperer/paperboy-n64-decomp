# src/seg2/tu_E47D0 — Unk_8011C9A4, a list of named resource slots

## Summary
- Purpose: entries {effect, handle, name[8]}; the first `active` are in use, ordered by their
  effects' `priority`. `func_8011C3F0` hands slot i to an effect (stopping the previous holder
  through the master) and sorts it in; `func_8011C6CC` does so by name, `func_8011C770` with
  the last free slot or slot 0; `func_8011C7F4`/`func_8011C8D8` add a handle (name or "").
- Data owned: the literal "" (`D_800BC9E0`, compiled; `RODATA_JUNK` and a pad after it).
- Versions: identical code (the junk after "" differs).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011C3F0` | assign a slot |  | NON_MATCHING tier 1: load order |  |
| `func_8011C5BC` | remove a handle, release it |  | matching |  |
| `func_8011C6CC`, `func_8011C770` | take by name / any | tu_E1CC0, tu_E27E0, tu_E50C0 | matching / NON_MATCHING tier 2 (branch) |  |
| `func_8011C7A8`, `func_8011C7F4`, `func_8011C8D8` | has room for a priority; add | tu_E3450 | matching |  |
| `func_8011C930`, `func_8011C938`, `func_8011C978` | empty; clear; set kind | tu_E4DB0 | matching |  |
| `_._12Unk_8011C9A4` | destructor | tu_E4DB0 | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_8011C9A4` |
| `func_8011C9A4` | constructor | tu_E4DB0 | matching | `__12Unk_8011C9A4` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
