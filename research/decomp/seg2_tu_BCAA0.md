# src/seg2/tu_BCAA0 — object database files and object descriptions

## Summary
- Purpose: the members of two classes. `Unk_800C6CA0` (an `.ODB` file: name, byte table,
  records; read by tu_8F080, loaded by tu_BA380): name, table, records, release, constructor.
  `Unk_800C79C0` (an object description, an entry of the database `Unk_800F537C`, tu_BCFA0):
  the list of round objects made from it (`head`/`tail`/`cur`, linked through
  `Unk_800B8BC8::next`), its arrays, its names, its constructor and destructor.
- Strings: none of its own. `.rodata` `D_800B8770` is linker junk (object names `goPapr`,
  `goAwn`, ... of the TU before), kept as `INCLUDE_RODATA`.
- Types: `Unk_800C79C0` filled in (`include/types/unk_800C87D8.h`, 0xBC bytes, from the
  constructor `func_800F4AF0`); `Unk_800C6CA0` gets `count` (0x10) and its members
  (`include/types/unk_800C6CA0.h`); `Unk_800EB46C` (tu_B3770's) gets its constructor
  (`__12Unk_800EB46C`, 8 bytes), `func_800EB3D8` and its destructor declared.
- The tail (`func_800F4AC4` empty, the deleting destructor `_._12Unk_800C79C0`, the constructor
  `func_800F4AF0`) looks like a `#pragma implementation` inline tail (reverse definition order).
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800F46C0` | `Unk_800C6CA0`: copy the name | tu_BA380 | matching | |
| `func_800F46DC` | make the byte table | tu_8F080 | matching | |
| `func_800F4710` | allocate `count` records | tu_8F080 | matching | |
| `func_800F474C` | release table and records | tu_BA380 | NON_MATCHING tier 1: needs `_._12Unk_800EB46C` | |
| `func_800F47B4` | `Unk_800C6CA0` constructor | tu_BA380 | matching | |
| `func_800F47CC` | mark the description and, recursively, its parts | tu_8BA90, tu_90C10 | matching | |
| `func_800F4854` | next object of the list, in turn | tu_C2F00, tu_CA860 | matching | |
| `func_800F4880` | unlink an object | tu_A2C70, tu_BA380 | matching | |
| `func_800F48CC` | append an object | tu_A2C70, tu_BA380 | matching | |
| `func_800F491C` | allocate `unk18` | none | matching | |
| `func_800F4954` | allocate the part names (0x30 each) | none | matching | |
| `func_800F49BC`/`49D8`/`49F4` | copy strings into `unk9E`/`unk10`/`unk8` | tu_8E850 | matching | |
| `func_800F4A10` | set the name; empty resource names take it | tu_8E850 | NON_MATCHING tier 2: loop shape | |
| `func_800F4A8C` | free `unk18` | tu_BCFA0 | matching | |
| `func_800F4AC4` | empty | tu_BCFA0 | matching | |
| `_._12Unk_800C79C0` | `Unk_800C79C0` deleting destructor | tu_BCFA0 | matching (as `_._12Unk_800C79C0`, aliased) | `_._12Unk_800C79C0` |
| `func_800F4AF0` | `Unk_800C79C0` constructor | tu_BCFA0 | NON_MATCHING tier 2: the names[] loop | |

## Open questions
- `Unk_800C79C0`'s fields between 0x5C and 0x94 (only the constructor writes most of them here).

## Reported to the coordinator
- Renames: `_._12Unk_800C79C0 -> _._12Unk_800C79C0` (auto; the destructor), then drop the alias.
- `Unk_800C6CA0` and `Unk_800C79C0` are this TU's classes (`Unk_800C6CA0`'s constructor is
  `func_800F47B4`, so its anchor name would be `Unk_800F47B4`; kept for now).
