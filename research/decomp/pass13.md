# Phase 10, pass 13: `game_main` and the parked drafts

Targets: `game_main` (the last `-O3` TU; the coordinator), and the 43 drafts `nm_rank.py` puts at `diff` 0: their code
is the ROM's, and they wait for a vtable or a literal's place, or for a neighbour that shares a literal.

| Worker | TUs (drafts at 0) |
|---|---|
| A | main `n64_platform` (5), `n64_skeleton` (3), `n64_scene` (1), `n64_render_context` (4), `n64_tiled_surface_set` (2), `gol_name_table` (1) |
| B | seg2 `controller_pak_menu` (4), `pak_save_menu` (1), `text_renderer` (1), `ui_element` (2) |
| C | seg3 `level_sign` (2), `ui_level_intro` (1), `movie_event` (2), `movie_set` (2), `material_anim` (2) |
| D | seg2 `ui_commands` (5), `route_map` (2), `track_obj_manager` (1), `game_object_manager` (1), `object_record_list` (1) |

## Result
5,071 -> 5,231 matched functions, 468 -> 308 drafts, 226 of 327 game TUs fully matched. Every draft that was at
`diff` 0 is compiled, and every TU below matches whole except `route_map` (one draft).

- **The game was probably built `-O3`, all of it.** 240 of the 265 TUs with both have the constructor after the
  destructor, the reverse order of `-O3`'s tail. The vtables and literals that looked misplaced were a symptom: with the
  source in its natural order (small functions reversed), no `#pragma interface` and no repeated inline helpers, they
  fall into place. The flag alone changes nothing: compiled as they stand, no TU's drafts get closer.
- `game_main`: `total = size = X;` (register preference, pattern log).
- A (26 drafts): `n64_platform`, `n64_skeleton`, `n64_scene`, `n64_render_context`, `n64_tiled_surface_set`,
  `gol_name_table`. `GolTiledSurfaceSet` was `GolImageDatabase`.
- B (45): `controller_pak_menu`, `pak_save_menu` (still `-O2`), `text_renderer`, `ui_element`.
- C (28): `movie_event`, `movie_light_event`, `movie_camera_event`, `movie_ambient_event` (cut from `movie`), `movie`,
  `movie_set`, `material_anim`, `level_sign`, `ui_level_intro`.
- D (57): `object_record_list`, `game_object_manager`, `track_obj_manager`, `ui_commands`, `route_map` (left:
  `updateMarkerKeys`, 10 of 99 instructions).
- `screen_fade`: its draft needed the fifth argument of `drawScreenTriangle`.

### Behaviour the drafts had wrong
| Function | Draft | ROM |
|---|---|---|
| `applySaveImage__11PakSaveMenu` | marks the route dirty after bonus levels | after every level |
| `handleResult__11PakSaveMenul` (pal) | lacks result codes 0x6E, 0x6F | they set `UiManager::unk12C` when the pak is not ready |

### Tools
- `nm_rank.py` ignored where branches and jumps go: a jump to the wrong label was a match. It counts now.
- `nm_try.py` (variants of a file against the ROM), `seed_worktree.sh`, a split that keeps unchanged files' times
  (`make -j all-versions`: 27 s when little changed), `check-nm` in parallel.

### Next targets
- TUs with drafts that show the `-O3` order (drafts): `scripted_object` 26, `route` 16, `path` 13, `input_router` 10,
  `n64_model` 9, `sfx_player` 8; then the rest of seg3 (`world`, `menu_name_entry`, `ui_scroll_list`, `particle_*`).
  The constructor comes first in `player`, `chase_camera` and `obb_loader`: check those.
- `pak_save_menu` at `-O3`: `wasPakSwapped`, `rereadPak`, `touchPak` are deferred there and in place in the ROM.

## Brief (each worker)

Goal: every `diff` 0 draft in your TUs becomes compiled code. Where it waits for another draft (a shared
literal, the key function, the order of `.rodata`), match that one too: that is the real work. A TU that matches
whole is the best outcome. After that, the nearest remaining drafts of your TUs (`nm_rank.py <tu>`).

Load: three other workers share the machine. `nice` every build, `-j4` at most, one build at a time, no
background builds, no subagents.

1. In your worktree's root: `sh <main>/tools/setup/seed_worktree.sh` (under a minute; both versions end OK), then
   `cp <main>/tools/nm_try.py tools/` (untracked; don't commit it). `<main>` is the main checkout: read only.
   Scratch files: `build/scratch/`. Never commit the links (`git add` named paths, never `-A`).
2. Read `CLAUDE.md`, `atlas/README.md`, `docs/nonmatching.md`, all of `docs/compiler.md` (the pattern log has most
   answers on literal and vtable order), `pass10.md`..`pass12.md`, and your TUs' notes.
3. Structure before registers: emission order (inline/in-class bodies after the vtable in reverse order, literals
   where they are parsed, `#pragma interface`/`implementation`, `static inline` helpers) often fixes both. A static
   pair mid-TU and a tail of small methods means `-O3`. Then compare the compiled `.rodata` with the ROM's, not only
   the code: swapped literals don't show in `nm_rank.py`.
4. Inner loop, seconds each: `tools/nm_rank.py -d FUNC`; several wordings at once with
   `tools/nm_try.py src/<seg>/<tu>.cpp FUNC build/scratch/v*.cpp`. Both need a matching build under `build/<ver>`:
   don't run `make` with a half-done change between comparisons.
5. Don't grind: after about 40 variants of a function without progress, record what differs and move on.
6. Before each commit, all must pass (check exit codes): both versions' split and build, then `make lint` and
   `make check-nm` (those two can run side by side in one call). Commit per TU on your branch, ending the message with
   `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`.
7. Keep current: rows in `research/nonmatching/tiers.csv` (drop the matched ones), the TU's notes, and
   `docs/compiler.md`'s pattern log (append what is new).

You may edit your TUs and their headers, classes they own, and atlas rows for their labels (`scope`, `size`, `pad/`
rows through `obj_fit.py --apply`). Report, don't make: renames, layout changes of existing classes, and changes to
the code of TUs outside your row. Exception: if a TU outside your row must be merged with yours, or a base class
must change for a 0-diff draft, do it as its own commit and flag it. No unfounded names; comments say what code does.

Final report, short: functions matched per TU; what is still parked and the exact reason; layout/rename requests;
branch and last commit.
