# src/seg2/odb_reader — the `.ODB` reader

## Summary
- Purpose: `Odb_Read(obj)` reads `<obj->name>.ODB` (the object's first 8 bytes are its
  name) with a `GolBinParser`: section 0x2C, `[count]` tokens for the byte table `obj->unk8`
  (`resize__9TokenListUc(count)`, then `setAt__9TokenListlSc(token, index)`), after `obj->allocTable__7OdbFile()`;
  section 0x2D, `[count]` records (`obj->allocRecords__7OdbFileUl(count)` allocates them): 0x2E name,
  0x2F word, 0x30/0x31/0x32 three vectors. Called by game_object_manager's `getOdb__17GameObjectManagerPCc`.
  `func_800C6F70` returns its argument (no callers).
- Strings: `"ODB"`.
- Data owned: `.rodata` `D_800B4510` (`"ODB"`), `jtbl_800B4518` (both `literal`), then junk in
  us only (`pad/seg2_800B452C`, empty in pal).
- Types: `include/types/odb_file.h`: placeholders for game_object_manager's object
  (`OdbFile`), its record (`_Record`) and object_table's table (`TokenList`), with only the
  members this reader uses.
- The switch has an empty `case 0x2B` (any value below 0x2C with an empty body gives the ROM's
  decision tree, which tests `< 0x2D` after `== 0x2C`).
- Versions: only the junk differs.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Odb_Read` | read `<name>.ODB` | game_object_manager | matching | |
| `func_800C6F70` | identity | none | matching | |

## Reported to the coordinator
- `OdbFile` is game_object_manager's class (methods `allocTable__7OdbFile`, `allocRecords__7OdbFileUl`), `TokenList`
  object_table's (`setAt__9TokenListlSc`, `resize__9TokenListUc`): their owners should take these placeholders over.
