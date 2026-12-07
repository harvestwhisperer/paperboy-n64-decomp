# src/seg2/tu_CA860 — the player (Unk_800BA688)

## Summary
- Purpose: the player's bike-and-rider entity, `Unk_800BA688` (vtable `_vt.12Unk_800BA688`, 60 slots;
  0x554 bytes, built by tu_BA380's `func_800F3B5C`; the instance is `D_80128FD8`). Its chain is
  `Unk_800BA688 : Unk_800B9300` (tu_C2F00) `: Unk_800B8BC8` (tu_BFF50) `: Unk_800B4700`
  (tu_92F70), so the old `Unk_800BA688_Base` (vptr after 0x30 bytes) went. It overrides 16
  slots and adds one (`vfunc60`, the stick from the controls). Contents:
  - the control actions: `Unk_800B5918` (tu_9E530) calls the press/release setters
    (`func_80106268`..`func_8010735C`): each sets a held word (0x14C..0x190), a bit of
    `actions` (0x254) and sends a message (0x63..0x8B) through `func_801068D4` unless the round
    is paused (`func_800CFB3C`); `func_8010335C` reads them all from the held inputs.
  - throwing papers: four throw actions (0x184..0x190) need a target (`Player_noTarget`, the
    words 0x1A0/0x1A4) and no other throw; `vfunc35` (`func_8010359C`) throws a paper object
    ("gopapr", the list at 0x1E0); `func_80104568` picks the target; the throw arrows
    ("GIarrow", `func_80105F30`..`func_80105FE4`, `func_80103200`).
  - tricks: `Unk_800BA688_Tricks` (0x520; also tu_D1840's) counts quarter turns while airborne
    (`func_80102480`) and awards the first trick of the 137-entry table `D_80128740` the counts
    reach (`func_8010269C`): names "NO WAY", "KING%CSPIN", "PSYCHO%CWHIRL", ..., points, a sound;
    `func_80107500` shows "+%d" and "%d" on the HUD. `vfunc26` (`func_80102C30`, the update)
    rates the round's style: "POSER", "OKAY", "DECENT", "BETTER", "ROCK STAR", "GENIUS",
    "FREAK", "MASTER", "CHEAT".
  - crashes: `vfunc54` writes "OW"/"CRASH"/"KAPOW"/"SMACK" in "FXfont2"; earthquakes
    ("FXQUAKE"), bundles ("FXbundle"), power-ups ("FXpowrup"), turbo ("FXturbo"), the shadow
    ("SHAD", `func_80104744`), the target marker ("TAR", `func_8010691C`), pauses
    (`func_80106098`/`func_80106040`), the riding sound by ground kind (`func_80105A24`,
    `func_80105878`), "SCPGIRL" (the girl model, `vfunc22`).
- Strings: the trick names (`.rodata` head, referenced from `.data` `D_80128740`), the rating
  names, "gopapr", "FX*" effect names, "SHAD", "TAR", "GIarrow", "SCPGIRL", "OW", "CRASH",
  "KAPOW", "SMACK", "+%d", "%d".
- Data owned: `.rodata` from `D_800B9CD0` (its real start is `0x800B9CC0`, "NULL": the piece
  boundary with tu_CA7B0 cuts "CHEATER" in two, see below) to `D_800BA884`; the vtable
  `_vt.12Unk_800BA688` (asm). `.data` `D_801286E0`..`D_80129000` (`D_80128740` the trick table,
  `D_80128FD0` its count 137, `D_80128FD4` the riding-sound countdown, `D_80128FD8` the
  player). `.bss` `D_80129620`.
- Types: `Unk_800BA688`, `Unk_800BA688_Tricks`, `Unk_800BA688_Trick`
  (`include/types/unk_800BA688.h`, `#pragma interface`); stand-ins for other owners' classes:
  `Unk_800B8BC8` (tu_BFF50), `Unk_800B9300` (tu_C2F00), `Unk_800EFEBC` (tu_B78F0, the six wheel
  and contact probes at 0x260..0x47C), `Unk_800B4F90` (tu_98F50, the camera).
- Versions: identical.
- Emission (from the `.rodata` order): the original is `#pragma implementation` for the
  player's header: the ordinary functions run to `func_80105CF0`, then the vtable, then the
  inline functions defined in the `.cpp` (`func_80105D48`..`func_80107500`, emitted in reverse
  order of definition: their strings sit among the ordinary functions' literals, their floats
  after the vtable), then the header's in-class accessors (`func_801075A4__19Unk_800BA688_Tricks`..`func_80107A24`).
  Here every function is ordinary, in ROM order, with the vtable as `INCLUDE_RODATA` (the
  header's `#pragma interface` keeps the compiler from emitting it) and the late functions'
  strings as `INCLUDE_RODATA` labels. The ctor stores the vtable through an alias
  `_vt.12Unk_800BA688 = _vt.12Unk_800BA688`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_80102480` | Tricks: add angle changes, count quarter turns | matching |
| `func_8010269C` | Tricks: award the trick | NON_MATCHING tier 2 (loop layout) |
| `func_80102808` | `vfunc28`: round start (paper objects, counts, settings 0x43..0x4A) | NON_MATCHING tier 3 |
| `func_80102C30` | `vfunc26(dt)`: the update (style rating, turbo, stun, aim, camera) | asm |
| `func_80103200` | throw arrows from the throw buttons | matching |
| `func_8010335C` | read the held inputs | matching |
| `__12Unk_800BA688` | constructor | matching |
| `func_8010359C` | `vfunc35`: throw a paper | asm |
| `func_80103B14` | `vfunc59(event)`: the 20 round events (stun, quake, bundles, power-ups, rewards) | asm |
| `func_80104568` | the aimed object | NON_MATCHING tier 3 |
| `func_80104744` | the shadow | NON_MATCHING tier 3 |
| `func_8010499C` | `vfunc58`: kind 0x48 starts a jump | matching |
| `func_80104BA8` | `vfunc27`: physics/animation step | asm |
| `func_8010564C` | `vfunc54`: crash words | NON_MATCHING tier 3 |
| `func_80105878` | riding animation and sound | matching |
| `func_80105A24` | riding sound by ground kind | matching |
| `func_80105AF0` | right the player when upside down | matching |
| `func_80105C24` | `vfunc44`: music for 0xCB/0xCC | matching |
| `func_80105CF0` | `vfunc22`: model name "SCPGIRL" | matching |
| `func_80105D48`..`func_801060F4` | contact, end pause, ramp test, effects, arrows | matching |
| `func_80106110`..`func_80106D84` | speed test, can-throw, anim phase (`func_80106194`, free), action pairs, marker, target filters, stop, quake, stun | matching |
| `func_80106DA0` | pick up a bundle | NON_MATCHING tier 1 (the slot kept in `$a2`) |
| `func_80106EA4`..`func_8010735C` | power-up, single actions | matching |
| `_._12Unk_800BA688` | destructor | NON_MATCHING (matches; needs `_._12Unk_800BA688` and the base's `_._12Unk_800B9300`) |
| `func_80107430`..`func_80107500` | `vfunc24`, `vfunc60`, `vfunc57`, Tricks HUD | matching |
| `func_801075A4__19Unk_800BA688_Tricks`, `__19Unk_800BA688_Tricks` | Tricks reset (inline) and constructor (inline): C in the header | asm (need mangled names) |
| `func_80107604`..`func_80107A24` | accessors (and two statics: `D_80128FD8 != NULL`, `D_80128FD8`) | matching |

## Open questions
- The `.rodata` piece starts at `0x800B9CD0` ("TER", the tail of "CHEATER"); the TU's real
  start is `0x800B9CC0` ("NULL", "WAY", "CHEATER" belong to this TU's trick table, and tu_CA7B0's
  vtable `_vt.12Unk_800B9AE0` ends at `0x800B9CC0`). Moving the cut needs a `D_800B9CC0` row (`tu`
  tu_CA860) and `tools/sect_split.py`; not done (it changes tu_CA7B0's piece).
- `vfunc33`/`vfunc34` take a position and one float (an angle?); `Unk_800BC6D0_Owner` (pass 3)
  declares `vfunc33(Vec3f*, Vec3f*)`.

## Reported to the coordinator
- Renames: `_vt.12Unk_800BA688 -> _vt.12Unk_800BA688`, `__12Unk_800BA688 -> __12Unk_800BA688`,
  `_._12Unk_800BA688 -> _._12Unk_800BA688`, `__19Unk_800BA688_Tricks -> __19Unk_800BA688_Tricks`,
  `func_801075A4__19Unk_800BA688_Tricks -> func_801075A4__19Unk_800BA688_Tricks` (all auto). Suggest the class be
  `Unk_800BA688` (its vtable) before those renames.
- Fields of other owners' structs used through `FIELD()` in drafts: `Unk_80128620` 0x238,
  0x260, 0x264, 0x278, 0x280; `Unk_801274A0` 0x4, 0x18; `D_801274D0` 0x34; `Unk_800E3F40`
  (`D_801282B0`) 0x60; `GameSubContext::unk5DC` -> 0x24; `Unk_800B4F90` 0x2B4, 0x448..0x454;
  `Unk_800D5E54` (`D_80127700`) 0x8 (an `Unk_800B55D8*`).
