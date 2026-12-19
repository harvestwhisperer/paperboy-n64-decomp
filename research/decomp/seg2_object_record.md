# src/seg2/object_record — object-list records (and what was cut to object_group)

## Pass 14: two `-O3` TUs, both whole
- The TU was two: `src/seg2/object_group` (`ObjectGroup_BuildAll`..`__11ObjectGroup`) and `src/seg2/object_record`
  (`freeArrays__12ObjectRecord`..`__12ObjectRecord`). Each stands in `-O3` order: its large functions first, then its small ones reversed.
  One TU would have `freeArrays` and `makeProps` before the groups' tail. The cut is at a 16-byte boundary and has no pad.
- `object_group`'s source order: the group, the iterator's constructor, destructor and `start`, `ObjectGroup_BuildAll` and the group's
  methods, `getAt`, `nextInWorld`, `next`, then `GroupDef`. It has no `.rodata`.
- `getAt`: `descIndex++` comes before `base += count` (else the sum of the loop's test is reused); the description's count is read
  through an inline getter (the function counts two instructions too few otherwise).
- `ObjectRecord`'s constructor is in the tail because its first fields are member initialisers: as assignments the statements' line
  notes put it over the limit on insns ever created (241, limit 216).
- `findObject__12ObjectDescDbPCcl` takes an `s32` (callers pass a word or an `lbu`) and compares its low byte, signed: declared with
  an asm label until it is renamed `findObject__12ObjectDescDbPCcl`.

The sections below are older; their statuses no longer hold (everything matches).


## Summary
- Purpose: the data the object list keeps per object and the groups other code walks:
  - `ObjectRecord` (constructor `__12ObjectRecord`, 0x90 bytes): a record of the object list, what a
    game object (`GameObject`, game_object) is made from (`GameObject::initFromRecord__10GameObjectP12ObjectRecord`):
    description and variant, place (pos/dir/up), flags, item/sphere/data-block/value arrays and a
    properties block of a type-dependent size (`makeProps__12ObjectRecordl`, types 1-7,
    `include/types/object_record_props.h`). Once its object exists (`instanced`), the arrays,
    counts and place are the object's (`getValues__12ObjectRecord`.., `setPos__12ObjectRecordP5Vec3f`.., `getValueCount__12ObjectRecord`..).
  - `GroupDef` (0x14): a named data block (name, size, bytes, group number).
  - `ObjectGroup` (0x10): a group of game objects: objects named one by one plus every
    instance of some descriptions (indices into the object database `gObjectDescDb`; each
    description counts its instances at 0x95 and lists them from 0xA8 through
    `GameObject::next`). `ObjectGroup_BuildAll` builds the groups from data blocks (a block without
    data names a description, one with data lists instance numbers), `ObjectGroup_FreeAll` frees them.
  - `ObjectGroupIter` (0x1C): walks a group (`start__15ObjectGroupIterP11ObjectGroup` starts, `next__15ObjectGroupIter` next,
    `nextInWorld__15ObjectGroupIter` next still in the world, `getAt__15ObjectGroupIterUl` by index). The group's
    `anyInSphere__11ObjectGroupP6Region` (any object inside a sphere), `runScriptKey__11ObjectGrouplP10GameObject` (scripted_object's handleEvent__14ScriptedObjectl on
    each record-made object), `sendMessage__11ObjectGroupG15DispatchMessageP10GameObject` (sends a dispatcher message, DispatchMessage, to
    each), `contains__11ObjectGroupP10GameObject` (membership).
- Strings: "NULL" (an unset name in a properties block).
- Data owned: `.rodata` "NULL", the properties-type jump table, 1.0; the linker's junk after it
  is `pad/seg2_800B8698`.
- Types: `object_record.h`, `object_record_props.h`, `group_def.h`, `object_group.h`,
  `object_group_iter.h` (all new). The group's and the iterator's constructors and destructors are
  in-class (the ROM inlines them where groups are made, freed and walked); their out-of-line
  copies `__11ObjectGroup`/`_._11ObjectGroup`/`__15ObjectGroupIter`/`_._15ObjectGroupIter` stay asm (the ROM
  emits them in place, which in-class bodies never are without `#pragma implementation`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `ObjectGroup_BuildAll` | builds the groups from data blocks | NON_MATCHING tier 3 |
| `anyInSphere__11ObjectGroupP6Region`, `runScriptKey__11ObjectGrouplP10GameObject`, `sendMessage__11ObjectGroupG15DispatchMessageP10GameObject` | group: sphere test, handleEvent__14ScriptedObjectl, message | matching |
| `getAt__15ObjectGroupIterUl` | iterator: object by index | NON_MATCHING tier 3 |
| `next__15ObjectGroupIter` | iterator: next | NON_MATCHING tier 2 |
| `alloc__8GroupDefUl`..`freeData__8GroupDef` | data block: allocate, name, copy, release | matching |
| `_._8GroupDef` | data block destructor | NON_MATCHING tier 1 (needs `_._8GroupDef`) |
| `__8GroupDef` | data block constructor | matching (label) |
| `nextInWorld__15ObjectGroupIter`, `contains__11ObjectGroupP10GameObject`, `start__15ObjectGroupIterP11ObjectGroup` | iterator next-in-world, group membership, iterator start | matching |
| `_._15ObjectGroupIter`, `__15ObjectGroupIter` | iterator destructor/constructor (empty; other TUs call them) | NON_MATCHING tier 2 (see below) |
| `ObjectGroup_FreeAll`, `release__11ObjectGroup`, `setup__11ObjectGroupUlUl` | groups free, group release, group init | matching |
| `_._11ObjectGroup`, `__11ObjectGroup` | group destructor/constructor (in-class) | NON_MATCHING tier 2 (see below) |
| `freeArrays__12ObjectRecord` | record: frees its arrays and properties | matching |
| `makeProps__12ObjectRecordl` | record: new properties block of a type | NON_MATCHING tier 3 |
| `getValues__12ObjectRecord`..`isCommandItem__12ObjectRecord` | record accessors | matching |
| `_._12ObjectRecord` | record destructor | NON_MATCHING tier 1 (needs `_._12ObjectRecord`) |
| `__12ObjectRecord` | record constructor | matching (label) |

## Reported to the coordinator
- Renames (auto): `__8GroupDef __8GroupDef`, `_._8GroupDef _._8GroupDef`,
  `__12ObjectRecord __12ObjectRecord`, `_._12ObjectRecord _._12ObjectRecord`; the in-class ones
  `__11ObjectGroup __11ObjectGroup`, `_._11ObjectGroup _._11ObjectGroup`,
  `__15ObjectGroupIter __15ObjectGroupIter`, `_._15ObjectGroupIter _._15ObjectGroupIter`.
- `Unk_800CEAC0` (game_object_manager's parameter type of makeObject__17GameObjectManagerP12ObjectRecordl) reads the same fields as
  `ObjectRecord` (desc at 0x4, variant at 0x8, unk9): probably the same class.
- `ObjectDesc` fields used here: 0x64 s32 (kind; 2 tested), 0x95 u8 instance count,
  0xA8 first instance (`GameObject*`), 0xB4 s32 database index.

## Pass 8
- The four out-of-line constructors/destructors stay asm inside `NON_MATCHING` blocks whose C++
  is the inline definitions (the iterator's in this file, the group's in-class): under `-O2` a
  function inlined into this TU's callers is deferred to the end of `.text`, never emitted in
  place. `-O3` does both (a non-inline function defined before its callers is inlined into them
  and still emitted, all such functions at the end in reverse order of definition): the ROM's
  groups `[methods.., destructor, constructor]` per class read as ctor/dtor/methods in source
  order reversed, so this TU may be another `-O3` one (`docs/compiler.md`; untested whole).
