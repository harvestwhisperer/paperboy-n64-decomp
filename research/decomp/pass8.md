# Phase 10, pass 8: the asm that is left

After pass 7 (names), 325 game functions are `INCLUDE_ASM` stubs with no C++ at all (about
40,000 instructions); 396 more are `NON_MATCHING` drafts. This pass gives every one of the 325 a
C++ body: matching where that is cheap, otherwise a `NON_MATCHING` draft. Most were left in
passes 4 and 6 because a class they use was untyped. Passes 5 and 7 have typed and named most of
those classes since.

Inventory (`INCLUDE_ASM` lines outside a `NON_MATCHING` `#else`, sizes from
`asm/us/nonmatchings`):

| Size (instructions) | ≤4 | 5–16 | 17–64 | 65–256 | >256 |
|---|---|---|---|---|---|
| Functions | 66 | 58 | 76 | 80 | 45 |

Structural ones (C++ exists or is easy; the blocker is the layout the compiler emits):
- `game_object.cpp`: 47 in-class accessors, emitted after the vtable under `#pragma interface`
  (notes: `seg2_game_object.md`, "Structure").
- Implicit destructors emitted with the vtable: `cinema_color_ramp`, `cinema_fade`,
  `cinema_particles`, `cinema_positional_sound`, `cinema_sound` (seg3), `obb_loader`'s
  `_._9ObbParser`, and others in `collision_grid`, `object_record`, `ui_command_item`.
- Static constructors/destructors `_GLOBAL_.I.*`/`_GLOBAL_.D.*` (`game_main`, `gol_font_base`,
  `tiled_surface`, `n64_app`).
- The local copy `func_801357B0` (`particle_effect_set`).
- pal linker junk `func_pal_80048A54`/`A5C` (`controller_device`), `func_pal_800C1794`
  (`level_state`): the coordinator cuts these as `pad/` pieces; not a worker's.

## Assignments

Four workers, each building in its own worktree (the machine takes no more: see "Load").
Counts are asm-only functions / instructions.

| Worker | Subsystem | Files (functions) | Total |
|---|---|---|---|
| U | UI: HUD, menu handlers, items, results | seg2 `ui_manager` (31), `ui_commands` (35), `ui_command_item` (21), `ui_background_item` (21), `pak_save_menu` (4), `text_renderer` (7), `headline_list` (1), `cheat_codes` (1); seg3 `ui_round_results` (14) | 135 / 10.9k |
| L | levels, files, session, route map | seg2 `route_map` (32), `ldb_reader` (14), `edb_reader` (1), `ocb_reader` (1), `obb_loader` (2), `game_session` (2), `game_session_frame` (2), `game_settings` (2) | 56 / 11.0k |
| M | motions, the player, effects, cinema | seg2 `driving_motion` (4), `player` (6), `animation_motion` (2), `wander_motion` (1), `homing_motion` (1), `cinema_state` (4), `particle_effect` (2), `trail_effect` (2), `model_effect` (1); seg3 `cinema_color_ramp`, `cinema_fade`, `cinema_particles`, `cinema_positional_sound`, `cinema_sound` (1 each), `particle_effect_set` (1) | 29 / 9.1k |
| O | objects, script, camera, main leftovers | seg2 `scripted_object` (1: the 3,625-instruction interpreter), `chase_camera` (7), `game_object_manager` (26), `track_obj_manager` (2), `game_object` (47 accessors), `collision_grid` (5), `object_record` (4); main `n64_tiled_surface` (1), `mus_audio_driver` (1), `game_main`, `gol_font_base`, `tiled_surface`, `n64_app` (2 each) | 104 / 8.7k |

Each worker owns its files' TUs and the classes whose vtable or constructor is in them. `ldb_reader`,
`edb_reader` and `ocb_reader` have no notes yet (pass 4's L never started them): write them.

## Load

The user's machine (16 cores, 15 GB, WSL2) froze when nine workers built at once (pass 7). So:
- Four workers at most. Run every build as `nice make ... -j4`.
- No subagents: do the work yourself, never spawn agents.
- One build at a time per worker; don't leave builds running in the background.

## Brief (each worker gets this, with its row)

You own the files in your row for pass 8 of the Paperboy (N64) decomp, in your own git worktree.
Goal: every asm-only function in your files gets a C++ body, readable and typed, compiling in
every version: matching where that is cheap, otherwise a `NON_MATCHING` draft with the asm
built. A function with no C++ at the end is the exception: say why in its notes row and your
report.

Load: the machine is shared with three other workers. Run every build as `nice make ... -j4`, one
at a time, never in the background; never spawn subagents.

Setup and reading:
1. In your worktree root: `sh tools/setup/worktree.sh && nice make all-versions -j4`. Never commit the
   links (`git add` only the paths you changed; never `git add -A`). Scratch files go under
   `build/scratch/` in your worktree.
2. Read `CLAUDE.md`, `atlas/README.md`, `docs/compiler.md` (C++ facts, emission order, pattern
   log: read all of it), `docs/nonmatching.md`, `research/decomp/README.md`, and this file.
3. Read your files' notes (`research/decomp/<seg>_<file>.md`): they say what each function does
   and what blocked it. Finished examples of the conventions: `src/seg2/effect.cpp`,
   `gol_world_entity.cpp`, `gol_billboard.cpp`, `track_obj.cpp`, `ui_element.cpp`, and the
   headers of the classes your code calls.

Per function:
- Draft: `tools/m2c.py FUNC` (the context knows every class in `include/types/` and every
  declaration in `src/**/*.h`; a class it shows as `void*` or `unkXX` fields is one to extend).
  The draft is a start: fix argument counts, return types and types in the headers, not with
  casts in the C++. Big functions (state machines, interpreters): write them as readable C++,
  section by section against the asm; matching is not expected.
- Declare every function you call: cc1pln64 compiles a call to an undeclared function as an
  implicit `int f(...)` and the code changes; the build fails on it.
- Methods: a function whose `this` is a class (stored vptr, vtable slot, called on an object)
  is a method: declare it in the class (`asm("func_<vram>")` label while the name is a
  placeholder) and define `Class::method`. Free functions are `extern "C"` in the owner TU's
  header while their names are placeholders.
- Compare: `tools/compare_func.py src/<seg>/<file>.cpp FUNC` (needs a matching build: run it
  right after `make` ends OK). The full `make all-versions` is the final check.
- Match or park: a few attempts per function, guided by the pattern log; then
  `#ifdef NON_MATCHING` C++ / `#else` `INCLUDE_ASM` / `#endif`, a one-line `// differs: ...`
  comment, a row in `research/nonmatching/tiers.csv`. Whole-TU matching needs emission order
  (`docs/compiler.md`): ordinary definitions in source order, inline/in-class bodies after the
  vtable in reverse order, the vtable with the key function.
- Structural stubs (implicit destructors, in-class accessors, static constructors, local
  copies): first check whether the layout can now be compiled as the ROM has it (e.g.
  `#pragma implementation`, defining the global, the original inline order). If not, write the
  C++ that would produce them under `NON_MATCHING` (for an implicit destructor or a static
  constructor: the class or global definition that makes the compiler emit it), with a
  `// differs:` line saying what lands where.
- Data: drop an `INCLUDE_RODATA` stub when the compiler emits that label (literal: scope
  `literal`; local copy: scope `static` + note); `tools/obj_fit.py --apply`,
  `tools/sect_split.py` if a section ends early. Once a TU has no stubs left, its object carries
  every section: define its `.data`/`.bss` in C++ then. Until then, declare data `extern`.
- Versions: a pal difference is `#if defined(VERSION_PAL) ... #else ... #endif`, with a line in
  `docs/version_diffs.md`.

What you may edit (anything else, report):
- Your files' `.cpp`, `.h` and notes; the headers of the classes you own; field types and names
  of classes you own; `research/nonmatching/tiers.csv` rows for your functions;
  `docs/compiler.md` (append to the pattern log), `docs/version_diffs.md`.
- Atlas: add rows (functions splat folded, data labels, vtables) and change `scope`/`size`/
  `notes` of rows in your files, with `tools/atlas/atlas.py`; then `atlas.py gen`. No renames.
- Another TU's header (`src/<seg>/<file>.h`): add declarations of that TU's functions at the end
  of its `extern "C"` block; never change existing lines.
- A class you don't own: add a declaration of a method that already exists in the ROM
  (non-virtual) at the end of its public section; type an `unkXX` field it already has (a
  `s32 unk188` that is really an `f32`, a `void*` that is a known class pointer) when the ROM
  proves it, keeping its offset, and say so in your report. Never add, remove or move fields or
  virtuals, or change slot order.
- A method's parameter list or return type in another class (virtual or not), when the ROM proves
  it (call sites or the function's body); existing callers keep building and matching; each
  change is in the report (`Class::method old -> new, evidence`). An override's parameter list
  must equal the base's exactly, or it adds a vtable slot and shifts every later one.

Rules:
- Do not rename atlas symbols. Where a name is wrong or a placeholder, propose a name in your
  notes and report.
- `make all-versions` must end with `OK` for both versions, and `make lint` and `make check-nm`
  pass, before each commit (check the exit code, not a piped tail). Commit on your branch in
  small steps (a file or two per commit). End each commit message with
  `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`.
- Update `research/decomp/<seg>_<file>.md` per file (template in `research/decomp/README.md`):
  what each function does, status, proposed names with evidence.
- Smallest-risk first; finish a file before the next. If you run short, report what is left.
- If a permission check stops you, do not work around it: say what was refused in your report.

Final report (your last message), concise:
- Per file: functions matched / drafts (tier) / still asm (why).
- Renames to apply (`old new status why`), and changes to classes you don't own.
- Toolchain or tool problems, and patterns for `docs/compiler.md`.
- Your branch name and last commit.
