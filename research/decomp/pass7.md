# Pass 7: naming (phase 8)

Goal: descriptive names for the placeholders (`func_<vram>`, `Unk_<vram>` classes and their
helpers, `D_<vram>` objects, the nicknames left from paperboy-n64), then for the TUs, from the best
evidence available. Most names are `tentative` (behaviour, Lego Racers); `named` needs direct
evidence (a string that names the thing, SDK source).

Workers research and propose; they edit no code. The coordinator checks the proposals for
clashes and applies them with the atlas tools:

1. free functions and data: `atlas.py rename --map`;
2. methods: the method tool renames the identifier, drops the asm label and gives the row the
   compiler's mangled name;
3. virtual slots: the slot tool renames `vfuncN` in the root class, every override and every call
   site, and each override's row;
4. classes: `atlas.py class-rename` (helpers `Unk_X_Sub` follow their class unless named apart);
5. TUs: `atlas.py tu-rename --map`.

Then `reconcile && gen && lint && make all-versions` after each step.

## Assignments

Ranges in `atlas/tus.csv` order (game TUs), balanced on placeholder counts. TU owners:
`research/naming/pass7_tus.tsv`; class owners (the TU of the class's vtable, else constructor,
else its main user): `research/naming/pass7_owners.tsv`.

| Worker | TUs |
|---|---|
| M1 | `src/main/tu_7660` .. `src/main/tu_24A30` |
| M2 | `src/main/tu_25690` .. `src/main/tu_3D370` |
| M3 | `src/main/tu_3D5E0` .. `src/seg2/tu_8A720` |
| S1 | `src/seg2/tu_8AB10` .. `src/seg2/tu_9FDA0` |
| S2 | `src/seg2/tu_A1D70` .. `src/seg2/tu_B8300` |
| S3 | `src/seg2/tu_BA020` .. `src/seg2/tu_D0710` |
| S4 | `src/seg2/tu_D07B0` .. `src/seg2/tu_E3450` |
| S5 | `src/seg2/tu_E4490` .. `src/seg3/tu_FF910` |
| T1 | `src/seg3/tu_102110` .. `src/seg3/tu_110160` |

## Brief (each worker gets this, with its row)

You are worker `<W>` of pass 7, the naming pass of the Paperboy (N64) decomp, working read-only
in the main checkout beside eight other workers. You own the TUs of
your row in `research/naming/pass7_tus.tsv` and the classes of your row in
`research/naming/pass7_owners.tsv`. Your deliverable is one file,
`research/naming/pass7_<W>.tsv`: proposed names for the placeholders you own, each with its
evidence. You edit nothing else; the coordinator applies the names.

Setup and reading:
1. Read only. Run no builds and no compilers: no `make`, no splat, no `tools/m2c.py`,
   `compare_func.py` or `m2c_ctx.py`, no `wibo`; nine workers share one machine. The asm of
   every function is already in `asm/us/` (`nonmatchings/<tu>/<func>.s`, and `asm/us/*.s`).
   Use grep, reading files, `tools/atlas/atlas.py show`, and small Python scripts that only read.
   Do not spawn subagents. Do not run git commands that change anything; the coordinator commits.
   Scratch files go under `build/scratch/<W>/`.
2. Read `CLAUDE.md`, `atlas/README.md` (placeholders, descriptive names), and this file.
3. Evidence, strongest first:
   - strings the code uses: `research/strings/README.md`, the `.rodata` the function loads, the
     script vocabulary in seg2 `.rodata` (`VAR_*`, `S_*`, `AS_*`, `MS_*`, `EV_*`), file names
     and extensions (`.ceb`, `.cdb`, `.wdb`, `.mab`, `.scb`, ...), error messages;
   - SDK or library patterns;
   - Lego Racers (same engine): `research/pn64/` (paperboy-n64's class map and names), the
     existing `Gol*` classes;
   - behaviour: the per-TU notes `research/decomp/<seg>_<tu>.md` (summaries, the "What" and
     "Proposed name" columns), the C++ in `src/`, the class headers in `include/types/`, the
     asm, callers and callees (`tools/atlas/atlas.py show NAME`, `grep`).
4. Look up every name before proposing it: `tools/atlas/atlas.py show NEW` must find nothing,
   and `grep -rw NEW include src lib` must find nothing for a class, free function or global.

What to name (everything you own):
- every `func_<vram>` in your TUs (free functions and non-virtual methods);
- every virtual slot rooted in a class you own: `vfuncN` in the class that first declares it
  (walk the bases in `include/types/`); one name covers every override;
- every class you own: `Unk_<vram>`, its helpers (`Unk_<vram>_Sub`), nicknames left from
  paperboy-n64 (animal names such as `PossumInfo`, `ParrotDriver`);
- every `D_<vram>` in your TUs that is an object: a global, a table, an array, a string table,
  a static. Skip rows with scope `literal`, jump tables, and compiler-made local copies of
  vtables and destructors (scope `static` with a "local copy" note: they must keep placeholders);
- every TU you own, after the symbols: what the file holds.

The user wants best educated guesses: name everything whose role you understand, from behaviour
if that is all there is (`tentative`). Keep a placeholder only when you cannot say what it does
(a getter of a field nobody understands, an empty stub with no callers); list those at the end
of your report with what is known.

Output: `research/naming/pass7_<W>.tsv`, tab-separated, header
`kind	old	new	status	why`, one row per name:

| kind | old | new |
|---|---|---|
| `class` | `Unk_800D5E54`, `Unk_800D5E54_Port`, `PossumInfo` | PascalCase noun: `InputRouter` |
| `method` | `func_800D5914` (a non-virtual method: declared with its asm label) | camelCase verb, identifier only: `setMode` |
| `vslot` | `Unk_800B55D8::vfunc4` (the root class and its slot identifier) | camelCase: `updateAnalog` |
| `func` | `func_800D58D4` (a free function, `extern "C"`) | `Subsystem_Verb[Object]`: `Input_FindCode` |
| `data` | `D_80127700` | `gCamelCase` (global), `sCamelCase` (scope `static`): `gInputRouter` |
| `tu` | `src/seg2/tu_9D0B0` | same directory, snake_case: `src/seg2/input_router` |

- `status` is `tentative`, or `named` with direct evidence (a string that names it, SDK source).
- `why` is one short phrase of evidence: "draws the HUD's score digits", "Lego Racers name",
  "string \"Expected left curly\"".
- Style: follow the existing names (`GolFileParser::getFloat`, `GolNameTable::findByValue`,
  `GolStream::isCreateMode`, `vec3_normalize`). Engine classes in the `Gol*` family (bases and
  subclasses of the existing `Gol*` classes) take the `Gol` prefix; game classes do not. Helpers
  follow their class (`Unk_X_Port` becomes `<NewName>_Port`); give one a row only when it is a
  type in its own right. Do not reuse a name of a method in the class's bases unless it is that
  slot. TU names are unique project-wide and say what the file holds (`input_router`,
  `movie_events`); a TU that holds one class takes the class's name in snake_case.
- A name outside your ownership (a class you only use, a slot rooted elsewhere) goes in the TSV
  too, with `why` starting `cross:`; the owner's name wins a clash.
- Constructors, destructors and vtables follow their class: no rows for them.

Rules:
- No edits to code, headers, the atlas or notes; no renames; no commits. Write your TSV as you
  go (a TU at a time), so a stopped run leaves its work behind.
- Report at the end: the counts per kind (named / kept), the placeholders you kept and why, the
  `cross:` rows, any clash or doubt you noticed (two classes that look like one, a misnamed
  existing class), and names of fields that would make your method names read better (as
  suggestions only).
