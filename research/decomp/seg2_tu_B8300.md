# src/seg2/tu_B8300 — object-list records, object groups, named data blocks

## Summary
- Purpose: the data the object list keeps per object and the groups other code walks:
  - `Unk_800F1B78` (constructor `__12Unk_800F1B78`, 0x90 bytes): a record of the object list, what a
    game object (`Unk_800B8BC8`, tu_BFF50) is made from (`Unk_800B8BC8::func_800F8484`):
    description and variant, place (pos/dir/up), flags, item/sphere/data-block/value arrays and a
    properties block of a type-dependent size (`func_800F0EBC`, types 1-7,
    `include/types/unk_800F1B78_props.h`). Once its object exists (`instanced`), the arrays,
    counts and place are the object's (`func_800F12F0`.., `func_800F13B0`.., `func_800F1640`..).
  - `Unk_800F097C` (0x14): a named data block (name, size, bytes, group number).
  - `Unk_800F0CF8` (0x10): a group of game objects: objects named one by one plus every
    instance of some descriptions (indices into the object database `D_80128710`; each
    description counts its instances at 0x95 and lists them from 0xA8 through
    `Unk_800B8BC8::next`). `func_800EFF20` builds the groups from data blocks (a block without
    data names a description, one with data lists instance numbers), `func_800F0B7C` frees them.
  - `Unk_800F0B74` (0x1C): walks a group (`func_800F0A64` starts, `func_800F0708` next,
    `func_800F0994` next still in the world, `func_800F05E4` by index). The group's
    `func_800F01B0` (any object inside a sphere), `func_800F02FC` (tu_C2F00's func_800FB8D0 on
    each record-made object), `func_800F0458` (sends a dispatcher message, Unk_800CB950, to
    each), `func_800F09E0` (membership).
- Strings: "NULL" (an unset name in a properties block).
- Data owned: `.rodata` "NULL", the properties-type jump table, 1.0; the linker's junk after it
  is `pad/seg2_800B8698`.
- Types: `unk_800F1B78.h`, `unk_800F1B78_props.h`, `unk_800F097C.h`, `unk_800F0CF8.h`,
  `unk_800F0B74.h` (all new). The group's and the iterator's constructors and destructors are
  in-class (the ROM inlines them where groups are made, freed and walked); their out-of-line
  copies `__12Unk_800F0CF8`/`_._12Unk_800F0CF8`/`__12Unk_800F0B74`/`_._12Unk_800F0B74` stay asm (the ROM
  emits them in place, which in-class bodies never are without `#pragma implementation`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800EFF20` | builds the groups from data blocks | NON_MATCHING tier 3 |
| `func_800F01B0`, `func_800F02FC`, `func_800F0458` | group: sphere test, func_800FB8D0, message | matching |
| `func_800F05E4` | iterator: object by index | NON_MATCHING tier 3 |
| `func_800F0708` | iterator: next | NON_MATCHING tier 2 |
| `func_800F0850`..`func_800F0920` | data block: allocate, name, copy, release | matching |
| `_._12Unk_800F097C` | data block destructor | NON_MATCHING tier 1 (needs `_._12Unk_800F097C`) |
| `__12Unk_800F097C` | data block constructor | matching (label) |
| `func_800F0994`, `func_800F09E0`, `func_800F0A64` | iterator next-in-world, group membership, iterator start | matching |
| `_._12Unk_800F0B74`, `__12Unk_800F0B74` | iterator destructor/constructor (in-class) | asm |
| `func_800F0B7C`, `func_800F0C34`, `func_800F0C80` | groups free, group release, group init | matching |
| `_._12Unk_800F0CF8`, `__12Unk_800F0CF8` | group destructor/constructor (in-class) | asm |
| `func_800F0D10` | record: frees its arrays and properties | matching |
| `func_800F0EBC` | record: new properties block of a type | NON_MATCHING tier 3 |
| `func_800F12F0`..`func_800F1B40` | record accessors | matching |
| `_._12Unk_800F1B78` | record destructor | NON_MATCHING tier 1 (needs `_._12Unk_800F1B78`) |
| `__12Unk_800F1B78` | record constructor | matching (label) |

## Reported to the coordinator
- Renames (auto): `__12Unk_800F097C __12Unk_800F097C`, `_._12Unk_800F097C _._12Unk_800F097C`,
  `__12Unk_800F1B78 __12Unk_800F1B78`, `_._12Unk_800F1B78 _._12Unk_800F1B78`; the in-class ones
  `__12Unk_800F0CF8 __12Unk_800F0CF8`, `_._12Unk_800F0CF8 _._12Unk_800F0CF8`,
  `__12Unk_800F0B74 __12Unk_800F0B74`, `_._12Unk_800F0B74 _._12Unk_800F0B74`.
- `Unk_800CEAC0` (tu_BA380's parameter type of func_800F252C) reads the same fields as
  `Unk_800F1B78` (desc at 0x4, variant at 0x8, unk9): probably the same class.
- `Unk_800C79C0` fields used here: 0x64 s32 (kind; 2 tested), 0x95 u8 instance count,
  0xA8 first instance (`Unk_800B8BC8*`), 0xB4 s32 database index.
