# Pass 21, worker P: notes

Evidence for the player's states: `assets/extract/scripts/GAMEDATA/OBF/SCPBOY.OBB.txt` (its script, with the game's own keywords).
Line numbers are those of the working tree on 2026-12-19.

## What the class is (headers that still say otherwise)
- `ChaseCamera` is the camera behind the player, not "the paperboy's bike"; its "handling table" is the table of zoom presets, its
  "gear" the preset. Wrong in `include/types/chase_camera.h:9,24`, `camera_driver.h:11`, `camera_input.h:9-10` ("rider's input
  handler" is the camera's), `src/seg2/chase_camera.cpp:28,769`, `src/seg2/chase_camera.h` (the table's comment), `research/decomp/seg2_chase_camera.md` (title, summary).

## Types
| Class | Offset | Now | Should be | Proof |
|---|---|---|---|---|
| `Player` | 0x25C | `s32` | `GameObject*` | `advance` stores `findAimTarget()` through a cast; `placeMarker`, `render`, `shoot` cast it back |
| `Player` | 0x238 | `s32` | `u32` | every division casts it (`(u32)unk238 / 500`); nothing uses it signed |
| `Player` | 0x1E0 | `char[0x20]` | `char[8]`, then a gap | `Name8_Copy(unk1E0, "gopapr")`, `Name8_ICompare` |
| `ChaseCamera` | 0x458 | `ScriptedObject*` | `GameObject*` | `attachToPlayer` stores `nearestInGroupTo`'s `GameObject*` through a cast; only `GameObject` methods are called |
| `AttachedMotion`, `ChaseMotion`, `HomingMotion` | 0xC | `void*` | `ScriptedObject*` | `ScriptedObject::enterBehavior` passes `target` to `setParam` |
| `CollisionGrid_Entry` | 0x28, 0x2C | `f32`, `Vec3f` | no change | `getMotion(&velocity, &speed)`: two results |
- `src/seg2/chase_camera.cpp:398` casts to `s32` for `Player::unk234`, which is `CollideObject*`: cast to that.
- `Player` 0x260..0x4E8 is six `GroundProbe`s that `DrivingMotion` keeps as `probes[0..5]`; the six getters are separate, so members were kept.
- `Path` declares `func_80113060` twice (no argument, and `Path*`) under one asm label; the only caller, `GameObjectManager::initPaths`,
  passes a path: keep `func_80113060(Path* other)` alone. It is `Region::copyAttached`'s counterpart for a path the record overrides, and empty.

## Comments and notes the code contradicts
- "Has a target" is "on the ground": 0x1A0/0x1A4 are the two wheels. `player.cpp:740` (on the ground, not "with a target"; `perform(0x49)`
  is the op TURBO, a push forward of 10, not a wheelie), `:898` (a pose can start: airborne and no pose held; the helper
  `Player_canThrow` is canPose), `:1892` (the poses, not "the throw actions"; a press needs the player airborne), `:1974` (kind 0x48
  is the op JUMP; it clears both contacts). Helpers in `driving_motion.cpp`: `Driving_noTarget` is airborne, `Driving_hasTargets` both
  wheels grounded, `Driving_isState33` standing on the pedals. `research/decomp/seg2_player.md`: "four throw actions (0x184..0x190) need a target".
- `player.cpp:2269`: flag 0x10 is frozen (`GameObject::isFrozen`), not in the air.
- `player.cpp:2202,2365,1007`: 0x8D, 0x9F, 0xA0 are the animations AS_TURBO, AS_TRBOPDL, AS_TRBOCOST: turbo, not a ramp.
- `player.cpp:2282`, `driving_motion.cpp:70` ("busy"), `scripted_object.cpp` (OBB_FREEZETARGET "not fast"): mass > 100 is the monster potion.
- `player.cpp:1616`: `a1` is the slow time in ms, not a sound. It is the time-stop power-up: the rest of the world slows
  (`startSlowTime`), the player and the papers are unfrozen out of it.
- `player.cpp:1651`: aims the papers at `findAimTarget`'s object for `a1` ms (the homing power-up), not "at nothing".
- `player.cpp:2292,2300,2374`: the pause is the one of the "Look" action (the camera looks round while it is held).
- `player.cpp:216` and `player.h:25`: the order is right, left, front, back (the first is `pos + 2 * (dir x up)`).
- `player.cpp:1922,1946`: 0x3A4 and 0x410 are the front and the back wheel's probes; the locals `left`/`right` are front/back.
- `player.cpp:2392`: whether the ground under either wheel resets the player (GroundType 0x20).
- `player.cpp:1604`: `slamNearby(this)` slams the objects around the player; nothing is removed from the manager.
- `player.cpp:1809`: the short press (under 300 ms) is `throwRight`, the longer one `throwPowerRight`; no double tap; the last clause ("game mode 0x238 of
  D_80128620") is the cheat `noBundle`, which gives the paper back.
- `player.cpp:1670`: whether `obj` is the second object (slot 1) of its own house.
- `player.cpp:1004`: "paper count shows as the bike's transparency" holds; "starts a jump/turbo" is giving the power-ups 5 and 9.
- `include/types/player.h:14`: `Trick` 0xE is bonus seconds, not a sound.
- `chase_camera.cpp:388`: the object with flag 0x100 is a `CollideObject` (its constructor sets the flag): it becomes the ground the player can ride on, not something carried.
- `chase_camera.cpp:432`: the height is held while the player is on a resetting ground, not while airborne.
- `chase_camera.cpp:766`: `RoundClock::unk38` is set when the round ends (`func_800CF644`): the closing camera moves, not an opening cut scene. The same in
  `game_object_manager.cpp:236`.
- `chase_camera.cpp:474-478`: "game modes" are level indexes: 1..9 odd the first towns, 19/20 Mt. Kablooie and Volcano Race, 11/18/27 the
  bosses (EASY.UDB). `GameObjectManager::unk4DC` is the boss. Same in `updateTargets`' and `cycleZoom`'s text, and 2 (Obstacle Course) at `:767`.
- `chase_camera.cpp:648`: `unk2B0` is the sideways offset, no slope.
- `driving_motion.h:11`: 0x294 is 660 ms (`timer += dt`). `driving_motion.cpp:70`: `respawn` resets only when the last crash was
  under 660 ms ago (a second crash in a row); otherwise it restarts the count from 0.
- `driving_motion.h:24`: 0x30 is the share of the speed kept above the ground's top speed, not grip. The "grip" of `update` is the normal's z.
- `driving_motion.cpp:105`: 0x1B8 only decides whether the shadow is drawn.
- `collision_grid.cpp:1111`: `getSphere` returns the motion (velocity, speed).
- `collision_grid.cpp:952`, `camera_driver.cpp:303`: "differs: ..." remarks of old drafts; both functions match now.
- `tutorial.h:20`: 0x14 is set when the player reaches the exit (`ScriptedObject::custom(9)`): the level's goal is met. `exitReached`
  would fit better than `hidden` (a named field, not in the map). `tutorial.cpp:270`: the local `camera` is the input router.
- `house.cpp:407`: `unkCC` is `useFlags`.

## PGB keywords (`tools/assets/keywords/PGB.tsv`: five floats without a name; `docs/resources.md`, the PGB section)
With the GroundType names: 0x2A TurnFactor, 0x2B SpeedFactor, 0x2C SpeedKeep, 0x2E SlideThreshold, 0x2F SlideDamping (tentative,
`DrivingMotion::update`). `levels/.../GROUND.PGB.json` and `tools/assets/levels.py` write the fields under the old `unkNN` names.

## For other workers' classes, seen here
- `GAMEOBJ_100` (`func_800FA9FC`): set by `CollideObject`'s constructor only: the object is a `CollideObject`.
- `GAMEOBJ_200` (`keepsSoundVolume`): set by `Player::reset` only: the object is the player.
- `GAMEOBJ_10000` (`func_800FA9E0`): set by `Player::startObject` on each "gopapr" object: it is a paper.
- `GameSettings::unk1E`: the stick's sensitivity, percent (`DrivingMotion::begin`: 0.5 + value / 100); its setter is `func_800D9870`.
- `gGameObjectManager->unk4DC`: the boss. `RoundClock::unk38`: the round has ended and its closing sequence runs.
- `UiManager::setTrickScore` shows the bonus seconds, not a score (`TrickCounter::showAward`).

## Names in the maps to look at
- The rows of `pass21_P_names.tsv` after "Names the code contradicts" rename methods that already have a name (`Class::old`).
- `ChaseMotion` and `HomingMotion`: `update` has a local `target`, which hides the new field; it does not use the field, so nothing changes.
- `ChaseCamera` and `ChaseCamera_Params` get the same names on purpose (one copies the other); `Player` 0x500 and `ChaseCamera` 0x448 are both `pathDir`.
- `CameraDriver` 0x1CC/0x1D0 hold the last raw input after `setTurnInput`, the smoothed one after `FreeCamera::updateCamera`.

## Left unnamed
- `Player::unk1B0`, `func_8010782C`: set by an uncalled setter, never read.
- `Player::unk23C`, `unk248` and their four accessors (`func_80107720`, `func_80107740`, `func_80107760`, `func_80107780`): only zeroed; no caller.
- `Player::unk338`: the third probe; `DrivingMotion` clears its contact and never probes with it (by its place the head's on groundObject).
- `Player::unk4F8`, `unk4FC`, `func_80107694`: never set.
- `ChaseCamera::unk2A4` (only zeroed), `unk2BC` (set to 7), `unk2DC`, `unk348`, `unk3B4` (probes nothing uses).
- `ChaseCamera::unk434`: added to the elevation, but only ever 0.
- `ChaseCamera::func_800D32F0`: its description's class is 6 (house) or 20 (collide); no caller, and the camera's own class is 24.
- `StrictPathMotion::unk14` (only zeroed); `Path::unk4` (1.0, copied, not read); `Path::unk1C` (LDB keyword 0x42, in no file; not read).
- `Tutorial::unkC`: `start`'s argument (0), not read. `InputHandler::unk5C`, `unk60`: only zeroed. `MenuInput::unk6C`, `func_800D6148`: a setter without callers.
- Empty and never called: `func_800D0AF0`, `func_800D0AF8`, `func_800D5A94`, `func_80113968`. `func_80113060`: empty, see Types.
- `D_80127650` (not used), `D_80129014`, `D_80129018` (nothing refers to them), `D_800B55C0` (a table nothing reads).
