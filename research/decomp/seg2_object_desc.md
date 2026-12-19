# src/seg2/object_desc — object database files and object descriptions

## Summary
- Purpose: the members of two classes. `OdbFile` (an `.ODB` file: name, byte table,
  records; read by odb_reader, loaded by game_object_manager): name, table, records, release, constructor.
  `ObjectDesc` (an object description, an entry of the database `ObjectDescDb`, object_desc_db):
  the list of round objects made from it (`head`/`tail`/`cur`, linked through
  `GameObject::next`), its arrays, its names, its constructor and destructor.
- Strings: none of its own. `.rodata` `D_800B8770` is 44 object names (`goPapr`, `goAwn`, ...) no code refers to: the
  literals of an unused inline function (0x160 bytes, more than padding; they start 16-aligned and end mid-word).
- Types: `ObjectDesc` filled in (`include/types/track_obj.h`, 0xBC bytes, from the
  constructor `__10ObjectDesc`); `OdbFile` gets `count` (0x10) and its members
  (`include/types/odb_file.h`); `TokenList` (token_list's) gets its constructor
  (`__9TokenList`, 8 bytes), `clear__9TokenList` and its destructor declared.
- Built `-O3`: every function is in the deferred tail, the source in the reverse of the ROM order, `ObjectDesc`'s
  constructor first. Matches whole.
- `ObjectDesc::names` is an array of three `ObjectDesc_Names` (a variant's two part names) whose constructor clears
  both, the down-counting outer loop being the compiler's array construction. The constructor's fields are member
  initialisers: 45 assignments would be over `-O3`'s limit on insns created and keep it in place.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `setName__7OdbFilePCc` | `OdbFile`: copy the name | game_object_manager | matching | |
| `allocTable__7OdbFile` | make the byte table | odb_reader | matching | |
| `allocRecords__7OdbFileUl` | allocate `count` records | odb_reader | matching | |
| `release__7OdbFile` | release table and records | game_object_manager | matching | |
| `__7OdbFile` | `OdbFile` constructor | game_object_manager | matching | |
| `mark__10ObjectDesc` | mark the description and, recursively, its parts | ldb_reader, track_obj_manager | matching | |
| `nextObject__10ObjectDesc` | next object of the list, in turn | scripted_object, player | matching | |
| `removeObject__10ObjectDescP10GameObject` | unlink an object | ui_manager, game_object_manager | matching | |
| `addObject__10ObjectDescP10GameObject` | append an object | ui_manager, game_object_manager | matching | |
| `func_800F491C` | allocate `unk18` | none | matching | |
| `allocParts__10ObjectDescl` | allocate the part names (0x30 each) | none | matching | |
| `setSpawnName__10ObjectDescPCc`/`49D8`/`49F4` | copy strings into `unk9E`/`unk10`/`unk8` | ocb_reader | matching | |
| `setName__10ObjectDescPCc` | set the name; empty resource names take it | ocb_reader | matching | |
| `release__10ObjectDesc` | free `unk18` | object_desc_db | matching | |
| `init__10ObjectDesc` | empty | object_desc_db | matching | |
| `_._10ObjectDesc` | `ObjectDesc` deleting destructor | object_desc_db | matching (as `_._10ObjectDesc`, aliased) | `_._10ObjectDesc` |
| `__10ObjectDesc` | `ObjectDesc` constructor | object_desc_db | matching | |

## Open questions
- `ObjectDesc`'s fields between 0x5C and 0x94 (only the constructor writes most of them here).

## Reported to the coordinator
- Renames: `_._10ObjectDesc -> _._10ObjectDesc` (auto; the destructor), then drop the alias.
- `OdbFile` and `ObjectDesc` are this TU's classes (`OdbFile`'s constructor is
  `__7OdbFile`, so its anchor name would be `Unk_800F47B4`; kept for now).
