# Phase 7, pass 5: type cleanup after pass 4

Pass 4's merges left stand-in classes that are the same class under two names, globals still
typed `void*`, and casts at call sites where two workers disagreed on a type
(`docs/roadmap.md`, "Open from pass 4"; each cast is listed in `pass4_merge_notes.md`). This
pass removes them before seg3 (pass 6), so seg3's workers start from settled base classes. The
class renames by the naming rule are done (`6f879b7`): the player is `Unk_800BA688`, and
`Unk_800EB3C8`, `Unk_800EAE7C`, `Unk_800F79A8` are named by their constructors.

Two workers, each in its own worktree:

| Worker | Area | Headers it owns for this pass |
|---|---|---|
| H | the game-object hierarchy (`Unk_800B8BC8` : `Unk_800B4700`, `Unk_800B9300`, the player) | `unk_800B8BC8.h` (except the `props` member), `unk_800B9300.h`, `unk_800BA688.h`, `unk_800F1B78.h`, `unk_800C6CA0.h`, `unk_800B8730.h`, `unk_800BC6D0*.h`, `unk_80113994.h`, `sfx.h` (the `_Owner` class), `unk_800CEAC0.h`, `unk_800F252C.h`, `unk_800CFBA0.h` (`Unk_800CFC7C`), `unk_800EC440.h`, `unk_800BC418.h`, `unk_800BC580.h`, `unk_800BC8F8.h` |
| U | UI elements, the properties block and the small items | `unk_800B7570.h`, the `props` member of `Unk_800B8BC8`, `unk_80113180.h`, `unk_800F79A8.h`, `unk_800D4674.h`, `util/unk_80004458.h`, `input/input_device.h`, `unk_800EFF10.h` (`TriData`) |

Both may edit any `.cpp`/`.h` in `src/` where a cast or a `FIELD()` read goes away, and the
`tiers.csv` rows of drafts they touch. A header owned by the other worker: add or change only
what your item needs, and list it in your report.

### H: the hierarchy

1. `Unk_800CEAC0` is `Unk_800F1B78`: fold it (fields from both, `Unk_800F1B78` wins on names
   that are already used); the cast on `func_800F1C40`'s result goes.
2. `Unk_800F252C` is `Unk_800B9300`; `func_800F252C`'s third argument (`s32`) is in the notes.
3. `Unk_800F3CE8` is `Unk_800C6CA0`; the free `func_800F3C08`/`func_800F3CE8` declarations in
   `tu_BA380.h` coexist with `Unk_800B8730` methods: keep one form.
4. `Unk_800BC6D0_Owner`, `Unk_8004C158_Owner`, `Unk_80113994_Parent` are `Unk_800B8BC8`. The
   signature conflict: `_Owner::vfunc33(Vec3f*, Vec3f*)` against the player's
   `(Vec3f*, f32*)`, with `vfunc34(Vec3f*, f32)`. The base's slot types win; a subclass whose
   parameter list differs adds a slot (check the vtable sizes).
5. `D_80128710` is `Unk_800F537C*`, `D_801286E0` is `Unk_800B8730*` (`tu_CA860.h`); then
   `Unk_800B4860::unk48`/`Unk_800B4960::unk48` are `Unk_800B8730*`.
6. `Unk_800CFC7C::arg` is the owning `Unk_800B9300*`; `Unk_800B9300::target` is an
   `Unk_800B9300*` (R2 typed it `GolWorldEntity*`); `(Unk_800B9300*)obj->parent`.
7. `func_80100FF0` returns `s8` and `func_800EC374` returns `u8` (callers sign-extend or mask);
   the `(s8)`/`(u8)` casts go. Check that the callees still match.
8. `(Unk_800BC8F8*)` on `func_800F97B8`/`func_80100F78` results, and that callee's parameter
   (R2 `s8`, E `s32`); `(Unk_800BC418*)obj` for `->data` (R1's `obj` is `Unk_800BC580*`: is
   `Unk_800BC580` an `Unk_800BC418`?); `(Unk_800B9300*)` on `func_800FF434`.
9. `(Unk_800B9300*)` on `Unk_800B8BC8*` objects passed to `Unk_800B9300` methods (tu_B8300,
   tu_BA380, tu_BFF50): a cast that is a real downcast stays; say which are.

### U: UI elements, the properties block, small items

1. `Unk_800B8BC8::props` is the record's properties block: type it (a base for the per-kind
   blocks, or the block itself if every reader agrees). For UI elements it is
   `Unk_800B7570_Props`, and `func_800E7990`/`func_800E7A18` are its methods (a0 = props; props
   0x50 hidden, 0x54 count, 0x55 index): move them from `Unk_800B7570`, drop the
   `(Unk_800B7570_Props*)props` casts (tu_AFA30, tu_A2C70) and `((Unk_800B7570*)desc)->f()`
   (tu_B1CC0, tu_B13E0); `(const char*)func_800E79BC()` in `Unk_800D991C::func_800D8A64`.
2. The UI element's words at 0x4B..0x55 and 0x7C fall inside `Unk_800B8BC8`'s `link`
   (`Unk_801113AC`) and `blobs`: the `FIELD()` reads in tu_AFA30 and tu_CA860. A UI element
   reuses those words: an anonymous union in `Unk_800B8BC8`, or the UI subclass's own view
   of them; keep `sizeof` and every offset.
3. `Unk_80113180::count` is read as a byte at 0xF (`(u8)items[i].count`, tu_C2F00).
4. `Unk_800F79A8::thresholds` is `s8[5]` (tu_8F7D0 sets index 4; `unkB0C` is `thresholds[4]`).
5. `D_80127670->func_800D4450` takes `Vec3f*` (P typed `f32*`; tu_CA860 casts); `*(Vec3f*)
   D_8012765C` (tu_CA340).
6. `Unk_80004458_Entry`: `unk0` an `InputDevice*`, the button at 6; `InputDevice::Callback` is
   `Unk_80004458_Base`.
7. The rest of the casts in `pass4_merge_notes.md` not in H's list: `(char(*)[8])script->unk54`,
   `(f32*)`/`(Vec3f*)` on `func_800F7DC0`'s buffers, `(TriData*)info` (tu_D5660),
   `*(u16*)&obj->flags & 1` (tu_D6FC0), `(s32*)&...slots` for `func_800F71BC`/`727C`
   (tu_94AA0), `(Unk_800B7570*)names->func_800CC3B8(..)` (tu_AEDE0),
   `(Unk_800EB3C8*)((Unk_800BC418*)obj)->data` (tu_AFA30, tu_B1680; coordinate with H's item 8).

## Brief (each worker gets this, with its row and items)

You are worker <X> of pass 5 of the Paperboy (N64) decomp, a cleanup pass, in your own git
worktree. Goal: each item in your list done, so the classes have one definition and one name and
the casts pass 4's merges left behind are gone, with both ROMs still byte-identical.

Setup and reading:
1. In your worktree root: `sh tools/setup/worktree.sh && make all-versions`. Never commit the
   links (`git add` only the paths you changed; never `git add -A`). Scratch files go under
   `build/scratch/` in your worktree.
2. Read `CLAUDE.md`, `atlas/README.md`, the C++ sections of `docs/compiler.md` (emission order,
   vtables, the pattern log), this file, and the parts of `research/decomp/pass4_merge_notes.md`
   that your items name.

How to work:
- One item at a time: change the headers, follow every user (`grep -rw` over `src/` and
  `include/`), build, commit. A folded class's header is deleted and its includes point at the
  survivor; a typedef alias is not a fold.
- Changes to existing class layouts and method signatures in the headers your row names are
  authorised for your items. Keep every field offset and `sizeof` the ROM shows, and the number
  and order of virtuals. An override's parameter list must equal the base's exactly, or it adds
  a vtable slot.
- Declare every function you call (an undeclared call compiles as `int f(...)` and changes the
  code; the build fails on it).
- A type change can change code: a byte read where a word was read, a sign-extension, register
  allocation. If an item breaks a match and a few attempts don't fix it, keep the old type or
  cast for that spot, with a one-line comment saying what the ROM does, and report it. Never
  park a matching function to finish an item.
- Atlas: no renames (put `old new status why` lines in your report). Rows you add or `notes`
  you change are fine; then `tools/atlas/atlas.py gen`.
- `make all-versions` must end with `OK` for both versions, and `make lint` and `make check-nm`
  must pass, before each commit; check the exit code, not a piped tail. Commit in small steps,
  one or two items per commit, with messages ending in the two trailer lines you are given.
- If a permission check stops you, do not work around it: say what was refused in your report.

Final report (your last message), concise:
- Per item: done, partly (what is left and why), or not done.
- Casts or `FIELD()` reads you kept, with the reason.
- Changes to headers the other worker owns.
- Renames to apply; anything new you learned about a class (fields, what it is).
- Your branch name and last commit.
