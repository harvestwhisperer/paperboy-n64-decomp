# Phase 11, assets pass 1: the archive's formats

The data is one archive, `game.jam` (`docs/resources.md`). The base is in place: `ljam.py`
extracts and rebuilds it byte-identically (the build packs `assets/jam/`), `gol_bin.py` decodes
the token format that 27 of the 36 extensions use (3,444 files, each checked by a lossless text
round trip), and `extract.py` runs the kind modules (`files`, `tokens`). This pass documents
every format from the code that reads it and converts each family to a standard or readable
form. The main goal is the token databases: what each keyword is, what each file holds, and
which code loads it.

## Inventory (files per extension)

| Family | Extensions (files) | Readers (start here) |
|---|---|---|
| images, textures, materials, fonts | BMP (473), TDB (263), MDB (263), IDB (1), FDB (1) | `gol_bmp_file`, `gol_texture_set`, `gol_material_database`, `n64_material_set`, `gol_image_database`, `gol_font_table`, `n64_texture*`, `text_renderer` |
| models, skeletons, animations | GDB (615), SDB (494), ADB (492), ODB (425), BVB (32), BBB (23), BDB (17) | `gol_model_base`, `gol_model_material_table`, `gdb_*`, `n64_*vertex_array`, `n64_model`, `gol_skeleton_base`, `gol_animation_table`, `cmb_model_part_*`, `odb_reader`, `gol_bounding_volume`, `bbb_reader`, `bsp_tree` |
| levels, game data, text | LDB (118), OCB (109), SCB (29), UDB (3), PGB (1), DMB (1), EDB (1), HDB (1), HLB (2) | `ldb_reader`, `level_table`, `ui_level_db`, `ocb_reader`, `pgb_scb_reader`, `route`, `route_map`, `udb_reader`, `game_settings`, `dmb_reader`, `edb_reader`, `effect_*`, `headline_*` |
| scripts and cinema | OBB (251), CDB (9), CEB (9), WDB (16) | `obb_loader` (and `scripted_object`'s interpreter), `cinema_state`, `cinema_scene`, `cinema_*`, `movie*`, `world` |
| audio | WBK (22), PTR (22), BIN (57), BFX (21), SBK (8), MBK (8), SMB (14), SRB (253), SPB (1) | `mus_*`, `smb_reader`, `srb_reader`, `spb_reader`, `sfx*`, `sound_*`; libmus is 3.14 (`lib/libmus`) |

`NOTHING.TXT` (unread) is the coordinator's.

## Assignments

| Worker | Family | Owns |
|---|---|---|
| I | images | BMP, TDB, MDB, IDB, FDB; the `FONTS/` images |
| G | models | GDB, SDB, ADB, ODB, BVB, BBB, BDB (also `FONTS/`'s and `FX/`'s GDB) |
| L | levels and game data | LDB, OCB, SCB, UDB, PGB, DMB, EDB, HDB, HLB |
| S | scripts and cinema | OBB, CDB, CEB, WDB |
| A | audio | WBK, PTR, BIN, BFX, SBK, MBK, SMB, SRB, SPB |

Borderline: models use I's texture decoder (I commits it first, as `tools/assets/_texture.py`; the
coordinator merges it and tells G); a cinema (`MOVIES/<m>/`) refers to models (G's) and sound banks
(A's): S documents the references, G and A convert the files.

## Load

No builds: the work is Python and reading code. Run Python under `nice`. Never spawn subagents.

## Brief (each worker gets this, with its row)

See the coordinator's prompt; the rules it repeats are here so that they survive:
- Work in your own worktree on branch `assets-<letter>`; commit there, never on master.
- Read `CLAUDE.md`, `docs/resources.md`, `docs/assets.md`, `tools/assets/gol_bin.py` first.
- You own: new kind modules `tools/assets/<kind>.py` (and helpers `tools/assets/_<name>.py`),
  `tools/assets/keywords/<EXT>.tsv` for your extensions, `research/assets/<family>.md`.
- Don't edit shared files (`gol_bin.py`, `jamfs.py`, `extract.py`, `ljam.py`, `files.py`,
  `tokens.py`, `docs/`, `CLAUDE.md`, `src/`, `include/`, `atlas/`): report what they need.
- Names: keyword names from the reader's code, status `tentative`, the evidence column naming
  the function. Renames of code symbols or types: propose them in your notes, don't make them.
