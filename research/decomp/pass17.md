# Phase 10, pass 17: the last 42 drafts

Start: 5,497 / 5,539 matched (99.2%), 42 drafts in 27 TUs, 305 of 332 game TUs whole. Targets: pass 16's "Next targets", all of them.
`diff` is the sum over the TU's drafts (`nm_rank.py`, us).

| Worker | TUs (drafts, diff), in this order |
|---|---|
| A | seg2 game states: `memcard_state` (1, 52), `level_state` (1, 83), `front_end_state` (1, 90), `cinema_state` (2, 160); then `ui_manager` (2, 53), `game_session` (3, 117) |
| B | readers and databases: seg2 `object_desc` (2, 36), `object_desc_db` (3, 48), `gol_material_database` (3, 48), `udb_reader` (1, 46), `ocb_reader` (1, 66), main `headline_lists` (1, 170); then `ldb_reader` (1, 8), main `spb_reader` (1, 2) |
| C | seg2 `camera_driver` (2, 51), `free_camera` (1, 99), `model_effect` (1, 61), `track_obj` (2, 193); main `math` (2, 56), `n64_billboard` (1, 61); then `collision_grid` (1, 8), `route_map` (1, 10) |
| D | main `gol_file_source` (1, 74), `gol_surface` (2, 87), `gol_img_file` (2, 108); seg2 `headline_list` (2, 73); then `cheat_codes` (1, 15); last the `-O3` candidates that match at `-O2`: `aiming_motion`, `goto_motion`, `rising_motion`, `rotating_motion`, `flee_motion`, `motion_state`, `input_device`, `gol_model_entity` (the last two with their vtables, still `INCLUDE_RODATA`) |

## Result
5,497 -> 5,536 matched functions (99.9%), 42 -> 3 drafts, 305 -> 329 whole game TUs (of 332); game code bytes 95.7% -> 99.8%.
No game function is asm only. All of the targeted TUs are built `-O3` but the one-function readers (`udb_reader`, `ocb_reader`, `spb_reader`,
`headline_lists`: the same code at both flags) and `n64_billboard` (`-O2`: at `-O3` `setImage` goes to the tail, the ROM has it first).

| Worker | Drafts matched | Left |
|---|---|---|
| A | 10 of 10: the four game states, `ui_manager`, `game_session` | |
| B | 13 of 13: `object_desc`, `object_desc_db`, `gol_material_database`, the five readers (`Ldb_Read`, `SfxRegistry_ReadSpb` included) | |
| C | 9 of 11: `camera_driver`, `free_camera`, `model_effect`, `track_obj`, `math`, `n64_billboard` | `Collision_PushApart`, `updateMarkerKeys` |
| D | 7 of 8: `gol_file_source`, `gol_surface`, `gol_img_file`, `headline_list`; the eight `-O3` candidates all fit `-O3` | `showCodes` |

### Left (same behaviour as the ROM; only registers and order differ)
- `Collision_PushApart`, 8 of 183: a comparison with two equal arms was merged away; about 590 plain comparisons tried (`seg2_collision_grid.md`).
- `updateMarkerKeys`, 10 of 99: the pseudo of `&pos` needs a second set that survives to the scheduler (`seg2_route_map.md`).
- `showCodes`, 15 of 173: the list item and the entry swap `$s3`/`$s4`; about 290 wordings tried (`seg2_cheat_codes.md`).

### Behaviour the drafts had wrong
| Function | Draft | ROM |
|---|---|---|
| `enter` of `MemCardState`, `LevelState`, `FrontEndState`, `CinemaState` | the database's name overwrites `name`, the directory | goes into `UiLevelDb::unk6C` |
| `Ocb_Read` | ignores an unknown Kind keyword | a parse error |
| `Headline_LoadLists` | key switches written as a mapping | real cases; in a Conditional entry each key's case also reads the value; General (0x107) has no operands |
| `update__11ModelEffectl` | degrees to radians slightly off | 3.14159265359 / 180, a double |
| `Str_CopyLower` | recursive | a loop |

`gImgBlackColor` is (8, 8, 8, 255), not zero.

### Changes to shared types
- `ObjectDesc::names` is `ObjectDesc_Names names[3]` (same layout; the element has its own constructor): `names[variant].name[part]`.
- `Route::setThreshold(s32, u8)`. `init__11GolDirEntry` is `GolDirEntry`'s constructor. `HeadlineEntry::setUsed`.
- `GameSession`'s vtable is `game_session_frame`'s (`runFrame` is its first virtual; a pal-only pad shows the cut).

### Wording the ROM can't confirm
- `func_800F4D48`: an `if (0)` body for its empty 0x18-byte frame. `SfxRegistry_ReadSpb`: an `if` with two equal arms.
- `do { } while (0)` in `loadMaterials`, `Headline_LoadLists`, `Ldb_Read`; the `goto` loops of `fill__10GolSurfaceUl`.
- The inline flag helper `TrackObj_is` and `GolModelBase::getBounds`, which keep `track_obj`'s `update` and `getRadius` in place.

### Next targets
- The three drafts, only with a new idea.
- Data still from asm: 11 game `.data` pieces (`game_context`, `music_player`, `track_obj_manager`, `menu_input`, `ui_commands`, `route_map`,
  `screen_table`, `cheat_codes`, `collision_grid`, `cinema_text`, `ui_title_screen`), and the vtables and literals of the 36 files with
  `INCLUDE_RODATA`.
- `-O3` for the rest: 201 game TUs are still built `-O2`; 129 of them have the destructor right before the constructor, the `-O3` sign (only
  the order was checked). First the small motions (`flying_motion`, `return_home_motion`, `smashing_motion`, `stationary_motion`),
  `motion_state_factory`, `gol_stream`, `gol_model_base`, `gol_render_device`. This goes with the `INCLUDE_RODATA` files, whose pragmas only serve `-O2`.
- Then readability: 461 `func_` names, 30 unnamed `.data`/`.bss` labels, `unk_` fields (roadmap phases 8 and 9).

### Evidence at the start
- A: all four `enter` drafts write the database's name over the directory. The fix is in `pregame_state` and `paper_state` (pass 16): the name
  goes to `UiLevelDb::unk6C`. Where the ROM computes `levelName`'s address again, an inline `getLevelName(level, out)`; with both
  `memcard_state` went to 29 at `-O2`. `level_state` keeps the address in a register. Read the two matched siblings first; what
  settles one state, try in the others.
- B: `udb_reader` and `ocb_reader` are siblings of `edb_reader` (whole) and `ldb_reader`: start from their wording
  (`do { } while (0)` in `readInt`, the `Ldb_` and `Edb_` entries of the pattern log). `ocb_reader` and `headline_lists` are tier 3.
  `func_80122178` is a compiler-made local copy: it comes with its TU's drafts. `Str_CopyLower` calls itself at the tail.
- C: `track_obj`'s `load` is a permutation of `s0`-`s4`; `model_effect` is tier 3 and calls `isArrowLeft` where the ROM doesn't.
- D: `gol_img_file`'s `scaleRow` is tier 3 (an older project's draft).
- The drafts after "then" resisted an earlier pass (`SfxRegistry_ReadSpb`, `Collision_PushApart`, `Ldb_Read`, `updateMarkerKeys`,
  `showCodes`): read what was tried in their notes, spend effort on them only with a new idea.
- Settle the flag first in each TU that is not in `O3_SRCS`. Drafts marked tier 3 may behave differently from the ROM: check the
  comparisons, constants and callees before working on registers.

## Brief (each worker)

Goal: your TUs matching whole, in both versions; built `-O3` with the source in its natural order where the evidence
fits. The method that worked in passes 13 to 16:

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
   `git status` clean and HEAD at `pass17` (else `git reset --hard pass17` in your fresh worktree), then
   `nice sh tools/setup/seed_worktree.sh`. Scratch files: `build/scratch/` of your worktree, never `/tmp` or the shared
   scratchpad. Never commit the links (`git add` named paths, never `-A`).
2. Read `CLAUDE.md`, `atlas/README.md`, `docs/nonmatching.md`, all of `docs/compiler.md`, `pass13.md`..`pass16.md`, and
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
