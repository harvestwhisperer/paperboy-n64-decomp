# src/seg2/tu_D9810 — Unk_80111504, the effect system

## Summary
- Purpose: a singleton (`D_80129040` while it lives) of two members: tu_B78F0's object
  (`Unk_800EFF10`, itself a singleton at `D_801286B0`) and tu_B4920's 0x378-byte table
  (`Unk_800EF238`). Three methods forward to both. tu_B4920 reads `D_80129040`
  (`func_800ED448` calls `unk0.func_800EFCE4`, `func_800EF3C0` uses `&table`).
- Data: `D_80129040` (4 bytes of `.data`) is in the atlas as tu_D6330's; this TU is its only
  writer, so it is probably this TU's (open).
- Types: `Unk_80111504` (`include/types/unk_80111504.h`); `Unk_800EFF10`, `Unk_800EF238`
  defined minimally for it (owned by worker G: tu_B78F0, tu_B4920).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80111430` | `table.func_800EF14C(n)` | tu_B4920? | matching | |
| `func_8011144C` | resets both members (`func_800EFCD4`, `func_800EF134`) | | matching | |
| `func_80111478` | `func_800EFCDC`, `func_800EF170` on the members | | matching | |
| `_._12Unk_80111504` | destructor: clears `D_80129040` | | matching (`.set` alias) | `_._12Unk_80111504` |
| `__12Unk_80111504` | constructor: sets `D_80129040` | | matching (asm label) | `__12Unk_80111504` |

The ROM's destructor destroys both with 2 and frees itself: members, not bases (a base
destructor would get the caller's flags).

## Reported to the coordinator
- Renames (auto): `_._12Unk_80111504 -> _._12Unk_80111504`, `__12Unk_80111504 -> __12Unk_80111504`.
- Classes of worker G defined here (minimal): `Unk_800EFF10` (tu_B78F0, field 0 read by
  `func_800EFCE4`), `Unk_800EF238` (tu_B4920). The TU aliases their destructors
  (`_._12Unk_800EF238 = _._12Unk_800EF238`, `_._12Unk_800EFF10 = _._12Unk_800EFF10`) until G compiles
  them; drop those aliases at the merge.
- `D_80129040`: probably this TU's `.data` rather than tu_D6330's.
