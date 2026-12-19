# src/seg2/object_desc_db — the object description database

## Summary
- Purpose: `ObjectDescDb`, the database of object descriptions (`ObjectDesc`) by name; its
  one instance is `gObjectDescDb` (also `GameSession::unk3C`, "the `.OCB` object definitions").
  Adds descriptions (grown 20 at a time, in the heap `gSeg3HeapId` when set), removes them,
  finds them by name, index or `unk64`, finds the objects made from one, and reads `.OCB`
  files through `Ocb_Read` (ocb_reader), optionally from another directory
  (`gDirectoryStack`, pushed and popped).
- `Str_CopyLower` is a free function: a lower-case copy.
- Built `-O3`: `add` is in place, everything after it the deferred tail (source in reverse). Matches whole.
- `func_800F4D48` is empty but for a 0x18-byte frame: calls that use `this` were compiled out (`if (0)`) with 8 bytes of locals
  or a call with five or six arguments. The body in the source is a stand-in, not a finding.
- Types: `include/types/object_desc_db.h` (new).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `add__12ObjectDescDb` | add a description | game_session, ocb_reader, route_map, text_renderer | matching | |
| `func_800F4D48` | empty | ldb_reader | matching | |
| `remove__12ObjectDescDbP10ObjectDesc` | remove and delete a description | `removeAll__12ObjectDescDb` | matching | |
| `findObject__12ObjectDescDbPCcl` | object of a description with `unk64 == key` | object_record, route | matching | |
| `getObject__12ObjectDescDbPCcl` | `n`th object of a description | route_map | matching | |
| `getKind__12ObjectDescDbPCc` | `kind` of a description | none | matching | |
| `contains__12ObjectDescDbPCc` | is there a description `name` | object_record | matching | |
| `indexOf__12ObjectDescDbPCc` | index of a description | object_record | matching | |
| `getNth__12ObjectDescDbl` | `n`th description (from 0) | none | matching | |
| `getAt__12ObjectDescDbl` | description at an index | object_record | matching | |
| `find__12ObjectDescDbPCc` | description by name (the last if none) | many | matching | |
| `findByClass__12ObjectDescDbl` | description by `unk64` | game_session | matching | |
| `Str_CopyLower` | lower-case copy | none | matching | |
| `removeAll__12ObjectDescDb` | remove all | game_session | matching | |
| `load__12ObjectDescDbPCcl` | read an `.OCB` | game_session | matching | |
| `loadFromDir__12ObjectDescDbPCcT1l` | read an `.OCB` from a directory | game_session | matching | |
| `_._12ObjectDescDb` | destructor (clears `gObjectDescDb`) | game_session | matching (as `_._12ObjectDescDb`, aliased) | `_._12ObjectDescDb` |
| `__12ObjectDescDb` | constructor (sets `gObjectDescDb`) | game_session | matching | |

## Reported to the coordinator
- Renames: `_._12ObjectDescDb -> _._12ObjectDescDb` (auto; the destructor), then drop the alias.
- `gObjectDescDb` (`src/seg2/player.h`, `void*`) is an `ObjectDescDb*`; callers cast meanwhile
  (object_desc, effect_database, scripted_object).
- `find__12ObjectDescDbPCc` is now a method (`ObjectDescDb::find__12ObjectDescDbPCc`); the free declaration in
  `object_desc_db.h` is gone (the two can't coexist in one TU: cc1pln64 sees one assembler name) and
  effect_database's two calls follow.
- New header `src/seg2/ocb_reader.h` (L's TU): `Ocb_Read(const char* name, s32 arg)`.
