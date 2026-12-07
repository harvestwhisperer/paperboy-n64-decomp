# Pass 4 merge brief (coordinator's delegate)

You finish one worker branch's merge into `master` (the main checkout,
not a worktree). Read `CLAUDE.md` first. The pass plan is `research/decomp/pass4.md`; worker
reports are summarised in `research/decomp/pass4_merge_notes.md`.

## State you start from
Either a merge is already in progress (`git status` shows "All conflicts fixed but you are still
merging" or unmerged paths), or you start it with
`tools/premerge.sh <branch> "<message>"`, which merges, resolves the mechanical conflicts
(atlas CSVs, tiers.csv, splat yaml, the pattern log, `src/*/tu_*.h` declaration unions), runs
`atlas.py gen` and `sect_split.py`, and lists what is still unresolved.

## Who owns what (the owner's definition wins; adapt the other side's code to it)
| Class / file | Owner (already on master unless noted) |
|---|---|
| `Unk_800B8BC8` (game-object base, tu_BFF50), `Unk_800B8DA0`, `Unk_800F0B74`, `Unk_800F0CF8`, `Unk_800F097C`, `Unk_800F1B78` | R1 (master) |
| `Unk_800B9300` and its subclasses, `Unk_800C79C0` (in unk_800C87D8.h), `Unk_800C6CA0`, `Unk_800F537C`, `Unk_800F79A8*`, `Unk_800F7A64`, `Unk_800B88D0` | R2 (master) |
| `Unk_800BA688` (player), `Unk_800B5918` | R3 (master) |
| `Unk_800EAE7C`, `Unk_800EB370`, `Unk_800EB3C8`, `Unk_800B85A8`, `Unk_800EC440`, `Unk_800EC514`, `Unk_800F1F80`, `Unk_800B8730`, `Unk_800EF238`, `Unk_800EF4EC`, `Unk_800EFF10`/`Unk_800EFEBC` | G (master) |
| `Unk_800DA834`, `Unk_800E84B4` (was `Unk_80128620`), `Unk_800D991C`, `Unk_800D8A54` | U2 (master) |
| `Unk_800B7570`, `Unk_800B6950`, `Unk_800DC554`, `Unk_800E4044`, `Unk_800E69AC` | U1 (master) |
| `Unk_800B7B50`, `Unk_800B7DD8`, `Unk_800B78B0`, `Unk_800B72C0`, `Unk_800EADD0`, `Unk_800E3F40` | U3 (master) |
| `Unk_800CE964` (absorbs `Unk_801274A0`), `Unk_800CFBA0`, `Unk_800CFC7C`, `Unk_80119048`, `GolBoundedEntity` (tu_E7450) | L (master) |
| `Unk_800B55D8`, `Unk_800B56C8`, `Unk_800B57B8`, `Unk_800B4B20`, `Unk_800B4F90`, `Unk_800B5308`, `Unk_800D4674`, `Unk_800D5E54` | P (master) |
| `Unk_801113AC`, `Unk_80111504`, `Unk_80113180`, `Unk_801158A8`, `Unk_80112BE0`, `Unk_8010CF90`, tu_D9920/tu_DBE20 classes | E (not merged yet; master has stand-ins) |

A header that only one side has stays. For a class both sides define (add/add or content
conflict): take the owner's file, then merge in members the other side's code needs that the
owner lacks (a method declaration, a field split out of padding, a parameter the ROM shows),
keeping the owner's names. A stand-in written by a non-owner never wins over the owner's.

## How to reconcile code
- Compile with `make -k -j12 VERSION=us 2>&1 | grep -E "^(src|include)/.*:[0-9]+: " | grep -v warning`
  to see every error at once.
- "X::f redeclared as non-member function": a free declaration in a `tu_*.h` for a function
  that is now a method. `make -k ... | grep "redeclared as non-member" | python3 tools/drop_free_decls.py`
  removes those declarations; then make the callers call the method.
- Field or method names that differ: rename uses in the non-owner's code to the owner's names.
  Where two names are the same offset, the owner's name wins. Field types: if code needs a more
  specific type than the owner gives, a cast at the use is acceptable (the coordinator unifies
  types later); note it in `research/decomp/pass4_merge_notes.md` under the branch's heading.
- Virtual signatures: a subclass override must have exactly the base's parameter list or it adds
  a slot. When callers disagree about a virtual's parameters, the ROM decides (look at the
  callee's asm in `asm/us/{matchings,nonmatchings}/...`: does it read `$a1`/`$f14`?, and at the
  callers: do they set `$a1` before the `jalr`?). A matching function that cannot keep matching
  under the agreed signature is parked (`#ifdef NON_MATCHING` / `#else INCLUDE_ASM` / `#endif`
  with a `// differs:` comment and a row in `research/nonmatching/tiers.csv`).
- Never change a matching function's emitted code to make the merge compile, except by parking it
  as above. A cast or a renamed field does not change code; an added local or a different
  expression can.
- If the build mismatches, find what moved: `make VERSION=us verify` lists the differing ranges;
  dump the built symbols (`mips-linux-gnu-nm -S build/us/paperboy.us.elf`) and compare function
  starts/sizes with the atlas (`atlas/symbols.csv` us column) and the asm `nonmatching <f>, <size>`
  lines to find the first function whose size differs. A differing size is usually a missing
  constructor/destructor call (a class lost its ctor declaration) or a changed signature.
  Forgetting `python3 tools/sect_split.py` after the merge shifts a whole segment.

## Done means
1. No unmerged paths; no conflict markers anywhere (`git grep -n '^<<<<<<<\|^>>>>>>>'`).
2. `python3 tools/atlas/atlas.py gen && python3 tools/atlas/atlas.py lint` clean;
   `python3 tools/merge_resolve.py audit` reports 0 rows lost.
3. `make all-versions` prints `OK` for us and pal; `make lint` exits 0; `make check-nm` exits 0
   (check exit codes, not piped output).
4. `git add` only the paths the merge touched (`include src research docs config atlas tools`;
   never the untracked links or `build/`), then `git commit` (the merge message is prepared;
   keep it, and append a short paragraph naming the reconciliations you made). End with the
   line:
   `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`
5. Append to `research/decomp/pass4_merge_notes.md` under the branch's heading: casts added for the
   coordinator to unify later, functions you parked, anything you could not reconcile.

Do not rename atlas symbols, do not edit `CLAUDE.md`, do not touch other branches or worktrees,
never push. Report concisely: what you reconciled, what you parked (and why), the final commit.
