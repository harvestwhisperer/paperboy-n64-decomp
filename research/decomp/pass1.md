# Phase 7, pass 1: port paperboy-n64's matched C++

[paperboy-n64](https://github.com/marijnvdwerf/paperboy-n64) has about 1,200 game functions in matching C++ for the same
compiler. This pass moves that code into this project's TUs, with this project's names and
headers. Functions paperboy-n64 left as asm stay `INCLUDE_ASM`; its non-matching drafts become
`NON_MATCHING` drafts. The headers (`include/types/`, from `research/pn64/port_headers.py`), the
class names (`research/pn64/classes.tsv`) and the imported mangled names are already in place;
`tu_D260` and `tu_D2C0` were ported by the coordinator as probes.

## Assignments

paperboy-n64 file → TU here (functions it defines / functions in the TU). A worker owns its TUs'
`.cpp`, `.h` and notes, and the classes whose methods live in its TUs
(`research/pn64/classes.tsv`, column `tu`).

| Worker | Subsystem | TUs (paperboy-n64 source) | Functions |
|---|---|---|---|
| W1 | streams, files, archives, parsers, Controller Pak files | `tu_40D10` (gol_bin_parser), `tu_43DD0` (gol_stream), `tu_455F0` (gol_file_source), `tu_462D0` (sentry), `tu_463C0` (save/save_game_file), `tu_465A0` (gol_string_table), `tu_46B40` (gol_file_parser), `tu_476E0` (lzss.c), `tu_49630` (49630), `tu_49A80` (penguin), `tu_4A000` (otter), `tu_4A9C0` (magpie) | 147 |
| W2 | input, controllers, heap, libc | `tu_41CE0` (input/input_device), `tu_42940` (input/input_manager), `tu_477C0` (n64_controller_system), `tu_48AD0` (48AD0), `tu_4B2F0` (heap), `tu_4B7D0` (heap_pool), `tu_4C630` (4C630.c), `lib/libc/src/libc` (libc.c) | 168 |
| W3 | render device, draw states, surfaces | `tu_25B30` (render/gol_render_device), `tu_11570` (render/gol_common_draw_state), `tu_17440` (render/gol_draw_state), `tu_177B0` (surface/gol_display_surface), `tu_16110` (gol_surface_format), `tu_16970` (gol_surface), `tu_2A4A0` (surface/gol_attached_surface), `tu_2A500` (2A500), `tu_2C9A0` (2C9A0), `tu_2C6A0` (bowerbird) | 199 |
| W4 | images, textures, fonts, strings | `tu_1BE30` (gol_img_file), `tu_12480` (gol_bmp_file), `tu_27D10` (gol_tga_file), `tu_27750` (gol_texture_palette), `tu_27B10` (gol_paletted_texture), `tu_29B80` (gol_texture), `tu_18120` (gol_font_base), `tu_10CC0` (gol_string), `tu_109C0` (109C0.c), `tu_25690` (gol_name_table) | 164 |
| W5 | camera, transforms, entities (main and seg2) | `tu_146D0` (gol_camera_base), `tu_168C0` (gol_transform_base), `tu_2B9C0` (camera/gol_transform), `tu_22520` (gol_oriented_entity), seg2 `tu_E3380` (koala), `tu_E5AB0` (gol_bounded_entity), `tu_E7550` (gol_bounding_volume), `tu_EA5D0` (gol_world_entity), `tu_ED560` (scene/gol_billboard), `tu_ED9F0` (util/particle) | 168 |
| W6 | models, materials, geometry | `tu_23450` (gol_model_base), `tu_24A30` (gol_model_entity), `tu_21B40` (gol_material), `tu_21F80` (gol_model_material_table), `tu_21010` (cmb_model_part_track_data), `tu_11890` (cmb_model_part_data), `tu_17880` (gdb_model_index_array_base, part of gdb_model_index_array), `tu_28F80` (gdb_model_index_array), `tu_29ED0` (gdb_vertex_array) | 159 |
| W7 | application, game state, audio, the vertex-array subclasses | `tu_7FE0` (8260), `tu_8E30` (8E30), `tu_8EB0` (8EB0), `tu_9E10` (9E10), `tu_D730` (D730), `tu_3D5E0` (audio/music_group_state), `tu_3DE40` (3DE40), `tu_3E8E0` (3E8E0), `tu_88330` (88330), `tu_318E0` (318E0.c), `tu_2EEA0` (bettong), `tu_313F0` (dunnart), `tu_3A0B0` (wombat), `tu_3AF40` (echidna), `tu_3B130` (wallaby), `tu_3B720` (currawong), `tu_3BBA0` (marsupial), `tu_3BEB0` (tenrec) | 171 |

## Brief (each worker gets this, with its row above)

You own the TUs in your row for phase 7 pass 1 of the Paperboy (N64) decomp, in your own git
worktree. Goal: port paperboy-n64's C++ for these TUs into this project, matching in every
version.

Setup and reading:
1. In your worktree root: `sh tools/setup/worktree.sh && make all-versions` (links the ROMs,
   toolchain and ultralib from the main checkout; the first build takes a few minutes). Never
   commit the links (`git add` only the paths you changed; never `git add -A`).
2. Read `CLAUDE.md`, `atlas/README.md`, `research/pn64/README.md`, `docs/compiler.md` (C++ facts,
   emission order, pattern log), `docs/nonmatching.md`, `research/decomp/README.md`.
3. Look at the finished examples: `src/main/tu_D2C0.cpp` (from paperboy-n64's
   `src/app/gol_app.cpp`) and `src/main/tu_D260.cpp`.

Porting each TU (`src/<seg>/<tu>.cpp`):
- Replace the `INCLUDE_ASM` stub of each function paperboy-n64 matched with its C++, in ROM
  order (keep the stubs of the rest). Use the classes in `include/types/`; paperboy-n64's class
  names map to this project's through `research/pn64/classes.tsv` (nicknames are `Unk_<vram>`);
  method identifiers stay paperboy-n64's (`vfuncN`, real names); a placeholder method keeps its
  atlas name through the `asm("func_<vram>")` label the header already has.
- paperboy-n64 declares globals and free functions `extern "C"` at the top of its files. Here
  each goes in its owner TU's header, `src/<seg>/<owner tu>.h` (owner: `atlas.py show NAME`,
  column `tu`), `extern "C"` while its name is a placeholder; create the header if missing. You
  may add declarations to any TU's header; never change or remove existing ones.
- A class paperboy-n64 defines inside its `.cpp` (`OtherBird`, `Rosella`, ...) goes in
  `include/types/`, in the header of its subsystem, named per `atlas/README.md` (`Unk_<vtable
  vram>`, ...).
- When the compiler now emits a vtable or a literal that was an `INCLUDE_RODATA` stub, drop the
  stub. A label whose bytes the compiler now emits as a string/float literal gets scope `literal`
  in `atlas/symbols.csv`; a compiler-made local copy (a vtable or inline function a TU emits for
  a class it constructs) gets scope `static` and a note. If a section now ends before its piece:
  `tools/obj_fit.py --apply`, `tools/sect_split.py`, then `make all-versions`. `.data`/`.bss` stay
  asm (declare them `extern`) until the TU has no stubs left; then the TU's object carries every
  section (`tools/sect_split.py`), so its C defines its data.
- Emission order matters for matching whole TUs (`docs/compiler.md`): ordinary definitions emit
  in source order, `inline`/in-class bodies after the vtable in reverse order. paperboy-n64's
  file is your template; keep its arrangement when it matches.
- A function that does not match: `#ifdef NON_MATCHING` C / `#else` `INCLUDE_ASM` / `#endif`,
  a one-line `// differs: ...` comment, and a row in `research/nonmatching/tiers.csv`
  (`docs/nonmatching.md`). Do not spend more than a few attempts on one function in this pass.
- Header fixes: edit the classes you own directly. For a class another worker owns, or one with
  no owner in your row, report the change instead (and work around it locally only if you must,
  saying so in the report).

Rules:
- Do not rename atlas symbols, edit splat configs by hand, or touch other workers' TUs. You may
  add atlas rows and change `scope`/`size`/`notes` of rows in your TUs.
- `make all-versions` must end with `OK` for both versions, and `make lint` and `make check-nm`
  must pass, before each commit. Commit on your branch in small steps (one or a few TUs per
  commit), with messages saying what was ported.
- Write `research/decomp/<seg>_<tu>.md` for each TU (template in `research/decomp/README.md`),
  short for ported TUs: purpose, data, function table with status, proposed names
  (paperboy-n64's names for free functions and globals that were not imported, with evidence).

Final report (your last message), concise:
- Per TU: functions matched / drafts (tier) / still asm.
- Renames to apply (`old new status why`), and header changes to classes you don't own.
- Toolchain or tool problems you hit, and patterns worth adding to `docs/compiler.md`.
- Your branch name and last commit.

## Result

Done (merged into master): see `docs/roadmap.md`, phase 7, for the counts per worker and the
list of what is open from this pass. Lessons for the next briefs: give each worker its own
scratchpad subdirectory; tell workers that a helper several of them call (`__assert`) may need
an atlas row first, and leave adding it to the owner or the coordinator; TU headers that several
workers create collide, so prefer declaring in the owner's header only.
