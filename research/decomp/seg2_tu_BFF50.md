# src/seg2/tu_BFF50 — Unk_800B8BC8, the game-object base

## Summary
- Purpose: `Unk_800B8BC8` (vtable `_vt.12Unk_800B8BC8`, constructor `__12Unk_800B8BC8`, size 0xD4), the
  class nearly all of seg2 works with: a world entity (`Unk_800B4700` → `Unk_800B4A50` →
  `GolWorldEntity`, vptr at 0x30) that shows a world object (`obj`, `Unk_800BC580`) made from an
  object description (`desc`, `Unk_800C79C0`), with effects (`effects`, `Unk_800BC6D0` list),
  collision spheres (`spheres`, `Unk_80113994`), named data blocks (`blobs`, `Unk_800F097C`),
  items (`items`, `Unk_80113180`), int values, a copy of its record's properties block, children
  that follow it (`children`/`parent`), the next instance of its description (`next`), flags (`GAMEOBJ_*`) and a sound handle (`sounds`,
  `Unk_8004D5DC`). The object list's records (`Unk_800F1B78`, tu_B8300) build them
  (`func_800F8484`). Every game-object class (tu_C2F00, tu_C2E50, tu_CA860, tu_CFE20.., seg3)
  derives from it: 35 new virtuals (slots 22-56).
- Strings: "GIcoin" (the coin an object drops once per level, `func_800F839C`), "GBOX"/"GSPH"
  (debug bounding box and sphere objects, `func_800F89F8`/`func_800F91A0`/`func_800F96A4`),
  "BOSS" (`func_800F9458`: description name contains BOSS), "SCRYU" (compared and ignored in
  vfunc43: debug leftover).
- Sound ids: vfunc44/48/50/52 take the game's ids (0xA1-based) and call vfunc43/47/49/51 with
  `id - 0xA1` (the bank's ids). 0xA1/0xA2/0xD0/0xD1/0xDC are the hit sounds (vfunc53/54).
- Data owned: `.rodata` only: the literals, `D_800B8B84`/`D_800B8B88` (stubs: the ROM has them
  ahead of the function literals, see below), the vtable `_vt.12Unk_800B8BC8` (stub).
- Types: `include/types/unk_800B8BC8.h` (new). Stand-ins for other workers' classes this one
  embeds or calls: `unk_801113AC.h` (E, tu_D9670), `unk_80113180.h` (E, tu_D9920),
  `unk_80111504.h` (E, tu_D9810, D_80129040's class), `unk_800EF238.h` (G, tu_B4920).
- Versions: identical code.

## Structure (emission order)
The ROM's TU is `#pragma implementation` of a `#pragma interface` header: ordinary functions
`func_800F7B70`..`func_800F95D4`, then the vtable, then out-of-class `inline` bodies
`func_800F96A4`..`__12Unk_800B8BC8` in reverse order of definition, then the header's in-class
bodies `func_800FA768`..`func_800FAA60` in reverse order of declaration (five of them virtual:
slots 25, 36, 37, 41, 42). Evidence: the literals of func_800F96A4/F9FCC/F9FEC come after the
vtable; func_800FA41C inlines func_800FA4B8 and vfunc38 inlines func_800FA530 (both later in the
ROM, so defined earlier); the 0-caller accessors are inlined everywhere else. This layout was
built and compared (`build/scratch`-style experiment): every function matched except vfunc22
and func_800F9EEC (tier 1 each), which a deferred body cannot park.

So the file is written in ROM order without `#pragma implementation` (the header keeps
`#pragma interface`): the vtable and the in-class bodies stay asm stubs, the inlining the ROM
has is reproduced with `static inline` helpers (activate/deactivate/putBack, playHitSounds,
setSphereScale). Once vfunc22 and func_800F9EEC match, switch to the original layout: add
`#pragma implementation "unk_800B8BC8.h"`, write func_800F96A4..func_800FA6E0 `inline` in
reverse ROM order, drop the vtable/accessor stubs and the `.set` aliases. "" and "SCRYU" then
come out where vfunc22/vfunc43 are parsed: their definitions sat between func_800F88F8 and
func_800F89F8 in the original source.

## Functions (ROM order)
| Function | What | Callers | Status |
|---|---|---|---|
| `func_800F7B70` | vfunc24: releases effects, children, world object, arrays, sounds | tu_C2F00 | matching |
| `func_800F7DC0` | collision with another object (never parent/child/sibling; world objects, else entities; depth test unless GAMEOBJ_NO_Z) | B4920, C2F00, CFE20 | NON_MATCHING tier 2 |
| `func_800F7F70` | places a child in its parent's frame | vfunc31/32, BD780 | matching |
| `func_800F8064` | vfunc35: makes a named object of the list and attaches it | | NON_MATCHING tier 3 |
| `func_800F839C` | drops the coin ("GIcoin") once | | matching |
| `func_800F8484` | builds the object from an object-list record | A2C70, BA380 | matching |
| `func_800F879C` | makes `count` items (on heap D_801258DC if set) | BA380 | matching |
| `func_800F88F8` | vfunc54: hit sounds | CA860 | matching |
| `func_800F89F8` | debug box "GBOX" | F8CD4 | NON_MATCHING tier 3 |
| `func_800F8CD4` | debug boxes of the object (BBB per skeleton node) | CA860 | NON_MATCHING tier 3 |
| `func_800F91A0` | debug sphere "GSPH" around the object | | matching |
| `func_800F92BC` | scales the model's vertex colours | BA380, CA860 | matching |
| `func_800F9458` | name contains "BOSS" | tu_4C630 (voices fade) | matching |
| `func_800F94B4`..`func_800F95D4` | sound queries, value/blob/sphere/item getters, vfunc40/55/56, vertex colours | | matching |
| `_vt.12Unk_800B8BC8` | vtable | | stub |
| `func_800F96A4`..`__12Unk_800B8BC8` | the rest (see the header comments) | | matching but vfunc22 (`func_800F9BF8`, tier 1), `func_800F9EEC` (tier 1), the destructor `_._12Unk_800B8BC8` (matches, needs its name) |
| `func_800FA768`..`func_800FAA60` | the header's in-class accessors (flags bits, array getters) | inlined | asm (C in the header) |

## Reported to the coordinator
- Renames: `__12Unk_800B8BC8 __12Unk_800B8BC8`, `_._12Unk_800B8BC8 _._12Unk_800B8BC8`,
  `_vt.12Unk_800B8BC8 _vt.12Unk_800B8BC8` (auto; class name `Unk_800B8BC8`). The in-class bodies
  would get `func_800FAxxx__12Unk_800B8BC8` (the five virtuals `vfuncNN__12Unk_800B8BC8`).
- Stand-ins for this class elsewhere: `Unk_800BA688_Base` (game.h, 54 pure virtuals: the same
  slots), `Unk_800BC6D0_Owner`, `Unk_8004C158_Owner` (sfx.h), `Unk_80113994_Parent`,
  `Unk_800F252C`: all are Unk_800B8BC8.
- `Unk_800C79C0` fields used here: 0x10 char[8] sound bank name, 0x70 s32 (vfunc29),
  0x84 s32 (keeps an object listed), 0x9C u16 score, flags bits 0, 1, 13.
- `Unk_8011AFC4` 0x14 is a name (char[]).
