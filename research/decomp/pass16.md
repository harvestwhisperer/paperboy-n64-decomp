# Phase 10, pass 16: motions, game objects, the near TUs

Start: 5,453 / 5,539 matched, 86 drafts, 273 of 332 game TUs whole. Targets: pass 15's "Next targets": 45 drafts in 33 TUs,
all built `-O2` so far but `route_map`. `diff` is the sum over the TU's drafts (`nm_rank.py`, us).

| Worker | TUs (drafts, diff), in this order |
|---|---|
| A | seg2 motions: `attached_motion` (1, 9), `slide_motion` (1, 88), `animation_motion` (1, 96), `wander_motion` (2, 116), `forward_motion` (1, 126), `homing_motion` (1, 154), `falling_motion` (1, 164), `strict_path_motion` (1, 216), `chase_motion` (1, 259) |
| B | main `n64_camera` (1, 14), seg2 `camera_rig` (1, 21), `edb_reader` (1, 1118), `driving_motion` (4, 2158) |
| C | seg2 `pregame_state` (1, 9), `paper_state` (1, 23), `game_settings` (1, 24), `game_object` (4, 528), `game_session_frame` (3, 393), `world_object` (2, 939) |
| D | main `sound_front_end` (1, 8), `controller_device` (1, 9), `gol_file_parser` (1, 9), `game_close_archives` (1, 18), `n64_controller_system` (1, 19), `headline_page` (1, 30); seg2 `headline_db` (1, 6), `gol_bsp_model_entity` (1, 7), `route_map` (1, 10), `ui_caption` (1, 11), `ui_model_item` (2, 28), `ui_command_item` (1, 28), `ui_option_item` (2, 29); then main `n64_tiled_surface` (1, 522) |

## Result
5,453 -> 5,497 matched functions (99.2%), 86 -> 42 drafts, 273 -> 305 whole game TUs (of 332); game code bytes 89.1% -> 95.7%.
44 of the 45 targeted drafts match; 32 of the 33 TUs are whole. All are built `-O3` but `edb_reader`, `game_close_archives` and
`headline_page` (the same code at both flags).

| Worker | Drafts matched | Left |
|---|---|---|
| A | 10 of 10: the nine motion classes | |
| B | 7 of 7: `n64_camera`, `camera_rig`, `edb_reader`, `driving_motion` (4, the 3,228-instruction `update` included) | |
| C | 12 of 12: `pregame_state`, `paper_state`, `game_settings`, `game_object` (4), `game_session_frame` (3), `world_object` (2) | |
| D | 15 of 16: thirteen TUs, the 747-instruction `N64TiledSurface_DrawRegion` included | `updateMarkerKeys` (`route_map`) |

- `updateMarkerKeys`, 10 of 99: the ROM sets the -1 before the player's position is copied and stores it last. The scheduler gives
  that order only when the pseudo of `&pos` is set twice; no natural source found for it (`seg2_route_map.md`).

### Behaviour the drafts had wrong
| Function | Draft | ROM |
|---|---|---|
| `update__13DrivingMotionl` | braking never stops the bike (the new speed times itself) | stops when the speed changes sign (`speed * old < 0`) |
| `update__13FallingMotionl` | tests `gFallingEffectFrame` after the increment | before it: the object's own effect falls on the other frames |
| `update__16StrictPathMotionl` | the node flag is unsigned in the event key | sign-extended |
| `update__12WanderMotionl` | `wobble` is 32 bits | 16 bits, wraps |
| `update__11GameSession` | the waking cheat always halves `dt` | only in game |
| same | results 0x6C, 0x6D don't go to the Controller Pak menu | they do (pal: 0x6E, 0x6F too) |
| same, pal | | sets `unk178 = 8` when the demo ends |
| same | the level flag count is stored as a word | as a byte |
| `runFrame__11GameSession` | `unkFC` unsigned; `updateFrame()` | signed; passes `this`, ignored |
| `Obb_Intersect` | along `a`'s third axis the reach sums `abs_r[2], [5], [8]` | `[6], [7], [8]` (a slip of the original) |
| `enter` of `PreGameState`, `PaperState` | the database's name overwrites `name`, the directory | goes into `UiLevelDb::unk6C` |
| `update__13SoundFrontEndl` | the audio driver gets no frame time | gets it, ignores it |

### Changes to shared types (coordinator, or flagged by a worker)
- `GroundSurface` was `GroundType` (`ground_table`): `collision_world_object` links each material to its entry by name.
- `UiLevelDb`, `WorldLevelDb`: `unk6C[8]`, 0x74 bytes. `GameSubContext`: 0x15C `u8`, 0xFC `s8`. The floats of the effect records.
- `Unk_800CE8FC`'s destructor is `RoundSummary`'s. `ControllerDevice` and `GolBspModelEntity` have headers of their own.
- `N64App::updateFrame`, `RoundClock::updateFrameRate`, `TrackObjManager::func_800CA3D8`, `MusAudioDriver::update` take an argument they ignore.

### Open
- `update__13DrivingMotionl`: two unused `Vec3f` hold two stack slots the frame needs; they may belong to another block. `CLAMP_TO_ROUTE`
  and `VEC3_OFFSET` are inferred.
- Wording the ROM can't confirm: `do { } while (0)` in `readInt`, the dead load of `keepKind` (`headline_db`), the accessors that keep
  `render__13UiCommandItem` in place, the unused copy of `obj->pos` in `StrictPathMotion::update` (the ROM makes it).
- `Path::getNodeFlag` may return `s8` (its caller sign-extends). `Player`'s small accessors were probably inline in the header:
  `driving_motion` keeps copies (`Driving_noTarget`, ...).
- `ParticleEffectRecord` has a token word at 0x24, inside `unk20[8]`.
- Data without a reference: `D_80129014`, `D_80129018` (1.0f), `D_8012749C` (0).

### Next targets
42 drafts in 27 TUs (`nm_rank.py`; sum of `diff` per TU, us):
- The game states: `memcard_state` 52, `level_state` 83, `front_end_state` 90, `cinema_state` 160. All four `enter` drafts write the
  database's name over the directory: they need the `unk6C` fix of `pregame_state`/`paper_state`, and an inline `getLevelName(level, out)`
  where the ROM computes `levelName`'s address again (with both, `memcard_state` went to 29 in a try at `-O2`); `level_state` keeps it in a register.
- Near: `object_desc` 36, `udb_reader` 46 (sibling of `ldb_reader`, `edb_reader`), `gol_material_database`, `object_desc_db` 48, `camera_driver` 51,
  `ui_manager` 53, `math` 56, `n64_billboard`, `model_effect` 61, `ocb_reader` 66, `headline_list` 73, `gol_file_source` 74.
- Larger: `gol_surface` 87, `free_camera` 99, `gol_img_file` 108, `game_session` 117, `headline_lists` 170, `track_obj` 193.
- One draft each that resisted a pass: `SfxRegistry_ReadSpb` 2, `Collision_PushApart`, `Ldb_Read` 8, `updateMarkerKeys` 10, `showCodes` 15.
- `-O3` candidates that match at `-O2` (untested): `aiming_motion`, `goto_motion`, `rising_motion`, `rotating_motion`, `flee_motion`,
  `motion_state`; `input_device` and `gol_model_entity`, whose vtables are still `INCLUDE_RODATA`.

### Evidence at the start
- None of the `-O2` TUs has been checked for `-O3` order in this pass: settle the flag first in each (destructor right before
  the constructor, small functions last). `game_settings` has functions between its constructor and destructor.
- `edb_reader` (B) is a sibling of `ldb_reader`, matched at `-O3` in pass 15 but for one function: start from its wording
  (`seg2_ldb_reader.md`, the `Ldb_` entries of the pattern log).
- The motions (A) share their base class and much of `update`: what one settles, try in the others. The class headers are
  shared with `driving_motion` (B): A owns `MotionState`; B reports what it needs there.
- Drafts marked tier 3 may behave differently from the ROM: check the comparisons, constants and callees against the ROM
  before working on registers. `nm_rank.py` lists `-respawn__13DrivingMotion` (`update__13DrivingMotionl`) and `+strcpy`
  (`update__11GameSession`) as references only one side has.

### Not in this pass
The TUs pass 15 left with one draft (`collision_grid`, `spb_reader`, `cheat_codes`, `ldb_reader`), the other menu and game states,
the readers `udb`/`ocb`, `gol_surface`, `gol_img_file`, `math`, `track_obj`, `headline_list(s)`, `object_desc*`,
`game_session`, `ui_manager` and the rest of `nm_rank.py`'s list.

## Brief (each worker)

Goal: your TUs matching whole, in both versions; built `-O3` with the source in its natural order where the evidence
fits. The method that worked in passes 13 to 15:

- `-O3` compiles small functions after the static constructor pair, in reverse source order; larger ones stay where they
  are written. So: add the TU to `O3_SRCS` (Makefile), write the tail in reverse ROM order, drop `#pragma interface`,
  `inline` and repeated inline helpers that only served `-O2`, call the real method where the ROM inlines it. The flag
  alone changes nothing.
- A function in place that counts too few instructions to be there reads its fields through inline getters; one in the
  tail that counts too many was worded shorter. Limits and dump flags: the pattern log of `docs/compiler.md`.
- Then the vtable, the literals and the drafts at a small `diff`; large drafts last. A TU that matches whole is the best
  outcome, and a TU whose flag does not fit the evidence is a result too: say why.

Rules:

1. You work in your own git worktree; the main checkout (`<main>`) is read only.
   `git status` clean and HEAD at `pass16` (else `git reset --hard pass16` in your fresh worktree), then
   `nice sh tools/setup/seed_worktree.sh`. Scratch files: `build/scratch/` of your worktree, never `/tmp` or the shared
   scratchpad. Never commit the links (`git add` named paths, never `-A`).
2. Read `CLAUDE.md`, `atlas/README.md`, `docs/nonmatching.md`, all of `docs/compiler.md`, `pass13.md`..`pass15.md`, and
   your TUs' notes (`research/decomp/<seg>_<tu>.md`).
3. Load: three other workers share the machine. `nice` every build, `-j4` at most, one build at a time, no subagents.
   Stop only processes you started, by their id.
4. Short commands. Inner loop, seconds each: `tools/nm_rank.py -d FUNC`; several wordings at once with
   `tools/nm_try.py src/<seg>/<tu>.cpp FUNC build/scratch/v*.cpp`. Both need a matching build under `build/<ver>`:
   don't run `make` with a half-done change between comparisons. No search script that runs over a minute.
   Full check: `nice make -j4 all-versions` (both versions side by side), then `make lint` and `make -j4 check-nm`
   side by side in one call. Look at the exit codes, not only at the last lines. Independent slow checks go side by side in
   one call, within rule 3's load; scripts you write to measure something finish in about a minute.
5. Compare the compiled `.rodata` with the ROM's, not only the code: swapped literals don't show in `nm_rank.py`.
6. After about 40 variants of a function without progress, write down what differs and go on.
7. Before each commit all of rule 4's full check passes. One commit per TU on your branch, ending the message with
   `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`.
   Do not merge, and do not touch other
   branches.
8. Keep current: `research/nonmatching/tiers.csv` (drop matched rows), the TU's notes, the pattern log (append only what
   is new, at the end).

You may edit your TUs and their headers, classes they own, and atlas rows for their labels (`scope`, `size`, `pad/` rows
through `obj_fit.py --apply`). Report, don't make: renames, layout changes of existing classes, changes to the code of
TUs outside your row. Exception: where a 0-diff draft needs one (a merge, a base class, a declaration), do it as its own
commit and flag it. No unfounded names; comments say what code does. A draft that behaved differently from the ROM is a
finding: list it.

Final report, short: functions matched per TU and whether it is whole; what is left and the exact reason;
behaviour the drafts had wrong; layout/rename requests; branch and last commit.
