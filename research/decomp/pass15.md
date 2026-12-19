# Phase 10, pass 15: collision, animation, effects, rounds and cheats

Start: 5,369 / 5,539 matched, 170 drafts, 250 of 331 game TUs whole. Targets: 88 drafts in 26 TUs, all built `-O2` so far.
`diff` is the sum over the TU's drafts (`nm_rank.py`, us).

| Worker | TUs (drafts, diff), in this order |
|---|---|
| A | seg2 `collision_grid` (11, 1353), `world_collision` (3, 205), `bsp_tree` (6, 754) |
| B | main `gol_animated_entity` (9, 125), `mus_audio_driver` (4, 22 + one unmeasured), `sound_source` (3, 74); then `spb_reader`, `n64_offscreen_device`, `mus_sound_voice`, `string_hash_table`, `srb_reader`, `n64_font` (1 each, 2..5) |
| C | seg2 `particle_system` (6, 188), `trail` (6, 334), `particle_effect` (4, 49), `effect_database` (3, 40), `effect_resource_list` (2, 11), `trail_effect` (1, 9) |
| D | seg2 `round_clock` (5, 39), `cheat_codes` (6, 93), `ldb_reader` (6, 526), `round_hud` (2, 15), `region` (2, 19), main `input_event_queue` (1, 7), seg2 `player_input` (1, 2), `script_cache` (1, 3) |

## Result
5,369 -> 5,453 matched functions (98.4%), 170 -> 86 drafts, 250 -> 273 whole game TUs (of 332: one cut added a TU). 84 of
the 88 targeted drafts match; 22 of the 26 TUs are whole, and `compiled_script`, cut from `script_cache`. All are built
`-O3` but `n64_font`, `srb_reader` and `spb_reader`.

| Worker | Drafts matched | Left |
|---|---|---|
| A | 19 of 20: `world_collision` (3), `bsp_tree` (6), `collision_grid` (10, the 844-instruction `handleContact` included) | `Collision_PushApart` |
| B | 21 of 22: `gol_animated_entity` (9), `mus_audio_driver` (4), `sound_source` (3), five with one each | `SfxRegistry_ReadSpb` |
| C | 22 of 22 | |
| D | 22 of 24: `round_clock` (5), `cheat_codes` (5), `ldb_reader` (5), `round_hud`, `region` (2 each), three with one each | `showCodes`, `Ldb_Read` |

- **Small functions in front of large ones** were no argument against `-O3` in any of the three TUs: `unlink`,
  `takeParticle` and the `Ldb_ReadProps*` helpers go through inline accessors, which put their RTL over the limit.
- **Cut without a pad**: `compiled_script`/`script_cache` at 0x800EAF40, 16-aligned; `freeAll` stands after a tail's end.
- `n64_font`: the function order says `-O3`, but `endDraw` (44 RTL instructions, limit 72) is deferred there and in place in
  the ROM. `srb_reader` has one function and the same code at both flags.
- `GameObject`'s flag accessors read a bitfield (`GameObjectFlags`): `handleContact` shows it.
- `gObjectAxisDepth` (0x801286C0) was read as part of `gWorldCollision`; it is a `.data` object of its own.

### What is left in the four drafts
| Function | diff | What differs |
|---|---|---|
| `Collision_PushApart` | 8 of 183 | the original had a comparison with two equal arms, merged and deleted after register allocation. A random search found one that matches, but its condition means nothing, so it is not in the source (`seg2_collision_grid.md`) |
| `SfxRegistry_ReadSpb` | 2 of 197 | one case constant in `$a3`, not `$v0`: the ROM's inner loop had at least 50 instructions at loop.c's time, the draft has 42 |
| `showCodes__10CheatCodes` | 15 of 173 | list item and entry pointer swap `$s3`/`$s4` |
| `Ldb_Read` | 8 of 309 | the record list and its end swap `$s1`/`$s2` |

### Behaviour the drafts had wrong
| Function | Draft | ROM |
|---|---|---|
| `handleContact__13CollisionGrid...` | a bounced "smash" contact also adds a score | no score |
| same, `b`'s side | the "hit" limit comes from `a`'s description | from `b`'s own (looks like a slip of the original) |
| `Collision_SeparateSpheres` | class 24 (`ChaseCamera`) against other classes than 6 and 20 does nothing | separates them like any pair |
| `Collision_PushApart` | 6 arguments | 7: `Collision_Separate` passes its `flag` on |
| `addCurve__5TrailP5Vec3fl` | fewer than 2 steps goes on into the curve | adds the straight segment and returns |
| `Ldb_ReadObject` | ignores an unknown token, returns nothing | `parseError(0)`; returns the object count |
| `SfxBank_ReadSrb` | passes the count to `allocate` whole | truncated to 16 bits |
| `beginFrame__18N64OffscreenDevice...` | one 16-byte struct | an unused 12-byte struct and the flags |

### Open
- `do { } while (0)` gives the ROM's registers in `handleContact` and `writeBatch__5Trail` (pass 14's open question).
- The wording the ROM can't confirm: the accessors that keep `loadParticle`, `loadTrail` and `setup__11TrailEffect...` in
  place; the loop test of `attachSkeleton`; the condition of the empty `DEBUG_ASSERT` in `MusSoundVoice::start`.
- `GameObject::keepsSoundVolume` (bit 9) is "is the player" in `handleContact`. `FrustumNearData::header` is the eye
  position, used with `nearCorners` as five `Vec3f`. `TrailEffectRecord_Item` is the pair type of `TrailParams::offsets`.
- `MusAudioDriver_IsPaused`, `_GetChannelCount`, `_SetScheduler` and `_Clear` are probably methods; `destroySoundBank` and
  `destroyMusicBank` probably take the base types and cast.
- Data without a reference: `D_801274D4` (15), `D_80127B18` (1), `D_80127B1C` ("00000001").

### Next targets
86 drafts in 59 TUs; 20 of them at `diff` 10 or less. Sum of `diff` per TU (us):
- Near: `headline_db` 6, `gol_bsp_model_entity` 7, `sound_front_end` 8, `pregame_state`, `controller_device`, `gol_file_parser`,
  `attached_motion` 9, `route_map` 10, `ui_caption` 11, `n64_camera` 14, `game_close_archives` 18, `n64_controller_system` 19,
  `camera_rig` 21, `paper_state` 23, `game_settings` 24, `ui_model_item`, `ui_command_item` 28, `ui_option_item` 29,
  `headline_page` 30.
- Large: `driving_motion` 2158, `edb_reader` 1118, `world_object` 939, `game_object` 528, `n64_tiled_surface` 522,
  `game_session_frame` 393, then the other motion classes (126..259 each).

### Evidence so far
- Destructor right before the constructor at the end of a tail of small functions, as in `-O3`: `collision_grid` (both
  classes), `gol_animated_entity`, `cheat_codes`, `trail`, `bsp_tree`, `particle_system`, `round_clock`. The other TUs
  have not been looked at for it.
- A small function in front of large ones speaks against `-O3` unless its RTL is over the limit (inlined getters, many
  calls): `unlink__13CollisionBandP10GameObject` (35 instructions) in `collision_grid`, `takeParticle__14ParticleSystem`
  (33) in `particle_system`, `Ldb_ReadPropsName`/`Color`/`Hidden` (25..37) in `ldb_reader`. Settle these first: they
  decide the TU's flag.
- `func_8003DCA4` (`mus_audio_driver`) is the destructor of `init`'s local `GolFile`, emitted after the vtables in the
  draft: a question of emission order, not of code. `nm_rank.py` can't measure it.
- `bsp_tree`'s traversal drafts follow the asm's control flow but were never checked: read the comparisons and the loop
  starts against the ROM before working on registers.

### Not in this pass
The motion classes, `game_object`, `world_object`, `game_session*`, `edb_reader`, the remaining 1..3-draft TUs, and
`pak_save_menu`'s flag (it matches whole at `-O2`).

## Brief (each worker)

Goal: your TUs matching whole, in both versions; built `-O3` with the source in its natural order where the evidence
fits. The method that worked in passes 13 and 14:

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
   `git status` clean and HEAD at `pass15` (else `git reset --hard pass15` in your fresh worktree), then
   `nice sh tools/setup/seed_worktree.sh`. Scratch files: `build/scratch/` of your worktree, never `/tmp` or the shared
   scratchpad. Never commit the links (`git add` named paths, never `-A`).
2. Read `CLAUDE.md`, `atlas/README.md`, `docs/nonmatching.md`, all of `docs/compiler.md`, `pass13.md`, `pass14.md`, and
   your TUs' notes (`research/decomp/<seg>_<tu>.md`).
3. Load: three other workers share the machine. `nice` every build, `-j4` at most, one build at a time, no subagents.
   Stop only processes you started, by their id.
4. Short commands. Inner loop, seconds each: `tools/nm_rank.py -d FUNC`; several wordings at once with
   `tools/nm_try.py src/<seg>/<tu>.cpp FUNC build/scratch/v*.cpp`. Both need a matching build under `build/<ver>`:
   don't run `make` with a half-done change between comparisons. No search script that runs over a minute.
   Full check: `nice make -j4 all-versions` (both versions side by side), then `make lint` and `make -j4 check-nm`
   side by side in one call. Look at the exit codes, not only at the last lines.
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
