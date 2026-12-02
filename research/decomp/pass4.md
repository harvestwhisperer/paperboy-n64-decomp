# Phase 7, pass 4: the rest of seg2

Pass 3 wrote the first third of seg2 (the game states, script readers, containers, track and
world objects, the `tu_E1460` family and the `Gol*` engine entities). seg2 still has 1,832
`INCLUDE_ASM` functions outside `NON_MATCHING`, in 109 TUs. This pass covers all of them with ten
workers, by subsystem, and closes the seg2 items of "Open from pass 3" (`docs/roadmap.md`).

How the rest of seg2 is laid out (from strings, callers and calls; the pass 3 map in `pass3.md`
covers the whole segment):

| Range | What |
|---|---|
| `tu_967F0`, `tu_97030` | small services most of the round code calls (`tu_97030`: timers, called by `tu_CA860`/`tu_C2F00`/`tu_85BC0`) |
| `tu_984C0`–`tu_9E2B0` | physics and camera code on top of main's math (`tu_E2C0`) and camera (`tu_41770`) |
| `tu_9E530` | the round's camera/view code (60 calls into `tu_CA860`) |
| `tu_9F5C0`–`tu_B2220` | menus, HUD, options, cheats, the Controller Pak menu; `tu_A2C70` is the 133-function UI hub (`tu_AC440` drives it, it calls `tu_AFA30`/`tu_94390`/`tu_DBE20`); `tu_9FDA0`/`tu_B00E0` format text (libc, `sprintf`) |
| `tu_B31D0`–`tu_BE2F0` | game objects and object lists (`goPapr`, `goAwn`, `goDor`, ...); `tu_B8300` is the object list most code adds to |
| `tu_BFF50` | a class nearly everything calls (`tu_BA380` 64 calls, `tu_A2C70` 58, `tu_B4920` 52) |
| `tu_C2F00`, `tu_CA860` | the round and the player (`tu_CA860` holds `D_80128FD8` and calls `tu_C2F00` 80 times) |
| `tu_CA340`–`tu_D9810` | small effect/object classes on `tu_C2F00`/`tu_D0710` (`FXfont`, `FXturbo`) |
| `tu_D9920`, `tu_DBE20` | the world-object base under `tu_DE960`; `FU*` tags |

## Assignments

Counts are `INCLUDE_ASM` functions outside `NON_MATCHING` (drafts already parked in your TUs are
yours too: un-park them if you can).

| Worker | Subsystem | TUs (functions) | Total |
|---|---|---|---|
| L | pass 3 leftovers, services, seg2 open items | `tu_85BC0` (2), `tu_86D20` (2), `tu_88A80` (5), `tu_8AF90` (1), `tu_8BA90` (14), `tu_8D9F0` (2), `tu_8E850` (1), `tu_8F7D0` (1), `tu_90C10` (7), `tu_94AA0` (20), `tu_967F0` (15), `tu_97030` (38), `tu_E0240` (17), `tu_E1CC0` (1), `tu_E27E0` (2), `tu_E50C0` (2), `tu_E5AB0` (1) | 131 |
| P | physics and camera | `tu_984C0` (53), `tu_98F50` (51), `tu_9BBD0` (21), `tu_9C470` (11), `tu_9CA70` (12), `tu_9CD20` (5), `tu_9D0B0` (24), `tu_9E2B0` (6) | 183 |
| U1 | the UI hub | `tu_A2C70` (133), `tu_AC370` (6), `tu_AC440` (33), `tu_AFA30` (23) | 195 |
| U2 | menus and text formatting | `tu_9F5C0` (21), `tu_9F7C0` (21), `tu_9FDA0` (59), `tu_A1D70` (10), `tu_A2470` (14), `tu_B00E0` (54) | 179 |
| U3 | menus, HUD, options, Controller Pak | `tu_A80B0` (45), `tu_AEDE0` (29), `tu_B13E0` (7), `tu_B1680` (22), `tu_B1CC0` (24), `tu_B2220` (37) | 164 |
| G | game objects | `tu_B31D0` (13), `tu_B3770` (7), `tu_B38C0` (43), `tu_B48D0` (4), `tu_B4920` (34), `tu_B78F0` (12), `tu_BA020` (7), `tu_BA380` (47) | 167 |
| R1 | the common class and the object list | `tu_BFF50` (130), `tu_C2E50` (5), `tu_B8300` (58) | 193 |
| R2 | the round and the objects built on it | `tu_C2F00` (92), `tu_CA340` (6), `tu_CA5E0` (6), `tu_CA700` (5), `tu_CA7B0` (5), `tu_BCAA0` (19), `tu_BCFA0` (18), `tu_BD780` (9), `tu_BD9A0` (7), `tu_BE2F0` (59) | 226 |
| R3 | the player and the round's view | `tu_CA860` (170), `tu_9E530` (19) | 189 |
| E | effect classes, world-object base, `FU*` tags | `tu_CFE20` (6), `tu_D01A0` (5), `tu_D0250` (8), `tu_D03F0` (5), `tu_D04A0` (9), `tu_D0710` (10), `tu_D07B0` (5), `tu_D0A00` (5), `tu_D0BF0` (7), `tu_D1840` (12), `tu_D5370` (6), `tu_D5660` (4), `tu_D5C90` (2), `tu_D5D00` (3), `tu_D5D70` (4), `tu_D6330` (6), `tu_D6590` (4), `tu_D6680` (4), `tu_D67B0` (5), `tu_D69F0` (4), `tu_D6F50` (3), `tu_D6FC0` (4), `tu_D71A0` (8), `tu_D7A70` (4), `tu_D85A0` (4), `tu_D9020` (6), `tu_D9670` (10), `tu_D9810` (5), `tu_D9920` (29), `tu_DBE20` (18) | 205 |

Each worker owns the classes whose vtable or constructor is in its TUs. Classes from pass 3's TUs
that are not in a row above have no owner this pass (the "What you may edit" list says what you
may still add to them). `main` has no worker: its classes are read-only except for that list.

Also:
- L: the seg2 items of "Open from pass 3": cut `tu_E5AB0` at ROM 0xE7450 (`GolBoundedEntity`;
  the parser's local destructor and inline accessors come before its ordinary functions;
  evidence in `research/decomp/seg2_tu_E5AB0.md`), then the functions it frees; the data owners
  `D_80129580` (`tu_E3450`'s), `D_80129590` (`tu_E4DB0`'s), `D_801294E0` (probably
  `tu_DDF60`'s), `D_800B1930` (the tail of `tu_85BC0`'s jump table); `Unk_801274A0` is
  `Unk_800CE964` (one class; `game.h`, `tu_967F0.h`, `tu_8EB0.cpp`); `Unk_800CDEF0`'s fields for
  `tu_8F7D0`; `GameSubContext` 0x12C is a flag; the globals `D_80127950` (`Unk_800DA834*`) and
  `D_801274D0` (`Unk_800B49A4*`) get those types.
- R3: the player class `Unk_80128FD8` and `Unk_80128FD8_Base` move from `game.h` to their own
  header (`include/types/unk_80128FD8.h`, included by `game.h`), and R3 owns them. The player
  derives from `Unk_800B4700` (vptr at 0x30; +0 the listener position, flags at 0x94): fold
  `Unk_80128FD8_Base` into that if the ROM agrees.

## Brief (each worker gets this, with its row and its "also" items)

You own the TUs in your row for phase 7 pass 4 of the Paperboy (N64) decomp, in your own git
worktree. Goal: every function in your TUs in C++, readable and typed, compiling in every
version; matching where that is cheap, otherwise a `NON_MATCHING` draft with the asm built.

Setup and reading:
1. In your worktree root: `sh tools/setup/worktree.sh && make all-versions`. Never commit the
   links (`git add` only the paths you changed; never `git add -A`). Scratch files go under
   `build/scratch/` in your worktree.
2. Read `CLAUDE.md`, `atlas/README.md`, `docs/compiler.md` (C++ facts, emission order, pattern
   log: read all of it), `docs/nonmatching.md`, `research/decomp/README.md`, and this file.
3. Look at finished seg2 TUs and their notes in `research/decomp/` for the conventions:
   `src/seg2/tu_E1460.cpp`, `tu_EA5D0.cpp`, `tu_ED560.cpp`, `tu_8FDA0.cpp`, and the headers of the
   classes your code calls. Read your TUs' notes if pass 3 left any.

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
- L only: `tools/tu_split.py` for the `tu_E5AB0` cut (it edits `config/*/splat.*.yaml`,
  `atlas/tus.csv`, `atlas/symbols.csv`), then `atlas.py gen`, `tools/tu_owner.py --apply` (check
  its diff: it can re-own unrelated rows; keep only the rows you mean), `tools/sect_split.py`,
  `make split` for both versions, `tools/gen_c.py`, and moving the C code across the cut by hand
  (new `tu_<rom>.cpp`/`.h`, notes split to match); the `tu` column of the four data rows named
  in L's "also" items; and the classes and globals named there (`game.h` included).
- R3 only: moving `Unk_80128FD8`/`Unk_80128FD8_Base` out of `game.h` as described above.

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
- Finish whole TUs before starting new ones, smallest-risk first; if you run short, report what
  is left.
- If a permission check stops you, do not work around it: say what was refused in your report.

Final report (your last message), concise:
- Per TU: functions matched / drafts (tier) / still asm.
- Renames to apply (`old new status why`), and changes to classes you don't own.
- New classes and what they are; TU-boundary evidence you saw.
- Toolchain or tool problems (m2c context gaps especially), and patterns for `docs/compiler.md`.
- Your branch name and last commit.
