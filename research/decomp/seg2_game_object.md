# src/seg2/game_object — GameObject, the game-object base

## Summary
- Purpose: `GameObject` (vtable `_vt.10GameObject`, constructor `__10GameObject`, size 0xD4), the
  class nearly all of seg2 works with: a world entity (`DispatchEntity` → `MessageEntity` →
  `GolWorldEntity`, vptr at 0x30) that shows a world object (`obj`, `WorldObject`) made from an
  object description (`desc`, `ObjectDesc`), with effects (`effects`, `Effect` list),
  collision spheres (`spheres`, `Region`), named data blocks (`blobs`, `GroupDef`),
  items (`items`, `Path`), int values, a copy of its record's properties block, children
  that follow it (`children`/`parent`), the next instance of its description (`next`), flags (`GAMEOBJ_*`) and a sound handle (`sounds`,
  `SfxHandle`). The object list's records (`ObjectRecord`, object_record) build them
  (`initFromRecord__10GameObjectP12ObjectRecord`). Every game-object class (scripted_object, tu_C2E50, player, collectable.., seg3)
  derives from it: 35 new virtuals (slots 22-56).
- Strings: "GIcoin" (the coin an object drops once per level, `dropCoin__10GameObject`), "GBOX"/"GSPH"
  (debug bounding box and sphere objects, `showDebugBox__10GameObjectG5Vec3fN31`/`showDebugSphere__10GameObject`/`showDebugSphereAt__10GameObjectP5Vec3ff`),
  "BOSS" (`isBoss__10GameObject`: description name contains BOSS), "SCRYU" (compared and ignored in
  vfunc43: debug leftover).
- Sound ids: vfunc44/48/50/52 take the game's ids (0xA1-based) and call vfunc43/47/49/51 with
  `id - 0xA1` (the bank's ids). 0xA1/0xA2/0xD0/0xD1/0xDC are the hit sounds (vfunc53/54).
- Data owned: `.rodata` only: the literals, `D_800B8B84`/`D_800B8B88` (stubs: the ROM has them
  ahead of the function literals, see below), the vtable `_vt.10GameObject` (stub).
- Types: `include/types/game_object.h` (new). Stand-ins for other workers' classes this one
  embeds or calls: `collision_grid_link.h` (E, collision_grid_link), `path.h` (E, path),
  `collision_manager.h` (E, collision_manager, gCollisionManager's class), `collision_grid.h` (G, collision_grid).
- Versions: identical code.

## Structure (emission order)
The ROM's TU is `#pragma implementation` of a `#pragma interface` header: ordinary functions
`release__10GameObject`..`setVertexColors__10GameObjectP9ColorRGBAUl`, then the vtable, then out-of-class `inline` bodies
`showDebugSphereAt__10GameObjectP5Vec3ff`..`__10GameObject` in reverse order of definition, then the header's in-class
bodies `getRecordId__10GameObject`..`init__10GameObject` in reverse order of declaration (five of them virtual:
slots 25, 36, 37, 41, 42). Evidence: the literals of showDebugSphereAt__10GameObjectP5Vec3ff/F9FCC/F9FEC come after the
vtable; unhide__10GameObject inlines restore__10GameObject and vfunc38 inlines disappear__10GameObject (both later in the
ROM, so defined earlier); the 0-caller accessors are inlined everywhere else. This layout was
built and compared (`build/scratch`-style experiment): every function matched except vfunc22
and checkCoin__10GameObject (tier 1 each), which a deferred body cannot park.

Pass 8: that layout is now the source. `game_object.cpp` holds `#pragma implementation
"game_object.h"`; the out-of-class inline members are defined in two runs in reverse ROM order
(`__10GameObject`..`allocValues__10GameObjectUc`, then `openSounds`, `closeSounds`, `playBankSound` after
`dropCoin__10GameObject`, whose "" and "SCRYU" literals land there; `playSound`..`showDebugSphereAt` after
`setVertexColors`), so unhide/restore/remove inline restore/appear/disappear as in the ROM.
`openSounds` matched with a pointer local made after the first copy (`char* n = name; if (*n ==
'\0') ...`: the address is computed before the test, the branch's delay slot takes it);
`checkCoin` with `if (sub->testLevelFlag(index) || sub->unk20 != 0) given = TRUE;` after the
`findId` call (one store of TRUE: `given` loses `$s0` to `sub`).
The header's accessors are declared in the class and defined `inline` after it in declaration
order (emitted last, in reverse order of definition, as the ROM has them): that lets the five
inline virtuals (`init`, `nextAnim`, `prevAnim`, `freeze`, `unfreeze`) and the three tail
placeholders carry asm labels with their atlas names, which in-class bodies can't. Once the
renames below are made the bodies can go back in-class (same order, reversed declaration).
The vtable, `D_800B8B84`/`D_800B8B88` (literals now) and the `.set` aliases are gone.

## Functions (ROM order)
| Function | What | Callers | Status |
|---|---|---|---|
| `release__10GameObject` | vfunc24: releases effects, children, world object, arrays, sounds | scripted_object | matching |
| `testCollision__10GameObjectP10GameObjectPfP5Vec3fT3` | collision with another object (never parent/child/sibling; world objects, else entities; depth test unless GAMEOBJ_NO_Z) | B4920, C2F00, CFE20 | NON_MATCHING tier 2 |
| `followParent__10GameObjectP10GameObject` | places a child in its parent's frame | vfunc31/32, BD780 | matching |
| `shoot__10GameObjectP5Vec3fT1PCc` | vfunc35: makes a named object of the list and attaches it | | NON_MATCHING tier 3 |
| `dropCoin__10GameObject` | drops the coin ("GIcoin") once | | matching |
| `initFromRecord__10GameObjectP12ObjectRecord` | builds the object from an object-list record | A2C70, BA380 | matching |
| `allocPaths__10GameObjectUc` | makes `count` items (on heap gSeg3HeapId if set) | BA380 | matching |
| `crash__10GameObjectP10GameObject` | vfunc54: hit sounds | CA860 | matching |
| `showDebugBox__10GameObjectG5Vec3fN31` | debug box "GBOX" | F8CD4 | NON_MATCHING tier 3 |
| `showDebugBoxes__10GameObject` | debug boxes of the object (BBB per skeleton node) | CA860 | NON_MATCHING tier 3 |
| `showDebugSphere__10GameObject` | debug sphere "GSPH" around the object | | matching |
| `setBrightness__10GameObjectl` | scales the model's vertex colours | BA380, CA860 | matching |
| `isBoss__10GameObject` | name contains "BOSS" | sfx_voice (voices fade) | matching |
| `hasSound__10GameObjectl`..`setVertexColors__10GameObjectP9ColorRGBAUl` | sound queries, value/blob/sphere/item getters, vfunc40/55/56, vertex colours | | matching |
| `_vt.10GameObject` | vtable | | compiled |
| `showDebugSphereAt__10GameObjectP5Vec3ff`..`__10GameObject` | the rest (see the header comments) | | matching (pass 8: `openSounds__10GameObject`, `checkCoin__10GameObject` too) |
| `getRecordId__10GameObject`..`init__10GameObject` | the header's accessors (flags bits, array getters) and five inline virtuals | inlined | matching (pass 8) |

## Reported to the coordinator
- Renames: `__10GameObject __10GameObject`, `_._10GameObject _._10GameObject`,
  `_vt.10GameObject _vt.10GameObject` (auto; class name `GameObject`). The in-class bodies
  would get `func_800FAxxx__12Unk_800B8BC8` (the five virtuals `vfuncNN__12Unk_800B8BC8`).
- Stand-ins for this class elsewhere: `Player_Base` (game.h, 54 pure virtuals: the same
  slots), `Effect_Owner`, `SfxVoice_Owner` (sfx.h), `Region_Parent`,
  `Unk_800F252C`: all are Unk_800B8BC8.
- `ObjectDesc` fields used here: 0x10 char[8] sound bank name, 0x70 s32 (vfunc29),
  0x84 s32 (keeps an object listed), 0x9C u16 score, flags bits 0, 1, 13.
- `EffectRecord` 0x14 is a name (char[]).
- Pass 8 renames (the compiler's names for what this TU now emits; atlas rows are still the
  pass-7 plain names): the 42 accessors `getRecordId__10GameObject -> getRecordId__10GameObject`, ...,
  `getParent__10GameObject -> getParent__10GameObject` (list: `research/decomp/seg2_game_object_renames.tsv`);
  the five labelled virtuals `init__10GameObject -> init__10GameObject`, `nextAnim__10GameObject ->
  nextAnim__10GameObject`, `prevAnim__10GameObject -> prevAnim__10GameObject`, `freeze__10GameObjectlf ->
  freeze__10GameObjectlf`, `unfreeze__10GameObject -> unfreeze__10GameObject` (method_rename then drops the
  labels). Identifiers worth renaming with them: `GameObject_IsActive__10GameObject` -> `isActive`,
  `GameObject_GetNext__10GameObject`/`GameObject_SetNext__10GameObjectP10GameObject` -> `getNext`/`setNext`.
