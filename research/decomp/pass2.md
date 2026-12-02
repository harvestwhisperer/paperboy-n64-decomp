# Phase 7, pass 2: the main segment's remaining asm

Pass 1 ported paperboy-n64's C++. This pass writes new C++ for the functions nobody has written,
starting with `main` (the engine: system, math, files, databases, images, models, rendering,
scene objects, audio): 838 functions in 57 TUs. seg2 (2,579) and seg3 (710), the game code that
calls all of this, come in later passes, with the types this pass finds.

The new tool: `tools/m2c.py FUNC` runs m2c with a C context generated from the compiler's own
class layouts (`tools/m2c_ctx.py`, `CLAUDE.md`). Virtual calls come out as
`this->vtbl->func_X.func(this + delta, ...)`, calls to known methods with their names, class
fields with their names. The context is rebuilt when a header or the atlas changes.

## Assignments

Counts are the `INCLUDE_ASM` functions left outside `NON_MATCHING` (us). A worker owns its TUs'
`.cpp`, `.h` and notes, the classes whose methods live in its TUs, and the classes listed under
"also" (corrections reported in pass 1, `docs/roadmap.md`).

| Worker | Subsystem | TUs (functions) | Total |
|---|---|---|---|
| W1 | system, threads, math, string helpers, heap, game data, Controller Pak | `tu_7660` (8), `tu_7FE0` (2), `tu_8DA0` (1), `tu_D730` (2), `tu_DD50` (12), `tu_E2C0` (27), `tu_109C0` (1), `tu_4B220` (4), `tu_4B7D0` (2), `tu_4BF70` (5), `tu_40CC0` (6), `tu_49D50` (13), `tu_4ACE0` (1), `tu_4B090` (1), `tu_4C060` (10), `tu_4C370` (10), `tu_4C630` (15), `tu_4D0D0` (9) | 129 |
| W2 | databases (`.adb`, `.fdb`, `.tdb`), strings, fonts, text | `tu_11B40` (25), `tu_17910` (13), `tu_18120` (15), `tu_29290` (16), `tu_2CD50` (8), `tu_2D1C0` (9), `tu_2DC10` (11), `tu_3A620` (9) | 106 |
| W3 | image loading, model parts and animation, materials, model files (`.tdf`/`.mdf`/`.adf`/`.sdf`) | `tu_1AA60` (46), `tu_1F7F0` (54), `tu_2EBF0` (8), `tu_2F430` (10), `tu_2F700` (2), `tu_2F750` (20), `tu_3C030` (19) | 159 |
| W4 | the N64 render context, clipping | `tu_318E0` (91), `tu_3A950` (37), `tu_38BD0` (4) | 132 |
| W5 | camera, transforms, scene objects | `tu_2A930` (19), `tu_38440` (14), `tu_39890` (30), `tu_3AF40` (2), `tu_41770` (18), `tu_42D90` (15), `tu_43650` (17), `tu_4D370` (20), `tu_4DF80` (17), `tu_4E3C0` (7), `tu_4E770` (1), `tu_4E790` (8) | 168 |
| W6 | audio: music, sound banks, libmus handles, audio data files (`SPB`/`SMB`/`SRB`) | `tu_3D300` (1), `tu_3D370` (17), `tu_3D640` (22), `tu_3DE00` (8), `tu_3DE40` (2), `tu_3EE50` (20), `tu_3F580` (17), `tu_3F820` (26), `tu_40790` (20), `tu_4CD90` (8), `tu_4E9C0` (1), `tu_4ECE0` (1), `tu_4EE50` (1) | 144 |

Also (pass 1's open items, now owned by the worker named):
- W1: `HeapPool::alloc`/`bind` (paperboy-n64's C matches now that `__assert` has a row; then
  `D_80005410` literal + `RODATA_JUNK`, `obj_fit --apply`); `GolStream::setCurrentDir`'s inline
  body into `gol_stream.h` (now duplicated in `tu_9E10` and `tu_7FE0`); report (don't make)
  the `tu_7FE0` cut evidence (static init/fini mid-TU).
- W4: `SceneRenderer` is `GolRenderDevice` (`GolWorldEntity::vfunc8`, `GolBillboard`, casts in
  `tu_24A30`); `GolRenderDevice::vfunc35/41/43` take the entity; `Unk_80002918` carries
  `Unk_8002BD80`'s constructor label; `Unk_80016840` is probably `GolDisplaySurface`;
  `GolApp::unk70` is an `Unk_800025D0`/`GolCommonDrawState`; `osWritebackDCache`/
  `osInvalDCache` are implicitly declared in `tu_2C6A0`/`tu_49630`. These classes are W4's for
  this pass (their TUs are complete, so only the headers and casts change).
- W5: `GolWorldEntity::vfunc6` takes a `FrustumData*`; `Unk_80003278` embeds an
  `Unk_800025D0` at +8 (`Unk_80000B78::inner`/`subA8` are probably one member).
- W6: `Unk_80003BF8::vfunc1(s32 channels)` and `vfunc8(Unk_80004100*)`, then `func_8003D240`
  (tier 3 draft) and `func_8003D99C`.

## Brief (each worker gets this, with its row and its "also" items)

You own the TUs in your row for phase 7 pass 2 of the Paperboy (N64) decomp, in your own git
worktree. Goal: every function in your TUs in C++, readable and typed, compiling in every
version; matching where that is cheap, otherwise a `NON_MATCHING` draft with the asm built.

Setup and reading:
1. In your worktree root: `sh tools/setup/worktree.sh && make all-versions`. Never commit the
   links (`git add` only the paths you changed; never `git add -A`). Put scratch files under
   `build/scratch/` in your worktree (other workers share the session scratchpad).
2. Read `CLAUDE.md`, `atlas/README.md`, `docs/compiler.md` (C++ facts, emission order, pattern
   log: read all of it), `docs/nonmatching.md`, `research/decomp/README.md`, and this file.
3. Look at finished TUs of your subsystem from pass 1 (their notes in `research/decomp/`) and
   at `src/main/tu_D2C0.cpp` for the conventions.

Per function:
- Draft: `tools/m2c.py FUNC` (the context knows every class in `include/types/`; a class it
  shows as `void*` or `unkXX` fields is one to define or extend). The draft is a start: fix
  argument counts, return types and types in the headers, not with casts in the C++.
- Methods: a function whose `this` is a class (stored vptr, vtable slot, called on an object)
  is a method: declare it in the class (`asm("func_<vram>")` label while the name is a
  placeholder) and define `Class::method`. Unknown classes are `Unk_<vtable vram>`
  (`atlas/README.md`); a class's constructor stores its vtable, its destructor is the slot that
  calls `__builtin_delete` on `flags & 1`. Free functions are `extern "C"` in the owner TU's
  header while their names are placeholders.
- Compare: `tools/compare_func.py src/<seg>/<tu>.cpp FUNC` (the default compiler is the game's,
  sn281; it needs a matching build, so run it right after `make` ends OK). The full
  `make all-versions` is the final check.
- Match or park: a few attempts per function, guided by the pattern log; then
  `#ifdef NON_MATCHING` C++ / `#else` `INCLUDE_ASM` / `#endif`, a one-line `// differs: ...`
  comment, a row in `research/nonmatching/tiers.csv`. Whole-TU matching needs emission order
  (`docs/compiler.md`): ordinary definitions in source order, inline/in-class bodies after the
  vtable in reverse order, the vtable with the key function.
- Data: drop an `INCLUDE_RODATA` stub when the compiler emits that label (literal: scope
  `literal`; local copy: scope `static` + note); `tools/obj_fit.py --apply`, `tools/sect_split.py`
  if a section ends early. Once a TU has no stubs left, its object carries every section: define
  its `.data`/`.bss` in C++ then (`s32 x = -1;` → `.data`; `static` uninitialised → `.bss`).
  Until then, declare data `extern`.
- Versions: a pal difference is `#if defined(VERSION_PAL) ... #else ... #endif`, with a line in
  `docs/version_diffs.md`.

Rules:
- Do not rename atlas symbols, edit splat configs by hand, or touch other workers' TUs. You may
  add atlas rows (functions splat folded, data labels) and change `scope`/`size`/`notes` of rows
  in your TUs. Propose names in your notes and report.
- Edit the classes you own directly. For any other class: report the change (and work around
  it locally only if you must, saying so). Declarations for another TU's functions go in that
  TU's header, added at the end of its `extern "C"` block, never changing existing lines.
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
