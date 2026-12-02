# Phase 7, pass 3: main's last asm, pass 2's open items, the first third of seg2

Pass 2 left `main` with 86 functions nobody has written (most waited on another worker's class,
a TU cut, or a static constructor that needs its cut) and a list of open items
(`docs/roadmap.md`, "Open from pass 2"). This pass closes them with two `main` workers, and
starts seg2 (2,579 functions in 157 TUs, none written yet) with five workers, by subsystem.

How seg2 is laid out (from strings, callers and calls; `research/decomp/seg2_tu_88330.md` has
the game state machine):

| Range | What |
|---|---|
| `tu_85BC0`–`tu_8A720` | game states and their level-database loads (`UI.LDB`, `MEMCARD.LDB`, `PAPER.LDB`, `PREGAME.LDB`, `CINEMA.LDB`, `MT.LDB`), the save-game data (`paperboy.udb`, `game.fdb`) |
| `tu_8AB10`–`tu_8F7D0` | readers built on `GolFileParser`/`GolBinParser` (`tu_46B40`/`tu_40D10`): the script tables (`Variables`, `Expressions`, `Regions`, `Effects`, `Timers`; `VAR_*` names) |
| `tu_8FDA0`, `tu_90C10` | track objects (`TrackObj`, `GAMEDATA\TRACKS\*.WDF`) |
| `tu_92F70`–`tu_949E0`, `tu_96380`–`tu_98440` | small containers and name tables most of seg2 calls (`: Duplicate name encountered`) |
| `tu_94AA0` | the level loader (`levels\%s.LDB/.LDF`) |
| `tu_984C0`–`tu_9E530` | physics and camera code on top of main's math (`tu_E2C0`) and camera (`tu_41770`) |
| `tu_9F5C0`–`tu_B2220` | menus, HUD, options, cheats, the Controller Pak menu (`tu_A2C70` is the 135-function UI hub) |
| `tu_B31D0`–`tu_BE2F0` | game objects and object lists (`goPapr`, `goAwn`, `goDor`, ...) |
| `tu_BFF50`, `tu_C2F00`, `tu_CA860` | the player and the round (390 functions; tricks and score strings) |
| `tu_CA340`–`tu_D9810` | small effect/object classes on `tu_C2F00`/`tu_D0710` (`FXfont`, `FXturbo`) |
| `tu_D9920`–`tu_E0080` | the `tu_DE960` family (world objects read from `ODB` files) and `tu_DBE20` (`FU*` tags) |
| `tu_E0240`–`tu_E5930` | the `tu_E1460` class family and `Master.EDB` |
| `tu_E5AB0`–`tu_EDC30` | engine entities shared with Lego Racers (`Gol*`): collision volumes, world entities, billboards, `.bdb`/`.idb`/`.mdb`/`.sdb` databases |

## Assignments

Counts are `INCLUDE_ASM` functions outside `NON_MATCHING`.

| Worker | Subsystem | TUs (functions) | Total |
|---|---|---|---|
| M1 | main: system, heap, game data, Controller Pak, fonts, databases, audio front end | `tu_7FE0` (2), `tu_D730` (2), `tu_4BF70` (1), `tu_4C060` (7), `tu_4C370` (3), `tu_4C630` (15), `tu_4D0D0` (6), `tu_18120` (2), `tu_2DC10` (11), `tu_3DE40` (1), `tu_48AD0` (2) | 52 |
| M2 | main: images, models, materials, render, camera, scene objects | `tu_1AA60` (2), `tu_2F750` (7), `tu_3C030` (3), `tu_39890` (22) | 34 |
| S1 | seg2 engine entities and databases | `tu_E5AB0` (21), `tu_E8FD0` (17), `tu_E9740` (6), `tu_E99D0` (3), `tu_E9AE0` (15), `tu_EAD50` (25), `tu_EB720` (20), `tu_ECC20` (23), `tu_EDB10` (7), `tu_EDC30` (5) | 142 |
| S2 | seg2 script readers, containers, name tables | `tu_8AB10` (1), `tu_8AC80` (1), `tu_8AF90` (1), `tu_8BA90` (14), `tu_8D9F0` (11), `tu_8E850` (1), `tu_8F080` (2), `tu_8F360` (2), `tu_8F7D0` (1), `tu_92F70` (2), `tu_92FD0` (9), `tu_932C0` (7), `tu_93480` (26), `tu_93B60` (7), `tu_93D30` (8), `tu_94390` (11), `tu_949E0` (5), `tu_96380` (9), `tu_96EA0` (9), `tu_98090` (10), `tu_98440` (3) | 140 |
| S3 | seg2 track objects and world objects | `tu_8FDA0` (29), `tu_90C10` (47), `tu_DB5B0` (8), `tu_DB7E0` (11), `tu_DBDA0` (7), `tu_DDCC0` (6), `tu_DDE30` (6), `tu_DDF60` (11), `tu_DE2B0` (10), `tu_DE740` (6), `tu_DE8C0` (5), `tu_DE960` (14), `tu_DFF10` (6), `tu_E0080` (6) | 172 |
| S4 | seg2 game states, level loading | `tu_85BC0` (8), `tu_86D20` (9), `tu_87F00` (1), `tu_87F60` (7), `tu_881A0` (5), `tu_885D0` (18), `tu_88A80` (8), `tu_89500` (9), `tu_89A50` (6), `tu_89D80` (6), `tu_8A2A0` (7), `tu_8A720` (6), `tu_94AA0` (68) | 158 |
| S5 | seg2 `tu_E1460` family, `Master.EDB` | `tu_E0240` (17), `tu_E1460` (19), `tu_E16D0` (10), `tu_E1810` (17), `tu_E1CC0` (12), `tu_E2430` (13), `tu_E27E0` (18), `tu_E3240` (10), `tu_E33D0` (2), `tu_E3450` (30), `tu_E4490` (2), `tu_E4500` (2), `tu_E4560` (2), `tu_E4630` (4), `tu_E4710` (2), `tu_E47D0` (12), `tu_E4DB0` (6), `tu_E4F80` (10), `tu_E50C0` (15), `tu_E5930` (7) | 210 |

M1 and M2 own every `main` TU and class between them: M1 the system, data, font, database and
audio classes; M2 the image, model, material, render, camera and scene classes (`include/types/`
and `include/types/render/`). The seg2 workers own the classes whose vtable or constructor is in
their TUs.

Also, for the `main` workers (pass 2's open items, `docs/roadmap.md`):
- M1 first makes the TU cuts in its TUs, then writes the static constructors/destructors they
  free: `tu_7FE0` before `func_80007660` and before `func_80007A60`; `tu_4BF70` at ROM 0x4BF90;
  `tu_D730` at 0xD79C; `tu_18120` before `func_80018F90` (evidence in each TU's notes). Then:
  `InputDevice::Callback` takes `InputDevice*`; `Unk_80004028` slots 1/5/6/9, then
  `tu_4C370`'s three functions; `Unk_80128620` flags at 0x24C/0x250; `Unk_801274A0` +1 is the
  music volume; the `GolSurface`/`GolStream`/`HeapPool` inline accessors into their headers
  (now file-local copies); `tu_2A500` passes `&D_80072BA0`; which argument of `func_8004DBAC`
  is the name; `Unk_8004D350_Voice`/`_Listener` become `tu_4C630`'s voice class and
  `Unk_8003C700`; `Unk_800051A0_Sub` is `Unk_800050C0`; drop the `Unk_8000C780` forward
  declaration; data owners: `D_8006F5F8` is an address (the boot stack's end, a `segsym` or a
  linker symbol, not an object), `D_80076D40` is `tu_4D0D0`'s.
- M2 first makes the TU cuts `tu_1AA60` at ROM 0x1B9A0 and `tu_1F7F0` at 0x205DC (evidence in
  the notes), then writes the static constructors/destructors they free. Then: `GolTransform`'s
  local/world matrices at 0x10/0x50 (then `func_80037840`/`func_80037CCC`); `GolCameraBase`'s
  `CameraWindow` and `Viewport` edges; `CmbModelPartData::vec1`/`vec2` (a `Vec3f` and a
  sphere); `GolModelBase::vfunc9`'s arguments; `GolMaterial::linked` is its texture and
  `FennecEntry` a `GolMaterial`; types to unify: `Unk_80025E7C_Item` is `WorldNode`,
  `Unk_80025E7C_Skeleton` and `Unk_8001EBF0` are `Unk_80003140`, `SceneTarget` is
  `GolModelEntity`, split `Unk_80024F30` into a node base and one class per resource list (the
  seg2 class with vtable `_vt.12Unk_800BCE78` and S1's `Unk_800BD420` may be among them: coordinate
  through your report); the parked emission-order functions (`Unk_80003140`'s constructor and
  destructor in `tu_38440`, `tu_318E0`'s `vfunc1` and constructor); start `docs/game_bugs.md`
  with `func_80031B58` (the pre-NMI thread's stack top is its base) and `func_800383C0` (a
  possibly uninitialised TMEM address).

## Brief (each worker gets this, with its row and its "also" items)

You own the TUs in your row for phase 7 pass 3 of the Paperboy (N64) decomp, in your own git
worktree. Goal: every function in your TUs in C++, readable and typed, compiling in every
version; matching where that is cheap, otherwise a `NON_MATCHING` draft with the asm built.

Setup and reading:
1. In your worktree root: `sh tools/setup/worktree.sh && make all-versions`. Never commit the
   links (`git add` only the paths you changed; never `git add -A`). Scratch files go under
   `build/scratch/` in your worktree.
2. Read `CLAUDE.md`, `atlas/README.md`, `docs/compiler.md` (C++ facts, emission order, pattern
   log: read all of it), `docs/nonmatching.md`, `research/decomp/README.md`, and this file.
3. Look at finished TUs near yours and their notes in `research/decomp/` (`src/main/tu_D2C0.cpp`
   for the conventions; for seg2, `src/seg2/tu_EA5D0.cpp` and `tu_ED560.cpp`, and the main
   classes your code calls).

Per function:
- Draft: `tools/m2c.py FUNC` (the context knows every class in `include/types/` and every
  declaration in `src/**/*.h`; a class it shows as `void*` or `unkXX` fields is one to define
  or extend). The draft is a start: fix argument counts, return types and types in the headers,
  not with casts in the C++.
- Methods: a function whose `this` is a class (stored vptr, vtable slot, called on an object)
  is a method: declare it in the class (`asm("func_<vram>")` label while the name is a
  placeholder) and define `Class::method`. Unknown classes are `Unk_<vtable vram>`, else
  `Unk_<constructor vram>` (`atlas/README.md`), one header each:
  `include/types/unk_<vram>.h`. A class's constructor stores its vtable; its destructor is the
  slot that calls `__builtin_delete` on `flags & 1`. Free functions are `extern "C"` in the
  owner TU's header while their names are placeholders.
- Compare: `tools/compare_func.py src/<seg>/<tu>.cpp FUNC` (needs a matching build: run it right
  after `make` ends OK). The full `make all-versions` is the final check.
- Match or park: a few attempts per function, guided by the pattern log; then
  `#ifdef NON_MATCHING` C++ / `#else` `INCLUDE_ASM` / `#endif`, a one-line `// differs: ...`
  comment, a row in `research/nonmatching/tiers.csv`. Whole-TU matching needs emission order
  (`docs/compiler.md`): ordinary definitions in source order, inline/in-class bodies after the
  vtable in reverse order, the vtable with the key function.
- Data: drop an `INCLUDE_RODATA` stub when the compiler emits that label (literal: scope
  `literal`; local copy: scope `static` + note); `tools/obj_fit.py --apply`, `tools/sect_split.py`
  if a section ends early. Once a TU has no stubs left, its object carries every section: define
  its `.data`/`.bss` in C++ then. Until then, declare data `extern`.
- Versions: a pal difference is `#if defined(VERSION_PAL) ... #else ... #endif`, with a line in
  `docs/version_diffs.md`.

What you may edit (the coordinator authorises exactly these; anything else, report):
- Your TUs' `.cpp`, `.h` and notes; the headers of the classes you own (`include/types/...`);
  `research/nonmatching/tiers.csv` rows for your functions; `docs/compiler.md` (append to the
  pattern log), `docs/version_diffs.md`.
- Atlas: add rows (functions splat folded, data labels, vtables) and change `scope`/`size`/
  `notes` of rows in your TUs, with `tools/atlas/atlas.py`; then `atlas.py gen`. No renames.
- Another TU's header (`src/<seg>/<tu>.h`): add declarations of that TU's functions at the end
  of its `extern "C"` block; never change existing lines.
- Another owner's class header: add a declaration of a method that already exists in the ROM
  (non-virtual, with its `asm("func_<vram>")` label) at the end of the class's public section;
  never change fields, virtuals, or existing lines. Anything more is a report.
- Added during the pass: a method's parameter list or return type in another owner's class
  header (virtual or not), when the ROM proves it (call sites or the function's body); never
  fields, slot order or the number of virtuals; existing callers keep building and matching;
  each change is in the report (`Class::method old -> new, evidence`). The owner is told the
  exact signature so the merge agrees.
- Call sites in other TUs, only when a signature of a class you own changes and the build needs
  them to follow (say so in your report).
- M1 and M2 only: `tools/tu_split.py` for the cuts named in your "also" items (it edits
  `config/*/splat.*.yaml`, `atlas/tus.csv`, `atlas/symbols.csv`), then `atlas.py gen`,
  `tools/tu_owner.py --apply`, `tools/sect_split.py`, `make split` for both versions,
  `tools/gen_c.py`, and moving the C code across the cut by hand (new `tu_<rom>.cpp`/`.h`, notes
  split to match).

Rules:
- Do not rename atlas symbols or touch other workers' TUs beyond the list above. Propose names
  in your notes and report.
- A class another worker owns: use a forward declaration and its existing header. If you need
  members it does not have yet, report them; if you cannot go on without them, define the class
  in its own header (`include/types/unk_<vram>.h`, the name its owner would use) so the merge
  shows both definitions, and say so in your report.
- `make all-versions` must end with `OK` for both versions, and `make lint` and `make check-nm`
  pass, before each commit. Commit on your branch in small steps (a TU or two per commit). End
  each commit message with the `Co-Authored-By` line (given below).
- Write `research/decomp/<seg>_<tu>.md` per TU (template in `research/decomp/README.md`): what
  each function does, its callers, status, proposed name with evidence.
- Finish whole TUs before starting new ones; if you run short, report what is left.

Final report (your last message), concise:
- Per TU: functions matched / drafts (tier) / still asm.
- Renames to apply (`old new status why`), and changes to classes you don't own.
- New classes and what they are; TU-boundary evidence you saw.
- Toolchain or tool problems (m2c context gaps especially), and patterns for `docs/compiler.md`.
- Your branch name and last commit.
