# src/seg2/player — the player (Player)

## Summary
- Purpose: the player's bike-and-rider entity, `Player` (vtable `_vt.6Player`, 60 slots;
  0x554 bytes, built by game_object_manager's `makePlayer`; the instance is `gPlayer`). Its chain is
  `Player : ScriptedObject` (scripted_object) `: GameObject` (game_object) `: DispatchEntity`
  (dispatch_entity), so the old `Player_Base` (vptr after 0x30 bytes) went. It overrides 16
  slots and adds one (`vfunc60`, the stick from the controls). Contents:
  - the control actions: `PlayerInput` (player_input) calls the press/release setters
    (`releasePose4__6Player`..`pressAccelerate__6Player`): each sets a held word (0x14C..0x190), a bit of
    `actions` (0x254) and sends a message (0x63..0x8B) through `sendInput__6Playerl` unless the round
    is paused (`isPaused__10RoundClock`); `readInputs__6Player` reads them all from the held inputs.
  - throwing papers: four throw actions (0x184..0x190) need a target (`Player_noTarget`, the
    words 0x1A0/0x1A4) and no other throw; `vfunc35` (`shoot__6PlayerP5Vec3fT1PCc`) throws a paper object
    ("gopapr", the list at 0x1E0); `findAimTarget__6Player` picks the target; the throw arrows
    ("GIarrow", `hideArrow__6Player`..`showArrowLeft__6Player`, `updateArrows__6Player`).
  - tricks: `TrickCounter` (0x520; also driving_motion's) counts quarter turns while airborne
    (`addTurns__12TrickCounterff`) and awards the first trick of the 137-entry table `gTricks` the counts
    reach (`award__12TrickCounter`): names "NO WAY", "KING%CSPIN", "PSYCHO%CWHIRL", ..., points, a sound;
    `func_80107500` shows "+%d" and "%d" on the HUD. `vfunc26` (`advance__6Playerl`, the update)
    rates the round's style: "POSER", "OKAY", "DECENT", "BETTER", "ROCK STAR", "GENIUS",
    "FREAK", "MASTER", "CHEAT".
  - crashes: `vfunc54` writes "OW"/"CRASH"/"KAPOW"/"SMACK" in "FXfont2"; earthquakes
    ("FXQUAKE"), bundles ("FXbundle"), power-ups ("FXpowrup"), turbo ("FXturbo"), the shadow
    ("SHAD", `placeShadow__6Playerl`), the target marker ("TAR", `placeMarker__6Player`), pauses
    (`pause__6Player`/`resume__6Player`), the riding sound by ground kind (`getGroundSound__6Player`,
    `updateRiding__6Player`), "SCPGIRL" (the girl model, `vfunc22`).
- Strings: the trick names (`.rodata` head, referenced from `.data` `gTricks`), the rating
  names, "gopapr", "FX*" effect names, "SHAD", "TAR", "GIarrow", "SCPGIRL", "OW", "CRASH",
  "KAPOW", "SMACK", "+%d", "%d".
- Data owned: `.rodata` from `D_800B9CD0` (its real start is `0x800B9CC0`, "NULL": the piece
  boundary with tu_CA7B0 cuts "CHEATER" in two, see below) to `D_800BA884`; the vtable
  `_vt.6Player` (asm). `.data` `gGameObjectManager`..`D_80129000` (`gTricks` the trick table,
  `gTrickCount` its count 137, `gRidingSoundDelay` the riding-sound countdown, `gPlayer` the
  player). `.bss` `D_80129620`.
- Types: `Player`, `TrickCounter`, `Trick`
  (`include/types/player.h`, `#pragma interface`); stand-ins for other owners' classes:
  `GameObject` (game_object), `ScriptedObject` (scripted_object), `GroundProbe` (world_collision, the six wheel
  and contact probes at 0x260..0x47C), `ChaseCamera` (chase_camera, the camera).
- Versions: identical.
- Emission (from the `.rodata` order): the original is `#pragma implementation` for the
  player's header: the ordinary functions run to `openSounds__6Player`, then the vtable, then the
  inline functions defined in the `.cpp` (`func_80105D48`..`func_80107500`, emitted in reverse
  order of definition: their strings sit among the ordinary functions' literals, their floats
  after the vtable), then the header's in-class accessors (`startJump__12TrickCounter`..`get__6Player`).
  Here every function is ordinary, in ROM order, with the vtable as `INCLUDE_RODATA` (the
  header's `#pragma interface` keeps the compiler from emitting it) and the late functions'
  strings as `INCLUDE_RODATA` labels. The ctor stores the vtable through an alias
  `_vt.6Player = _vt.6Player`.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `addTurns__12TrickCounterff` | Tricks: add angle changes, count quarter turns | matching |
| `award__12TrickCounter` | Tricks: award the trick | NON_MATCHING tier 2 (loop layout) |
| `startObject__6Player` | `vfunc28`: round start (paper objects, counts, settings 0x43..0x4A) | NON_MATCHING tier 3 |
| `advance__6Playerl` | `vfunc26(dt)`: the update: cheat jump/turbo, riding animation speed, music tempo, paper count as the bike's alpha (key 0x37), throw behaviour, style time (animations 0x94..0x9D) scored and rated, ramp smoke, stun and aim timers, the route camera on easy odd levels, throw-button edges | NON_MATCHING tier 3 (pass 8) |
| `updateArrows__6Player` | throw arrows from the throw buttons | matching |
| `readInputs__6Player` | read the held inputs | matching |
| `__6Player` | constructor | matching |
| `shoot__6PlayerP5Vec3fT1PCc` | `vfunc35`: throw a paper object (new from the database, or the player's cached kind 0x1E0 restored), aimed by the throw angle, doubled for long throws, lifted toward the ground ahead | NON_MATCHING tier 2 (pass 8) |
| `custom__6PlayerUc` | `vfunc59(event)`: the 20 round events (0 stop clock + stun, 1 quake, 2 papers, 3 marker, 4/5 0x1BC, 6 end stun, 7 level heading, 8 riding behaviour from the held actions, 9-11 damage, 12 ground effect, 13 crash behaviour, 14 one driving step, 15 face the nearest house, 16 ride, 17 crash, 18 settle on four ground points `D_80128FDC`..`D_80129000`, 19 damage 20) | NON_MATCHING tier 3 (pass 8) |
| `findAimTarget__6Player` | the aimed object | NON_MATCHING tier 3 |
| `placeShadow__6Playerl` | the shadow | NON_MATCHING tier 3 |
| `perform__6PlayerlUc` | `vfunc58`: kind 0x48 starts a jump | matching |
| `render__6Player` | `vfunc27`: draws the player and its markers: arrows ("RRAR") over the nearest house's objects (delivery levels) or toward it (scored levels), the style trick's name/points (`TrickCounter::func_80107500` inlined), the aim marker, the shadow without z-buffer, half-transparent while stunned | NON_MATCHING tier 3 (pass 8) |
| `crash__6PlayerP10GameObject` | `vfunc54`: crash words | NON_MATCHING tier 3 |
| `updateRiding__6Player` | riding animation and sound | matching |
| `getGroundSound__6Player` | riding sound by ground kind | matching |
| `rightIfFlipped__6Player` | right the player when upside down | matching |
| `playSound__6Playerl` | `vfunc44`: music for 0xCB/0xCC | matching |
| `openSounds__6Player` | `vfunc22`: model name "SCPGIRL" | matching |
| `func_80105D48`..`bump__6PlayerP10GameObject` | contact, end pause, ramp test, effects, arrows | matching |
| `isFast__6Player`..`stun__6Playerl` | speed test, can-throw, anim phase (`Model_SwitchAnim`, free), action pairs, marker, target filters, stop, quake, stun | matching |
| `pickUpBundle__6Playerl` | pick up a bundle | NON_MATCHING tier 1 (the slot kept in `$a2`) |
| `takePowerup__6Playerl`..`pressAccelerate__6Player` | power-up, single actions | matching |
| `_._6Player` | destructor | NON_MATCHING (matches; needs `_._6Player` and the base's `_._14ScriptedObject`) |
| `release__6Player`..`func_80107500` | `vfunc24`, `vfunc60`, `vfunc57`, Tricks HUD | matching |
| `startJump__12TrickCounter`, `__12TrickCounter` | Tricks reset (inline) and constructor (inline): C in the header | NON_MATCHING tier 1 (pass 8): both match as free functions declared with the members' linker names (`src/seg2/player.h`), parked because `gen_c --check` does not count those as definitions; the header's bodies themselves can only be emitted here with `#pragma implementation "player.h"`, which also emits the vtable (so every function after `openSounds__6Player` would have to become the inline tail) |
| `func_80107604`..`get__6Player` | accessors (and two statics: `gPlayer != NULL`, `gPlayer`) | matching |

## Open questions
- The `.rodata` piece starts at `0x800B9CD0` ("TER", the tail of "CHEATER"); the TU's real
  start is `0x800B9CC0` ("NULL", "WAY", "CHEATER" belong to this TU's trick table, and tu_CA7B0's
  vtable `_vt.12Unk_800B9AE0` ends at `0x800B9CC0`). Moving the cut needs a `D_800B9CC0` row (`tu`
  player) and `tools/sect_split.py`; not done (it changes tu_CA7B0's piece).
- `vfunc33`/`vfunc34` take a position and one float (an angle?); `Effect_Owner` (pass 3)
  declares `vfunc33(Vec3f*, Vec3f*)`.

## Reported to the coordinator
- Renames: `_vt.6Player -> _vt.6Player`, `__6Player -> __6Player`,
  `_._6Player -> _._6Player`, `__12TrickCounter -> __12TrickCounter`,
  `startJump__12TrickCounter -> startJump__12TrickCounter` (all auto). Suggest the class be
  `Player` (its vtable) before those renames.
- Fields of other owners' structs used through `FIELD()` in drafts: `Unk_80128620` 0x238,
  0x260, 0x264, 0x278, 0x280; `Unk_801274A0` 0x4, 0x18; `gRoundClock` 0x34; `RouteMap`
  (`gRouteMap`) 0x60; `GameSubContext::unk5DC` -> 0x24; `ChaseCamera` 0x2B4, 0x448..0x454;
  `InputRouter` (`gInputRouter`) 0x8 (an `InputHandler*`).
