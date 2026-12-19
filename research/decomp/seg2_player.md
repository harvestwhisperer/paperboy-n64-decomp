# src/seg2/player — the player (Player)

## Summary
- Purpose: the player's bike-and-rider entity, `Player` (vtable `_vt.6Player`, 60 slots;
  0x554 bytes, built by game_object_manager's `makePlayer__17GameObjectManagerP12ObjectRecord`; the instance is `gPlayer`). Its chain is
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
    `showAward__12TrickCounterPCcll` shows "+%d" and "%d" on the HUD. `vfunc26` (`advance__6Playerl`, the update)
    rates the round's style: "POSER", "OKAY", "DECENT", "BETTER", "ROCK STAR", "GENIUS",
    "FREAK", "MASTER", "CHEAT".
  - crashes: `vfunc54` writes "OW"/"CRASH"/"KAPOW"/"SMACK" in "FXfont2"; earthquakes
    ("FXQUAKE"), bundles ("FXbundle"), power-ups ("FXpowrup"), turbo ("FXturbo"), the shadow
    ("SHAD", `placeShadow__6Playerl`), the target marker ("TAR", `placeMarker__6Player`), pauses
    (`startLook__6Player`/`stopLook__6Player`), the riding sound by ground kind (`getGroundSound__6Player`,
    `updateRiding__6Player`), "SCPGIRL" (the girl model, `vfunc22`).
- Strings: the trick names (`.rodata` head, referenced from `.data` `gTricks`), the rating
  names, "gopapr", "FX*" effect names, "SHAD", "TAR", "GIarrow", "SCPGIRL", "OW", "CRASH",
  "KAPOW", "SMACK", "+%d", "%d".
- Data owned: `.rodata` from `0x800B9CC0` (an unused "NULL", then the strings of the trick table) to
  `D_800BA884`, the vtable `_vt.6Player` among them; `.data` `gTricks` (137 tricks), `gTrickCount`,
  `gRidingSoundDelay` (the riding-sound countdown), `gPlayer`, four ground points (`gPlayerRightPoint`..`gPlayerBackPoint`);
  `.bss` `sPoseName`, the pose's name for the score display. All compiled.
- Types: `Player`, `TrickCounter`, `Trick`
  (`include/types/player.h`); stand-ins for other owners' classes:
  `GameObject` (game_object), `ScriptedObject` (scripted_object), `GroundProbe` (world_collision, the six wheel
  and contact probes at 0x260..0x47C), `ChaseCamera` (chase_camera, the camera).
- Versions: identical.
- Emission: built `-O3` (`O3_SRCS`): the nineteen large functions (`addTurns__12TrickCounterff` to `openSounds__6Player`,
  the constructor among them) in place, the other 151 after the vtable in reverse source order. The source
  starts with the accessors (`get__6Player` first), the `TrickCounter` members and the press and release setters.
  `getGroundSound` and `playSound` are in place only because they read through getters.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `addTurns__12TrickCounterff` | Tricks: add angle changes, count quarter turns | matching |
| `award__12TrickCounter` | Tricks: award the trick | matching |
| `startObject__6Player` | `vfunc28`: round start (paper objects, counts, settings 0x43..0x4A) | matching |
| `advance__6Playerl` | `vfunc26(dt)`: the update: cheat jump/turbo, riding animation speed, music tempo, paper count as the bike's alpha (key 0x37), throw behaviour, style time (animations 0x94..0x9D) scored and rated, ramp smoke, stun and aim timers, the route camera on easy odd levels, throw-button edges | matching |
| `updateArrows__6Player` | throw arrows from the throw buttons | matching |
| `readInputs__6Player` | read the held inputs | matching |
| `__6Player` | constructor | matching |
| `shoot__6PlayerP5Vec3fT1PCc` | `vfunc35`: throw a paper object (new from the database, or the player's cached kind 0x1E0 restored), aimed by the throw angle, doubled for long throws, lifted toward the ground ahead | matching |
| `custom__6PlayerUc` | `vfunc59(event)`: the 20 round events (0 stop clock + stun, 1 quake, 2 papers, 3 marker, 4/5 0x1BC, 6 end stun, 7 level heading, 8 riding behaviour from the held actions, 9-11 damage, 12 ground effect, 13 crash behaviour, 14 one driving step, 15 face the nearest house, 16 ride, 17 crash, 18 settle on four ground points `gPlayerRightPoint`..`gPlayerBackPoint`, 19 damage 20) | matching |
| `findAimTarget__6Player` | the aimed object | matching |
| `placeShadow__6Playerl` | the shadow | matching |
| `perform__6PlayerlUc` | `vfunc58`: kind 0x48 starts a jump | matching |
| `render__6Player` | `vfunc27`: draws the player and its markers: arrows ("RRAR") over the nearest house's objects (delivery levels) or toward it (scored levels), the style trick's name/points (`TrickCounter::showAward__12TrickCounterPCcll` inlined), the aim marker, the shadow without z-buffer, half-transparent while stunned | matching |
| `crash__6PlayerP10GameObject` | `vfunc54`: crash words | matching |
| `updateRiding__6Player` | riding animation and sound | matching |
| `getGroundSound__6Player` | riding sound by ground kind | matching |
| `rightIfFlipped__6Player` | right the player when upside down | matching |
| `playSound__6Playerl` | `vfunc44`: music for 0xCB/0xCC | matching |
| `openSounds__6Player` | `vfunc22`: model name "SCPGIRL" | matching |
| `isOnResetGround__6Player`..`bump__6PlayerP10GameObject` | contact, end pause, ramp test, effects, arrows | matching |
| `isMonster__6Player`..`stun__6Playerl` | speed test, can-throw, anim phase (`Model_SwitchAnim`, free), action pairs, marker, target filters, stop, quake, stun | matching |
| `pickUpBundle__6Playerl` | pick up a bundle | matching |
| `takePowerup__6Playerl`..`pressAccelerate__6Player` | power-up, single actions | matching |
| `_._6Player` | destructor | matching |
| `release__6Player`..`showAward__12TrickCounterPCcll` | `vfunc24`, `vfunc60`, `vfunc57`, Tricks HUD | matching |
| `startJump__12TrickCounter`, `__12TrickCounter` | Tricks reset and constructor | matching |
| `getNearPathPoint__6PlayerP5Vec3f`..`get__6Player` | accessors (and two statics: `gPlayer != NULL`, `gPlayer`) | matching |

## Behaviour the drafts had wrong (pass 14)
- `crash__6PlayerP10GameObject` shows its word unless flag 7 is set (`isPassThrough`), not flag 31.
- `advance__6Playerl`: animation kinds 0x95, 0x98, 0x9B and 0x9E (between the pose and its end) keep the style time; the
  draft scored and cleared it there. Kinds 0xA3, 0xA5, 0xA7, 0xA9 clear it, any other kind scores it.

## Open questions
- `vfunc33`/`vfunc34` take a position and one float (an angle?); `Effect_Owner` (pass 3)
  declares `vfunc33(Vec3f*, Vec3f*)`.

## Reported to the coordinator
- Fields of other owners' structs used through `FIELD()` in drafts: `Unk_80128620` 0x238,
  0x260, 0x264, 0x278, 0x280; `Unk_801274A0` 0x4, 0x18; `gRoundClock` 0x34; `RouteMap`
  (`gRouteMap`) 0x60; `GameSubContext::unk5DC` -> 0x24; `ChaseCamera` 0x2B4, 0x448..0x454;
  `InputRouter` (`gInputRouter`) 0x8 (an `InputHandler*`).
