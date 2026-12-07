# src/seg2/tu_8F080 — the `.ODB` reader

## Summary
- Purpose: `Odb_Read(obj)` reads `<obj->name>.ODB` (the object's first 8 bytes are its
  name) with a `GolBinParser`: section 0x2C, `[count]` tokens for the byte table `obj->unk8`
  (`resize__9TokenListUc(count)`, then `setAt__9TokenListlSc(token, index)`), after `obj->allocTable__7OdbFile()`;
  section 0x2D, `[count]` records (`obj->allocRecords__7OdbFileUl(count)` allocates them): 0x2E name,
  0x2F word, 0x30/0x31/0x32 three vectors. Called by tu_BA380's `getOdb__17GameObjectManagerPCc`.
  `func_800C6F70` returns its argument (no callers).
- Strings: `"ODB"`.
- Data owned: `.rodata` `D_800B4510` (`"ODB"`), `jtbl_800B4518` (both `literal`), then junk in
  us only (`pad/seg2_800B452C`, empty in pal).
- Types: `include/types/odb_file.h`: placeholders for tu_BA380's object
  (`OdbFile`), its record (`_Record`) and tu_B38C0's table (`TokenList`), with only the
  members this reader uses.
- The switch has an empty `case 0x2B` (any value below 0x2C with an empty body gives the ROM's
  decision tree, which tests `< 0x2D` after `== 0x2C`).
- Versions: only the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Odb_Read` | read `<name>.ODB` | tu_BA380 | matching | |
| `func_800C6F70` | identity | none | matching | |

## Reported to the coordinator
- `OdbFile` is tu_BA380's class (methods `allocTable__7OdbFile`, `allocRecords__7OdbFileUl`), `TokenList`
  tu_B38C0's (`setAt__9TokenListlSc`, `resize__9TokenListUc`): their owners should take these placeholders over.
