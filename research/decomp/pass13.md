# Phase 10, pass 13: `game_main` and the parked drafts

Targets: `game_main` (the last `-O3` TU; the coordinator), and the 43 drafts `nm_rank.py` puts at `diff` 0: their code
is the ROM's, and they wait for a vtable or a literal's place, or for a neighbour that shares a literal.

| Worker | TUs (drafts at 0) |
|---|---|
| A | main `n64_platform` (5), `n64_skeleton` (3), `n64_scene` (1), `n64_render_context` (4), `n64_tiled_surface_set` (2), `gol_name_table` (1) |
| B | seg2 `controller_pak_menu` (4), `pak_save_menu` (1), `text_renderer` (1), `ui_element` (2) |
| C | seg3 `level_sign` (2), `ui_level_intro` (1), `movie_event` (2), `movie_set` (2), `material_anim` (2) |
| D | seg2 `ui_commands` (5), `route_map` (2), `track_obj_manager` (1), `game_object_manager` (1), `object_record_list` (1) |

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
