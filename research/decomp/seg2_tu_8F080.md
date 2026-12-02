# src/seg2/tu_8F080 — the `.ODB` reader

## Summary
- Purpose: `func_800C6CA0(obj)` reads `<obj->name>.ODB` (the object's first 8 bytes are its
  name) with a `GolBinParser`: section 0x2C, `[count]` tokens for the byte table `obj->unk8`
  (`func_800EB484(count)`, then `func_800EB46C(token, index)`), after `obj->func_800F46DC()`;
  section 0x2D, `[count]` records (`obj->func_800F4710(count)` allocates them): 0x2E name,
  0x2F word, 0x30/0x31/0x32 three vectors. Called by tu_BA380's `func_800F3CE8`.
  `func_800C6F70` returns its argument (no callers).
- Strings: `"ODB"`.
- Data owned: `.rodata` `D_800B4510` (`"ODB"`), `jtbl_800B4518` (both `literal`), then junk in
  us only (`pad/seg2_800B452C`, empty in pal).
- Types: `include/types/unk_800C6CA0.h`: placeholders for tu_BA380's object
  (`Unk_800C6CA0`), its record (`_Record`) and tu_B38C0's table (`Unk_800EB46C`), with only the
  members this reader uses.
- The switch has an empty `case 0x2B` (any value below 0x2C with an empty body gives the ROM's
  decision tree, which tests `< 0x2D` after `== 0x2C`).
- Versions: only the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800C6CA0` | read `<name>.ODB` | tu_BA380 | matching | |
| `func_800C6F70` | identity | none | matching | |

## Reported to the coordinator
- `Unk_800C6CA0` is tu_BA380's class (methods `func_800F46DC`, `func_800F4710`), `Unk_800EB46C`
  tu_B38C0's (`func_800EB46C`, `func_800EB484`): their owners should take these placeholders over.
