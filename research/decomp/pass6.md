# Phase 7, pass 6: seg3

seg3 is the last segment with no C++: 710 `INCLUDE_ASM` functions, 110 KB of code in 35 TUs.
Pass 5 settled seg2's classes, which seg3 builds on. The TU review (`research/tu/review/
batch_6.md`, seg3 section) and calls show two halves:

| Range | What |
|---|---|
| `tu_F5430` | the scene-element base class (vtable `D_801296E8`): model lookup by name, member-pointer dispatchers |
| `tu_F5C80` | the scene/effect loader (`.ceb`, `.srf`, ": Unable to find effect"): a `GolFileParser` (main `tu_46B40`) that creates the elements |
| `tu_F9800`–`tu_FDB30` | scene-element subclasses: images, fonts (`tu_FB4B0`), `.emb` (`tu_FD0A0`), the `tu_FC110`/`tu_FC500` and `tu_FCA00`/`tu_FDB30` helpers |
| `tu_FE010`–`tu_107570` | UI screens on seg2's UI classes (`tu_AFA30`, `tu_DBE20` text, `tu_94390`, `tu_BFF50`): 76-slot screen vtables; character select (PAPERBOY/PAPERGIRL), medals (BRONZE/SILVER/GOLD), level intros ("RACE TIME!", "Collect fireflies!"), results ("YOU GOT %d OF %d", "SECRET CODE: %s"), the Rumble Pak prompt; `tu_A2C70`'s factories construct them |
| `tu_1077B0`–`tu_110160` | world loaders: models (jointed, bsp), named cameras (`tu_108210`), the `tu_108960` base and its subclasses, `.cdb` (`tu_10A650`), `.wdb` (the world, `tu_10B520`), `.mab` (`tu_10FA40`) |

Each seg3 module owns a heap id (a `.data` word set by the seg3 loader `func_800C01F0` through a
one-line setter); `main`'s `tu_4BF90` is operator new/delete.

## Assignments

Counts are `INCLUDE_ASM` functions.

| Worker | Subsystem | TUs (functions) | Total |
|---|---|---|---|
| A | the scene/effect loader | `tu_F5C80` (60) | 60 (15.2 KB) |
| B | scene elements | `tu_F5430` (22), `tu_F9800` (18), `tu_FA220` (12), `tu_FA860` (10), `tu_FAC90` (12), `tu_FB4B0` (9), `tu_FB9B0` (8), `tu_FBD10` (10), `tu_FC110` (8), `tu_FC500` (11), `tu_FCA00` (18), `tu_FD0A0` (19), `tu_FDB30` (7) | 164 (20.7 KB) |
| C | UI screens: select, medals, menus | `tu_FE010` (27), `tu_FE470` (21), `tu_FE880` (33), `tu_FF430` (14), `tu_FF910` (39), `tu_107570` (12) | 146 (17.7 KB) |
| D | UI screens: static/button, level intros, results | `tu_102110` (33), `tu_103130` (25), `tu_103CB0` (26), `tu_1049B0` (45) | 129 (21.6 KB) |
| W1 | world loaders | `tu_1077B0` (19), `tu_108210` (7), `tu_108580` (5), `tu_108960` (18), `tu_108B60` (34), `tu_10A650` (26), `tu_10B1B0` (9), `tu_10F9E0` (2), `tu_10FA40` (14), `tu_110160` (10) | 144 (17.3 KB) |
| W2 | the world (`.wdb`) | `tu_10B520` (67) | 67 (17.6 KB) |

Each worker owns the classes whose vtable or constructor is in its TUs. A depends on B's classes
(it constructs them): A uses forward declarations and B's headers as they stand on master, and
defines a stand-in header (the name B would use) only for what it cannot do without.

Also, once the worker's own TUs are done:
- C and D: `tu_A2C70`'s factory functions that construct your screens (one per screen class;
  each calls your class's constructor).
- W1: `tu_88A80`'s five functions on seg3's movie classes (`tu_108B60`, `tu_F5C80`,
  `tu_10A650`); `tu_F5C80`'s classes are A's.
- Everyone: seg3's `.data` owners (each TU's heap id, vtables, tables): what is junk and what is
  real data (`docs/roadmap.md`, "seg2/seg3 roles and names; seg3 `.data` junk vs real data").

## Brief (each worker gets this, with its row and its "also" items)

You own the TUs in your row for phase 7 pass 6 of the Paperboy (N64) decomp, in your own git
worktree. Goal: every function in your TUs in C++, readable and typed, compiling in every
version; matching where that is cheap, otherwise a `NON_MATCHING` draft with the asm built.

Setup and reading:
1. In your worktree root: `sh tools/setup/worktree.sh && make all-versions`. Never commit the
   links (`git add` only the paths you changed; never `git add -A`). Scratch files go under
   `build/scratch/` in your worktree.
2. Read `CLAUDE.md`, `atlas/README.md`, `docs/compiler.md` (C++ facts, emission order, pattern
   log: read all of it), `docs/nonmatching.md`, `research/decomp/README.md`, and this file.
3. Look at finished seg2 TUs and their notes in `research/decomp/` for the conventions:
   `src/seg2/tu_E1460.cpp`, `tu_EA5D0.cpp`, `tu_ED560.cpp`, `tu_8FDA0.cpp`, `tu_AFA30.cpp`, and the
   headers of the classes your code calls. The TU review's notes on your TUs are in
   `research/tu/review/batch_6.md` (seg3 section; its evidence sheets beside it).

Per function:
- Draft: `tools/m2c.py FUNC` (the context knows every class in `include/types/` and every
  declaration in `src/**/*.h`; a class it shows as `void*` or `unkXX` fields is one to define
  or extend). The draft is a start: fix argument counts, return types and types in the headers,
  not with casts in the C++.
- Declare every function you call: cc1pln64 compiles a call to an undeclared function as an
  implicit `int f(...)` and the code changes; the build fails on it.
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
  vtable in reverse order, the vtable with the key function. A function that matches but needs
  its atlas name (a constructor, destructor or vtable still under its placeholder) is parked with
  `// differs: matches; needs its atlas name (<mangled>)` and the rename goes in your report.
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
- Another owner's (or an unowned) class header: add a declaration of a method that already
  exists in the ROM (non-virtual, with its `asm("func_<vram>")` label) at the end of the class's
  public section; never change fields, virtuals, or existing lines.
- A method's parameter list or return type in another owner's (or an unowned) class header
  (virtual or not), when the ROM proves it (call sites or the function's body); never fields,
  slot order or the number of virtuals; existing callers keep building and matching; each change
  is in the report (`Class::method old -> new, evidence`).
- Call sites in other TUs, only when a signature of a class you own changes and the build needs
  them to follow (say so in your report).
- Your "also" items: the seg2 functions they name (C and D in `src/seg2/tu_A2C70.cpp`, W1 in
  `src/seg2/tu_88A80.cpp`), and those TUs' headers and notes for them.

Rules:
- seg2's classes were settled in pass 5: they have no owner this pass, so the add-only rules
  above apply to them. An override's parameter list must equal the base's exactly, or it adds a
  vtable slot and shifts every later one.
- Do not rename atlas symbols or touch other workers' TUs beyond the list above. Propose names
  in your notes and report.
- A class another worker owns: use a forward declaration and its existing header. If you need
  members it does not have yet, report them; if you cannot go on without them, define the class
  in its own header (`include/types/unk_<vram>.h`, the name its owner would use) so the merge
  shows both definitions, and say so in your report.
- `make all-versions` must end with `OK` for both versions, and `make lint` and `make check-nm`
  pass, before each commit (check the exit code, not a piped tail). Commit on your branch in
  small steps (a TU or two per commit). End each commit message with the
  `Co-Authored-By` line (given below).
- Write `research/decomp/<seg>_<tu>.md` per TU (template in `research/decomp/README.md`): what
  each function does, its callers, status, proposed name with evidence.
- Finish whole TUs before starting new ones, smallest-risk first; if you run short, report what
  is left.
- If a permission check stops you, do not work around it: say what was refused in your report.

Final report (your last message), concise:
- Per TU: functions matched / drafts (tier) / still asm.
- Renames to apply (`old new status why`), and changes to classes you don't own.
- New classes and what they are; TU-boundary evidence you saw.
- Toolchain or tool problems (m2c context gaps especially), and patterns for `docs/compiler.md`.
- Your branch name and last commit.
