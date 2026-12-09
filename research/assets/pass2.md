# Assets pass 2: token databases rebuilt from their JSON

Goal: every struct-free token format converted to JSON (or readable text) builds back from it,
byte-identical for unedited files (`make assets-check`), so the converted forms are editable.

## Shared pieces (done before the workers start)

- `gol_bin.compile_tokens(tokens)`: plain tokens -> the original compiler's bytes. Exact for all
  1,476 struct-free files (i32/f32 values, `EXT` from 0x100, 4+ same-type tokens -> `REPEAT`).
- `_gamedata.Writer`: the reverse of `Parser` (`key`, `punct`, `int`, `float`, `str`, `vec`,
  `value(kind, v)`, `begin_array(n)`, `counted(n)`, `bytes()`).
- `_gamedata.same_json(path, obj)`: is a converted JSON file unedited.
- `tools/assets/rebuild.py`: kinds define `rebuild(src, every) -> (Result, {archive path: bytes})`.
  every=False: only files whose converted form differs from a fresh conversion of the archive's
  file; every=True: all files the kind can build. `rebuild.py --check --fresh KIND` is the gate.
  Examples: `tokens.rebuild`, `textures.rebuild`.

## Rules for every worker

- Read `CLAUDE.md` and `docs/assets.md` first. Python only: no ROM builds, no `make split`.
- In the worktree, link the archive tree read-only: `ln -s <main>/assets/jam assets/jam` (it is
  untracked). Never run `rebuild.py` without `--check` against it; to test writing, copy what
  you need and use `-o <scratch dir>`.
- The JSON must become lossless while staying readable: keyword order where files vary it,
  repeated keywords, comments and keywords the reader skips, int vs float (JSON `1` vs `1.0`),
  anything the reader folds (flags, defaults it fills in). Keep existing field names where you
  can; derived fields may stay but are ignored on rebuild; say in the docs which fields count.
  Other kinds and `index.json`/overviews that read your JSON or reader output must keep working.
- Writers go next to their readers and mirror them, using `Writer`; cite the game reader.
- Gate: `python3 tools/assets/rebuild.py --check --fresh <kind>`: every file identical. Also show
  one edit flowing through: change a value in a converted file, `rebuild.py <kind> -i <copy> -o
  <scratch jam copy>`, and decode the result.
- Update `docs/assets.md` (the rebuild table: kind, built from, rules, round-trip count) and the
  converter paragraphs in `docs/resources.md`. Commit only your files, on your branch.
- Report, don't make: renames, changes to keyword tables' names, anything outside your files.

## Workers

| Worker | Kind(s) | Formats | Files to own |
|---|---|---|---|
| L | `levels` | LDB 118, OCB 109, SCB 29, UDB 3, PGB 1 | `levels.py`, `_ldb.py`; in `_formats.py` the OCB/SCB/PGB/UDB readers |
| S | `scripts` | OBB 251 (from the readable `.OBB.txt`) | `scripts.py`, `_obb.py` |
| C | `cinema`, `gamedata`, `headlines` | CDB 9, CEB 9, DMB 1, EDB 1, HDB 1, HLB 2 (WDB: the 5 struct-free files if cheap) | `cinema.py`, `_cinema.py`, `gamedata.py`, `headlines.py`; in `_formats.py` the DMB/EDB/HDB/HLB readers |
| A | `sfx` | SRB 253, SPB 1, SMB 14 | `sfx.py` |

Coordinator: `materials` (TDB, MDB, IDB; 527/527). The material exporter's struct rule, in
`compile_tokens(tokens, structs)`: a keyword followed by a fixed count of numbers is an instance
(i32/f32 members as written); struct ids per keyword (MDB Ambient 0 / Diffuse 1 in keyword
order, TDB ColorKey 0); the definition goes just before the token preceding the first instance.

Later (with the models pass): the model formats' structs (GDB, ADB, SDB, BVB, BDB, 11 WDB:
compact member types), then ODB, volumes and models.

## Result

All merged; `make assets-check` passes for every kind (tokens 3,444, textures 473, materials 527,
scripts 251, cinema 18, sfx 268, levels 260, gamedata 2, headlines 3). JSON shape changes and the
fields that count per kind: `docs/assets.md`. Not rebuilt: WDB (11 need the model structs; 5 are
empty), the BFX effect banks. Lesson for briefs: give each worker its own scratch subdirectory.
