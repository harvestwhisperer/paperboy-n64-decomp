# src/seg2/tu_BCFA0 — the object description database

## Summary
- Purpose: `ObjectDescDb`, the database of object descriptions (`ObjectDesc`) by name; its
  one instance is `gObjectDescDb` (also `GameSession::unk3C`, "the `.OCB` object definitions").
  Adds descriptions (grown 20 at a time, in the heap `gSeg3HeapId` when set), removes them,
  finds them by name, index or `unk64`, finds the objects made from one, and reads `.OCB`
  files through `Ocb_Read` (tu_8E850), optionally from another directory
  (`gDirectoryStack`, pushed and popped).
- `Str_CopyLower` is a free function: a recursive lower-case copy.
- Types: `include/types/object_desc_db.h` (new).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `add__12ObjectDescDb` | add a description | tu_86D20, tu_8E850, tu_A80B0, tu_DBE20 | matching | |
| `func_800F4D48` | empty | tu_8BA90 | NON_MATCHING tier 2: the ROM has a 0x18 frame | |
| `remove__12ObjectDescDbP10ObjectDesc` | remove and delete a description | `removeAll__12ObjectDescDb` | matching | |
| `findObject__12ObjectDescDbPCcSc` | object of a description with `unk64 == key` | tu_B8300, tu_BE2F0 | matching | |
| `getObject__12ObjectDescDbPCcl` | `n`th object of a description | tu_A80B0 | NON_MATCHING tier 2: inner loop shape | |
| `getKind__12ObjectDescDbPCc` | `kind` of a description | none | matching | |
| `contains__12ObjectDescDbPCc` | is there a description `name` | tu_B8300 | matching | |
| `indexOf__12ObjectDescDbPCc` | index of a description | tu_B8300 | matching | |
| `getNth__12ObjectDescDbl` | `n`th description (from 0) | none | matching | |
| `getAt__12ObjectDescDbl` | description at an index | tu_B8300 | matching | |
| `find__12ObjectDescDbPCc` | description by name (the last if none) | many | matching | |
| `findByClass__12ObjectDescDbl` | description by `unk64` | tu_86D20 | matching | |
| `Str_CopyLower` | lower-case copy | none | NON_MATCHING tier 2: tail call not made a jump | |
| `removeAll__12ObjectDescDb` | remove all | tu_86D20 | matching | |
| `load__12ObjectDescDbPCcl` | read an `.OCB` | tu_86D20 | matching | |
| `loadFromDir__12ObjectDescDbPCcT1l` | read an `.OCB` from a directory | tu_86D20 | matching | |
| `_._12ObjectDescDb` | destructor (clears `gObjectDescDb`) | tu_86D20 | matching (as `_._12ObjectDescDb`, aliased) | `_._12ObjectDescDb` |
| `__12ObjectDescDb` | constructor (sets `gObjectDescDb`) | tu_86D20 | matching | |

## Reported to the coordinator
- Renames: `_._12ObjectDescDb -> _._12ObjectDescDb` (auto; the destructor), then drop the alias.
- `gObjectDescDb` (`src/seg2/tu_CA860.h`, `void*`) is an `ObjectDescDb*`; callers cast meanwhile
  (tu_BCAA0, tu_E3450, tu_C2F00).
- `find__12ObjectDescDbPCc` is now a method (`ObjectDescDb::find__12ObjectDescDbPCc`); the free declaration in
  `tu_BCFA0.h` is gone (the two can't coexist in one TU: cc1pln64 sees one assembler name) and
  tu_E3450's two calls follow.
- New header `src/seg2/tu_8E850.h` (L's TU): `Ocb_Read(const char* name, s32 arg)`.
