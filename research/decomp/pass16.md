# Phase 10, pass 16: motions, game objects, the near TUs

Start: 5,453 / 5,539 matched, 86 drafts, 273 of 332 game TUs whole. Targets: pass 15's "Next targets": 45 drafts in 33 TUs,
all built `-O2` so far but `route_map`. `diff` is the sum over the TU's drafts (`nm_rank.py`, us).

| Worker | TUs (drafts, diff), in this order |
|---|---|
| A | seg2 motions: `attached_motion` (1, 9), `slide_motion` (1, 88), `animation_motion` (1, 96), `wander_motion` (2, 116), `forward_motion` (1, 126), `homing_motion` (1, 154), `falling_motion` (1, 164), `strict_path_motion` (1, 216), `chase_motion` (1, 259) |
| B | main `n64_camera` (1, 14), seg2 `camera_rig` (1, 21), `edb_reader` (1, 1118), `driving_motion` (4, 2158) |
| C | seg2 `pregame_state` (1, 9), `paper_state` (1, 23), `game_settings` (1, 24), `game_object` (4, 528), `game_session_frame` (3, 393), `world_object` (2, 939) |
| D | main `sound_front_end` (1, 8), `controller_device` (1, 9), `gol_file_parser` (1, 9), `game_close_archives` (1, 18), `n64_controller_system` (1, 19), `headline_page` (1, 30); seg2 `headline_db` (1, 6), `gol_bsp_model_entity` (1, 7), `route_map` (1, 10), `ui_caption` (1, 11), `ui_model_item` (2, 28), `ui_command_item` (1, 28), `ui_option_item` (2, 29); then main `n64_tiled_surface` (1, 522) |

### Evidence so far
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
