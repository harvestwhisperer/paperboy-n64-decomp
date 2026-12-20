# Atlas

The atlas is the **single source of truth** for symbol names and addresses and TU boundaries,
across all versions. Code in `src/`, the splat symbol files, and every session or subagent read
from it; nothing else defines these things. Types and prototypes live in headers with the same
one-definition rule (below): shared types in `include/types/`, a TU's prototypes and exported
globals in `<tu>.h` next to its source.

| File | Holds | Edited by |
|---|---|---|
| `symbols.csv` | every named or mapped function/global, with its address in each version | hand (rows) / `atlas.py rename` (names) |
| `tus.csv` | every translation unit and its ROM `.text` range in each version | `tools/tu_split.py` (cuts), hand (status, notes) |
| `renames.csv` | append-only journal of every symbol and TU rename (`date,old,new,reason`) | `atlas.py rename` / `tu-rename` only |

Rows are seeded by `tools/version_map.py pal --apply` (functions) and `tools/data_map.py --apply`
(data labels; run after version_map, with both versions split and built). Both add rows and fill
blank addresses; `version_map.py pal --apply --prune` also deletes placeholder function rows that
are no function start any more. Run them again after any change that moves function starts, then
`atlas.py gen` and `make all-versions`, until they change nothing. Library rows come from
`tools/lib_text.py` (`research/libs/`).

Generated from the atlas (never edit): `config/<ver>/symbol_addrs.txt` (`atlas.py gen`, also run
by `make split`).

## Tool

```
tools/atlas/atlas.py show <name|0xADDR>     look up before naming or declaring anything
tools/atlas/atlas.py gen                    regenerate config/<ver>/symbol_addrs.txt
tools/atlas/atlas.py lint                   must pass before committing
tools/atlas/atlas.py rename OLD NEW "why" [--tentative]
                                            rename + journal + rewrite src/ lib/ boot/ include/ docs/ research/
tools/atlas/atlas.py rename --map FILE      many at once: TSV `old new status why` (status named|tentative|lib)
tools/atlas/atlas.py tu-rename OLD NEW "why"  rename a TU id (journaled too); or tu-rename --map FILE (TSV `old new why`)
tools/atlas/atlas.py reconcile              re-apply all journaled renames (fixes stale references after merges)
tools/atlas/method_rename.py MAP           name C++ methods (`method func_X newName`) and virtual slots
                                            (`vslot Root::vfuncN newName`): renames the identifier in the
                                            C++ (overrides and call sites too), drops the asm labels, and
                                            gives each row the mangled name the compiler reports (-gstabs+)
tools/atlas/sync_mangled.py "why" [--map MAP] [--apply]
                                            after parameter types or method names changed in the C++: gives the rows the
                                            names in the compiled objects (MAP: what tools/field_rename.py applied)
tools/atlas/atlas.py absorb BASE SIZE [ELEM ...]  make BASE one object of SIZE bytes: delete the rows of the
                                            labels inside it (same offset in every version); then the C uses its fields
```

## `symbols.csv`

Columns: `name,kind,seg,us,pal,size,tu,scope,status,notes`

- **name** — unique across the whole project. One row per function/global *across versions*.
  It is the **linker symbol**: game code is C++, so a C++ function or global is named by its SN
  (cfront-style) mangled name (`Update__6Playerl`, `__4Heapi` constructor, `_._4Heap` destructor,
  `_vt.4Heap` vtable), which may contain `.` and `$`. Library C code keeps plain names.
- **kind** — `func`, `text` (a non-function label in `.text`: the start of an RSP microcode
  `textbin`), `data`, `rodata`, `bss`, or `const`: an address that code builds with
  `%hi/%lo` but uses as a plain number (e.g. a cache-loop bound). `gen` emits it with
  `ignore:true`, so splat never makes a label there. Name: `addr_<vram>`, the library's name
  for a weak alias (`sinf` = `__sinf`), or a linker-style name (`seg2_DTORS_START`): a const at
  a label's address is only defined in `const_syms.ld`, never given to splat. Prefer one of the next
  two kinds, whose value follows the object or segment. `end`: the label after the last byte of a
  binary object (`rspbootTextEnd`; tu = the object's); `gen` gives it to splat as the object's
  `name_end:`, so it is defined in the object. `segsym`: a segment
  symbol the splat linker script defines (`seg3_ROM_START`, `seg2_VRAM`) that code builds with `%hi/%lo`
  (DMA sources); `gen` emits it with `absolute:True`, so splat names it and leaves its definition
  to the linker script.
- **seg** — blank. The code segments (`main`, `seg2`, `seg3`) have disjoint vram, so an address is
  unique per version; the column stays for a segment that would share vram (`gen` emits it as
  splat `segment:`).
- **us / pal** — vram in hex without `0x`; blank = absent in that version (dropped or added).
- **size** — optional hex (`0x40`); emitted as splat `size:`. One value for every version: leave it
  blank for an object whose size differs between versions. A label inside an object (a field or element splat split out) is not a row of its
  own: `atlas.py absorb` folds it into the object, and splat then writes `BASE + off`.
- **tu** — id from `tus.csv`. Functions: the TU whose range holds them. `.rodata`: the TU that
  references it (certain). `.data`: inferred owner (object order + references,
  `tools/tu_owner.py`); blank where unknown (the label then belongs to the TU of the label
  before it). `.bss`: from the library objects (`tools/bss_lib.py`) or the same
  inferred assignment (`tools/tu_owner.py`). This column decides the per-TU `.rodata`/`.data`/`.bss` pieces in the configs
  (`tools/sect_split.py`), which also adds `D_<vram>` rows for object starts that lie before an
  object's first referenced label.
- **scope** — `static` (file-local) or `global`; blank until known. A global in `.bss` is a common
  (tentative definition): it lies in the `.bss` of the first object that declares it. `gen` groups
  `.bss` in `symbol_addrs.txt` by it. `literal`: a `rodata` row that is a compiler-placed literal
  (a string or float constant the C writes as a literal). Splat still labels it, and `gen` also
  defines it in `const_syms.ld`, so asm still built (parked functions) reaches it by its label
  while the C emits the literal. Name: `D_<vram>`; no C may name it (lint).
- **status** — `lib` (library, name from SDK/source), `named` (descriptive name backed by direct
  evidence: the function's own message, a file-name string, library source), `tentative` (name from
  behaviour, an SDK pattern or a related project such as Lego Racers; revisit when better evidence
  appears),
  `auto` (placeholder, mapped but not understood).
- **notes** — one short phrase of evidence or purpose. No prose; longer research goes in `docs/`.

### Placeholder names

- A function/global present in us: `func_<us vram>` / `D_<us vram>`, used for **all** versions
  (the pal column carries its own address).
- Jump tables: `jtbl_<us vram>`.
- Present only in pal: `func_pal_<vram>`, `D_pal_<vram>`, `jtbl_pal_<vram>`. The version tag
  prevents collisions with a different us symbol at the same address.
- A placeholder stays a placeholder when the code turns out to be a C++ method: the mangled name
  comes with the class and method names, and both need evidence. The C++ declares such a method
  with an asm label that keeps the atlas name, and uses the placeholder as its identifier:
  `virtual void func_8000C660() asm("func_8000C660");`, defined as
  `void Unk_800009F0::func_8000C660() {}` (cc1pln64 honours asm labels on methods and in the
  vtables it emits). Constructors and destructors take their mangled names with the class's
  name (`__12Unk_800009F0`, `_._12Unk_800009F0`; a destructor cannot carry an asm label), and
  so does the vtable (`_vt.12Unk_800009F0`). `atlas.py rename` keeps such names `auto`.
  Once a method is named, its row takes the mangled name and the asm label goes. `tools/atlas/method_rename.py`
  does both.
### Descriptive names

- Library code, and game code taken from a library or SDK sample: the library's own spelling
  (`osCreateThread`, libgte `SetRotMatrix`, the SDK sample's `boot`/`idle`/`mainproc`).
- Game code (C++): classes in PascalCase nouns (`GolFileParser`, `InputRouter`); engine classes
  in the `Gol*` family (bases and subclasses of the Lego Racers engine classes) keep the `Gol`
  prefix, the N64 back end's take `N64`, game classes take none. Methods and virtual slots in
  camelCase verbs (`GolFileParser::getFloat`, `setMode`); the atlas row holds the mangled name
  the compiler gives that declaration. A free function is `Subsystem_Verb[Object]`
  (`BspTree_SetHeapId`; the math helpers keep `vec3_normalize`). Globals are `gCamelCase`,
  file-local statics `sCamelCase`. A TU named from its contents is `<seg>/<snake_case>` (the
  class it holds: `src/seg2/input_router`). Class names from Lego Racers (same engine) are
  `tentative` until this game's code confirms them; so are names inferred from behaviour.
- Unknown classes: `Unk_<us vram of the vtable>` (or of the constructor when there is no vtable).
  No other invented names. Where neither is known: a class known only from local vtable copies
  takes the first copy's vram (`Unk_80000AE0`); an interface seen only through pointers, the
  first function that uses it (`Unk_8000C780`); a base that only places the vptr before its one
  known subclass's data, the subclass's name plus `_Base` (`Unk_80004028_Base`); a helper struct
  of an unknown class, the class's name plus a word for what it holds (`Unk_80003978_Vertex`,
  else `_Sub`). `research/pn64/classes.tsv` lists the anchors.
- Unnamed virtual methods are `vfunc<N>` in the C++ (paperboy-n64's numbering, which is not
  always the slot index); every class's asm label gives its own function for that slot.
- Never derive a descriptive name from a guess. Prefer the placeholder to a plausible-but-unproven
  name; record partial evidence in `notes`.

## `tus.csv`

Columns: `tu,category,us,pal,status,notes`

- **tu** — the TU's source path from the repo root, without extension; it is also the splat
  subsegment name in every config. `src/...` = game code,
  `lib/<lib>/src/...` = libraries, `boot/...` = the entry stub, `pad/...` = linker padding
  (junk bytes kept as `textbin`, named `pad/<segment>_<us vram>`). The file is `<tu>.c` for `c`
  subsegments, `<tu>.cpp` for `cpp`, and `<tu>.s` for `hasm` (hand-written asm, committed);
  generated `asm` TUs have no source yet. Use the original file name when known (a `__FILE__` string, library source);
  otherwise `<dir>/tu_<us .text rom offset, 5 hex digits>`, or a descriptive name backed by evidence
  (strings, behaviour, a related project), recorded in the journal and in `notes` ("tentative: ..."
  when weaker than a file-name string). Coarse blocks not yet cut are `src/main_text`,
  `src/text_<us vram>`, `src/seg2_text`, `src/seg3_text`. Rename only with `atlas.py tu-rename OLD NEW "why"`
  (journaled in `renames.csv`; moves the source, rewrites configs, docs and `INCLUDE_ASM` folders).
- **us / pal** — `.text` ROM range `START-END` (hex). Blank = TU absent in that version.
  A data-only object has an empty range at its place in link order (`9EB30-9EB30`).
  Must agree with the splat configs: `atlas.py tus [--fix]`, also enforced by `atlas.py lint`.
  A TU linked out of us order in another version says so in **notes**, `moved in <ver>: ...`
  (checked by `tus`/`lint`).
- **category** — `boot`, `pad`, `coarse`, `game`, `lib/<lib>`, `rsp` (microcode `textbin`), `link`
  (linker-built lists). Data-only TUs have no `.text` range: the `pad/` pieces after a library
  object's `.rodata`/`.data`/`.bss`, a library's commons blocks (`lib/<lib>/commons/<object>`,
  category `lib/<lib>`), both written by `tools/lib_syms.py`; data-only archive members
  (`vitbl`, `libm_vals`) have an empty range at their place in link order.
- **status** — `coarse` (block not yet split into TUs), `candidate` (boundaries/identity
  unconfirmed), `split` (boundaries confirmed), `lib` (identified library object).

## Headers

- `include/types/<topic>.h` — the only class/struct/union/enum/typedef definitions, grouped by subsystem.
  A new type, named or `Unk_<vram>`, goes in the topic header of the subsystem that uses it;
  each header includes the ones it needs.
- `<tu>.h` next to the TU's source — the only prototypes of a TU's non-static functions, and its
  exported globals (for a class's methods, the class body in `include/types/` is their declaration).
  Included by path from the repo root: `#include "src/<tu>.h"`,
  `#include "types/<topic>.h"`.
- `include/macros.h` — `SIZE_ASSERT`, `OFFSET_ASSERT`, `ARRAY_COUNT`.
- Vendored library source (`lib/<lib>/src`) keeps its own headers as released; game code includes
  them for that library's types and prototypes.

Conventions:

- Unknown fields: `unk_<hex offset>`; unknown gaps: `u8 pad_<hex offset>[n]`.
- Every struct whose size is known gets `SIZE_ASSERT(Type, 0xNN);` right after it.
- Unnamed struct types: `Unk_<us vram of a representative global or function>`.
- Differences between versions: `#if defined(VERSION_PAL)` around the differing members, the
  same as in `src/` (see CLAUDE.md). A layout change across versions is still one definition.
- `.c`/`.cpp` files may hold `static` functions and file-local data, but no class/struct/union/enum
  bodies and no `extern` prototypes (`atlas.py lint` enforces this for `src/`).

## Changing the atlas

1. Look first: `atlas.py show`, and grep `include/types` for the type. Extend an existing
   definition instead of creating a parallel one.
2. Renames go through `atlas.py rename` / `tu-rename`, never by hand, so the journal stays
   complete and a wrong name can be renamed again cleanly (`reconcile` follows chains).
3. Struct layout changes are made in the one header that defines the struct; then fix users in
   the same change.
4. Run `atlas.py lint` and `make all-versions` (all versions must still match).
5. A row proven not to be a symbol (e.g. a local branch label in hand-written asm, a padding
   "function") is deleted outright, not renamed; say why in the commit message.

## Parallel sessions and subagents

- Anyone may read the atlas at any time and must use it rather than inventing local definitions.
- Workers (subagents, parallel sessions) may **add** rows and headers for symbols/types nobody
  has defined yet, and append evidence to `notes`.
- **Renames and changes to an existing struct layout** are made by one session at a time (the
  coordinating session, or a worker explicitly given ownership of that type/TU). Workers that
  need such a change report it (old → new, evidence) instead of making it.
- After merging work from several workers: `atlas.py reconcile`, `atlas.py gen`,
  `atlas.py lint`, `make all-versions`. Reconcile rewrites any reference to a journaled old name.
- Conflicting evidence about a name or type is resolved before either version lands; record
  the unresolved question in `notes` and keep the placeholder name meanwhile.
