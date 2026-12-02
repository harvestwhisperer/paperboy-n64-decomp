# src/main/tu_4B220 — Unk_8004A6AC, 32 flagged slots

## Summary
- Purpose: a small non-polymorphic class (`Unk_8004A6AC`, named after its constructor): a word
  and 32 slots, each two 1-bit flags over a 30-bit value. Methods count the slots with either
  flag set. seg2's `Unk_800CAFA0` embeds one at 0xB8 (its constructor calls ours, and
  `tu_932C0`/`tu_94AA0`/seg3 `tu_FF910` call the counters on it).
- Strings, data: none.
- Types: new `Unk_8004A6AC`, `Unk_8004A6AC_Slot` (`include/types/unk_8004a6ac.h`). The flag
  at bit 30 is a signed bitfield (tested `sll 1; bltz`), bit 31 unsigned.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004A620` | counts slots with flag 30 | `func_800CAEE0`, `func_800CD424`, `func_80137DD4` | matching | |
| `func_8004A650` | counts slots with flag 31 | `func_800CAF48` | matching | |
| `func_8004A67C` | the same as `func_8004A620` | `func_800CAF14` | matching | |
| `__12Unk_8004A6AC` | constructor (asm label; mangled `__12Unk_8004A6AC`) | `__12Unk_800CAFA0` | matching | `__12Unk_8004A6AC` |

## Reported to the coordinator
- Rename `__12Unk_8004A6AC __12Unk_8004A6AC` (auto; the constructor's mangled name, atlas rule).
- `Unk_800CAFA0` (seg2) has an `Unk_8004A6AC` member at 0xB8.
