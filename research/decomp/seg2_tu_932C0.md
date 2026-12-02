# src/seg2/tu_932C0 — Unk_800CAFA0, GameSubContext's 0x1C entries

## Summary
- Purpose: `Unk_800CAFA0`, the 0x144-byte object `GameSubContext::unk98` holds 0x1C of
  (tu_8EB0): a flag word pointer (0x4), five named entries (`"NONE"` when built), an
  `Unk_8004A6AC` slot table at 0xB8 and three queries on it, and bit set/test on the flag word.
- Strings: `"NONE"` (the entries' default name).
- Data owned: `.rodata` `D_800B47D0`, the `"NONE"` literal (scope `literal`), the rest of its
  word (`RODATA_JUNK`, version-specific) and junk (`pad/seg2_800B47D8`; us `"Map: On"`).
- Types: `Unk_800CAFA0`, `Unk_800CAFA0_Entry` in `include/types/game.h`. The free-function
  declarations of `tu_932C0.h` are now methods; tu_8EB0's four calls follow.
- Versions: only the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800CAEE0` | `slots.unk0 ? slots.func_8004A620() : 0` | tu_8EB0 | matching | |
| `func_800CAF14` | same with `func_8004A67C` | tu_8EB0 | matching | |
| `func_800CAF48` | same with `func_8004A650` | none in asm | matching | |
| `_._12Unk_800CAFA0` | destructor | `delete[]` in tu_8EB0 | matching | |
| `__12Unk_800CAFA0` | constructor; the words before `slots` are member initialisers (stored before its constructor) | `new[]` in tu_8EB0 | matching | |
| `func_800CB040` | set/clear bit `bit` of `*unk4` | | matching | |
| `func_800CB080` | test bit `bit` of `*unk4` | | matching | |
