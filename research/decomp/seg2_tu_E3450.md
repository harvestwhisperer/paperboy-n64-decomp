# src/seg2/tu_E3450 — Unk_8011C070, the Master.EDB record database

## Summary
- Purpose: the one instance `D_80129580`, itself a record: a growable array (by 20) of
  records. The EDB reader (tu_8AF90) adds one per entry by type (`func_8011B8D8`..
  `func_8011BDB8`, named with `func_8000D2FC`); `func_8011BF40` finds one by name;
  `func_8011B21C` deletes the unused ones (unk4 clear) and loads per type (0x30000: a texture
  set and a model handle into list 2; 0x50000: one handle into list 1; 0x70000: `count`
  handles into list 5; others nothing); `func_8011B070` releases them and deletes every record.
  The loaders use tu_90C10's resource manager `D_801272D0` (`func_800C8D94`, `func_800C8FF8`,
  `func_800CAA20`, ...).
- Data: `D_80129580` (its `.data`, `NULL`; `extern` while stubs remain).
- The purge and grow loops are inlined into their callers and also emitted alone
  (`func_8011B834`, `func_8011BFD4`): `static inline` helpers here.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011B070` | release and delete all records | tu_E1810 | matching |  |
| `func_8011B21C` | purge unused, load per type | tu_E1810 | matching |  |
| `func_8011B3E8`, `func_8011B4B8`, `func_8011B618` | load types 0x30000, 0x70000, 0x50000 |  | NON_MATCHING tier 1: load scheduling |  |
| `func_8011B5C4`, `func_8011B6B4`, `func_8011B780` | release types 0x50000, 0x70000, 0x30000 |  | matching |  |
| `func_8011B6A4`..`func_8011B82C` | empty loaders/releasers of the other types |  | matching |  |
| `func_8011B834` | purge unused records (unused) |  | matching |  |
| `func_8011B8D8`..`func_8011BDB8`, `func_8011BE88` | add a record of each type / an existing one | tu_8AF90 | matching |  |
| `func_8011BF40` | find by name | tu_E1810, tu_8D9F0, tu_90C10 | matching |  |
| `func_8011BFD4`, `func_8011C048` | grow (unused); empty | tu_E1810 | matching |  |
| `_._12Unk_8011C070` | destructor | tu_E1810 | NON_MATCHING tier 1: rename pending (constructor/destructor/vtable need their mangled names) | `_._12Unk_8011C070` |
| `func_8011C070` | constructor | tu_E1810 | matching | `__12Unk_8011C070` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
