# Phase 10, pass 14: the TUs in `-O3` order

Start: 5,231 / 5,539 matched, 308 drafts, 226 of 327 game TUs whole. Targets: the TUs with drafts whose functions
stand in `-O3` order (pass 13's list), then the ones to check for it.

| Worker | TUs (drafts), in this order |
|---|---|
| A | seg2 `scripted_object` (26), `object_record` (8; owns `ObjectGroupIter`, which scripted_object destroys) |
| B | seg2 `route` (16), `path` (13), then `tutorial` (6), `level_table` (9) |
| C | seg2 `input_router` (10), `input_handler` (4), main `sfx_player` (8), `n64_model` (9) |
| D | seg3 `ui_scroll_list`, `menu_name_entry`, `particle_emitter`, `sound_menu_slider`, `particle_effect_set` (1 each), `world` (4); then seg2 `obb_loader` (1), `chase_camera` (6), `player` (10): is each `-O3`? |

## Result
5,231 -> 5,369 matched functions, 308 -> 170 drafts, 250 of 331 game TUs fully matched (four cuts added TUs). Every TU
in the table below (23) is built `-O3` and matches whole, in both versions; no target is left with a draft.

| Worker | TUs (drafts matched) |
|---|---|
| A (34) | `scripted_object` (26, the 3,418-instruction interpreter included), `object_record` (8), cut into `object_group` and `object_record` |
| B (47) | `house` (was `house_events`; 3, and 6 of route's), `route` (9), `byte_set` (1), `path` (13), `tutorial` (6), `level_table` (9), `level_info` |
| C (31) | `input_router` (10), `input_handler` (4), `sfx_player` (8), `n64_model` (9) |
| D (26) | `ui_scroll_list`, `menu_name_entry`, `particle_emitter`, `sound_menu_slider`, `particle_effect_set` (1 each), `world` (4), `obb_loader` (1), `chase_camera` (6), `player` (10) |

- **A constructor before its destructor does not rule `-O3` out** (`player`, `chase_camera`, `obb_loader`): it is too large to
  defer. The one TU examined that does not fit `-O3` yet is `pak_save_menu` (`pass13.md`).
- **Cuts without a pad**, all 16-aligned: `house`/`route`/`byte_set`, `level_table`/`level_info`, `object_group`/
  `object_record`, `level_record`/`flag_mask`. The sign is large functions after the end of a tail. `byte_set` is the
  weakest: nothing in the code contradicts keeping it in `route`.
- `FlagMask` (coordinator): `LevelRecord::setFlag`/`testFlag` were never called on a `LevelRecord`; with ldb_reader's and
  game_object_manager's copies of the reader they are one class. `LevelRecord`'s word at 4 is the score.
- Data now in its owner: the camera and menu input maps, `gGameObjectManager`, `gObjectDescDb`, `gRoute`, the `.OBB`
  keyword table, the trick table, the camera's handling table, the tutorial's texts.

### Behaviour the drafts had wrong
| Function | Draft | ROM |
|---|---|---|
| `interpret__14ScriptedObjectPUc`, ELSEIF | acts as "or" | false after a true branch |
| same, SEND / SENDCHILD | own children / the whole group | the other way round |
| same, LoopTime, LoopCount | the first argument is the timer's index | the first is dropped, the second is index and value |
| same, GETLEFT, GETFRONT | always `break` | fall through into TIG and BONUS when the condition is false |
| `getNodeDistance__4PathUlPf` | leaves `*out` alone past the last point | stores 0 |
| `crash__6PlayerP10GameObject` | shows its word unless flag 31 | unless flag 7 (`isPassThrough`) |
| `advance__6Playerl` | scores and clears the style time for kinds 0x95, 0x98, 0x9B, 0x9E | keeps it |

### Open
- `do { } while (0)` around one statement gives the ROM's registers in `processEvents__11InputRouter`,
  `removeItem__12UiScrollListSc` and `shoot__6PlayerP5Vec3fT1PCc`; what the original had there is unknown.
- `setAt__7ByteSetScSc` should be `setAt__7ByteSetlSc` (`Obb_Load` passes the value unnarrowed): until it is renamed,
  `obb_loader.h` declares `ByteSet_SetAt` with the old name as its asm label.
- `D_800BBA20` in `path` (-1.5, 1, -0.25) has no reference. 0x80128730..0x8012873F (zeros between `gRoute` and
  `gTricks`) has no known owner; it is in route's pad.
- Local copies of getters that were probably in-class: `Input_getEntry` (`InputManager::getEntry`), `sfx_player`'s on `SfxVoice`.

### Tools
- `atlas.py reconcile` looks names up whole (minutes -> 2 s) and leaves C++ spellings in the notes alone; `tu-rename` also
  rewrites `O3_SRCS`; `premerge.sh` resolves the Makefile and `renames.csv`; `seed_worktree.sh` builds both versions at once.

### Next targets
The 170 drafts are in 81 TUs, all still built `-O2`, except `route_map`. Where a class has both, the destructor stands right
before the constructor, as in `-O3`'s tail (`game_settings` has functions between them). By drafts: `collision_grid` 11, `gol_animated_entity` 9, `cheat_codes`, `trail`, `bsp_tree`,
`ldb_reader`, `particle_system` 6 each, `round_clock` 5. Nearest the ROM: `round_clock`, `input_event_queue`, `region`,
`effect_resource_list`, `round_hud`, and the 1-draft TUs at `diff` 10 or less (`nm_rank.py`).

## Brief (each worker)

Goal: your TUs built `-O3` with the source in its natural order, matching whole. The method that worked in pass 13:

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
   `git status` clean and HEAD at `pass14` (else `git reset --hard pass14` in your fresh worktree), then
   `nice sh tools/setup/seed_worktree.sh`. Scratch files: `build/scratch/`, never `/tmp` or the shared scratchpad. Never
   commit the links (`git add` named paths, never `-A`).
2. Read `CLAUDE.md`, `atlas/README.md`, `docs/nonmatching.md`, all of `docs/compiler.md`, `pass13.md`, and your TUs'
   notes (`research/decomp/<seg>_<tu>.md`).
3. Load: three other workers share the machine. `nice` every build, `-j4` at most, one build at a time, no subagents.
4. Short commands. Inner loop, seconds each: `tools/nm_rank.py -d FUNC`; several wordings at once with
   `tools/nm_try.py src/<seg>/<tu>.cpp FUNC build/scratch/v*.cpp`. Both need a matching build under `build/<ver>`:
   don't run `make` with a half-done change between comparisons. No search script that runs over a minute.
   Full check: `nice make -j4 all-versions` (both versions side by side), then `make lint` and `make -j4 check-nm`
   side by side in one call. Look at the exit codes, not only at the last lines.
5. Compare the compiled `.rodata` with the ROM's, not only the code: swapped literals don't show in `nm_rank.py`.
6. After about 40 variants of a function without progress, write down what differs and go on.
7. Before each commit all of rule 4's full check passes. One commit per TU on your branch, ending the message with
   `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`.
8. Keep current: `research/nonmatching/tiers.csv` (drop matched rows), the TU's notes, the pattern log (append only what
   is new, at the end).

You may edit your TUs and their headers, classes they own, and atlas rows for their labels (`scope`, `size`, `pad/` rows
through `obj_fit.py --apply`). Report, don't make: renames, layout changes of existing classes, changes to the code of
TUs outside your row. Exception: where a 0-diff draft needs one (a merge, a base class, a declaration), do it as its own
commit and flag it. No unfounded names; comments say what code does. A draft that behaved differently from the ROM is a
finding: list it.

Final report, short: functions matched per TU and whether it is whole; what is left and the exact reason;
behaviour the drafts had wrong; layout/rename requests; branch and last commit.
