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
bodies `getRecordId`..`func_800FAA60` in reverse order of declaration (five of them virtual:
slots 25, 36, 37, 41, 42). Evidence: the literals of showDebugSphereAt__10GameObjectP5Vec3ff/F9FCC/F9FEC come after the
vtable; unhide__10GameObject inlines restore__10GameObject and vfunc38 inlines disappear__10GameObject (both later in the
ROM, so defined earlier); the 0-caller accessors are inlined everywhere else. This layout was
built and compared (`build/scratch`-style experiment): every function matched except vfunc22
and checkCoin__10GameObject (tier 1 each), which a deferred body cannot park.

So the file is written in ROM order without `#pragma implementation` (the header keeps
`#pragma interface`): the vtable and the in-class bodies stay asm stubs, the inlining the ROM
has is reproduced with `static inline` helpers (activate/deactivate/putBack, playHitSounds,
setSphereScale). Once vfunc22 and checkCoin__10GameObject match, switch to the original layout: add
`#pragma implementation "game_object.h"`, write func_800F96A4..func_800FA6E0 `inline` in
reverse ROM order, drop the vtable/accessor stubs and the `.set` aliases. "" and "SCRYU" then
come out where vfunc22/vfunc43 are parsed: their definitions sat between crash__10GameObjectP10GameObject and
showDebugBox__10GameObjectG5Vec3fN31 in the original source.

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
| `_vt.10GameObject` | vtable | | stub |
| `showDebugSphereAt__10GameObjectP5Vec3ff`..`__10GameObject` | the rest (see the header comments) | | matching but vfunc22 (`openSounds__10GameObject`, tier 1), `checkCoin__10GameObject` (tier 1), the destructor `_._10GameObject` (matches, needs its name) |
| `getRecordId`..`func_800FAA60` | the header's in-class accessors (flags bits, array getters) | inlined | asm (C in the header) |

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
