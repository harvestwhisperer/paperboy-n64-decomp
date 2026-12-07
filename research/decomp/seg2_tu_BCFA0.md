# src/seg2/tu_BCFA0 — the object description database

## Summary
- Purpose: `Unk_800F537C`, the database of object descriptions (`Unk_800C79C0`) by name; its
  one instance is `D_80128710` (also `Unk_800B1938::unk3C`, "the `.OCB` object definitions").
  Adds descriptions (grown 20 at a time, in the heap `D_801258DC` when set), removes them,
  finds them by name, index or `unk64`, finds the objects made from one, and reads `.OCB`
  files through `func_800C6470` (tu_8E850), optionally from another directory
  (`D_801272F0`, pushed and popped).
- `func_800F5218` is a free function: a recursive lower-case copy.
- Types: `include/types/unk_800F537C.h` (new).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800F4BC0` | add a description | tu_86D20, tu_8E850, tu_A80B0, tu_DBE20 | matching | |
| `func_800F4D48` | empty | tu_8BA90 | NON_MATCHING tier 2: the ROM has a 0x18 frame | |
| `func_800F4D54` | remove and delete a description | `func_800F5254` | matching | |
| `func_800F4DB8` | object of a description with `unk64 == key` | tu_B8300, tu_BE2F0 | matching | |
| `func_800F4E70` | `n`th object of a description | tu_A80B0 | NON_MATCHING tier 2: inner loop shape | |
| `func_800F4F24` | `kind` of a description | none | matching | |
| `func_800F4FB4` | is there a description `name` | tu_B8300 | matching | |
| `func_800F5034` | index of a description | tu_B8300 | matching | |
| `func_800F50B4` | `n`th description (from 0) | none | matching | |
| `func_800F5108` | description at an index | tu_B8300 | matching | |
| `func_800F5120` | description by name (the last if none) | many | matching | |
| `func_800F51C4` | description by `unk64` | tu_86D20 | matching | |
| `func_800F5218` | lower-case copy | none | NON_MATCHING tier 2: tail call not made a jump | |
| `func_800F5254` | remove all | tu_86D20 | matching | |
| `func_800F52D8` | read an `.OCB` | tu_86D20 | matching | |
| `func_800F52F8` | read an `.OCB` from a directory | tu_86D20 | matching | |
| `_._12Unk_800F537C` | destructor (clears `D_80128710`) | tu_86D20 | matching (as `_._12Unk_800F537C`, aliased) | `_._12Unk_800F537C` |
| `func_800F537C` | constructor (sets `D_80128710`) | tu_86D20 | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800F537C -> _._12Unk_800F537C` (auto; the destructor), then drop the alias.
- `D_80128710` (`src/seg2/tu_CA860.h`, `void*`) is an `Unk_800F537C*`; callers cast meanwhile
  (tu_BCAA0, tu_E3450, tu_C2F00).
- `func_800F5120` is now a method (`Unk_800F537C::func_800F5120`); the free declaration in
  `tu_BCFA0.h` is gone (the two can't coexist in one TU: cc1pln64 sees one assembler name) and
  tu_E3450's two calls follow.
- New header `src/seg2/tu_8E850.h` (L's TU): `func_800C6470(const char* name, s32 arg)`.
