# paperboy-n64

[paperboy-n64](https://github.com/marijnvdwerf/paperboy-n64) is an earlier decomp of this game with the same compiler: about 1,200 game
functions written in matching C++ (`src/`), 84 classes in its headers (`include/`), and names
from Lego Racers (its commit 4d56b24, "Adopt Racers class names and file paths") and from
behaviour. Phase 7 ports that code into this project's TUs.

Where the Lego Racers names (`Gol*`, `Gdb*`, `Cmb*`) come from: not the Lego Racers N64 decomp
([lego-racers](https://github.com/marijnvdwerf/lego-racers), the same author as paperboy-n64's
4d56b24). None of its branches has them (fetched 2026-12-02: `main` 2025-01-05, `clean/names`
2025-02-23, `splat` 2022-12-05; its classes are descriptive, `FolderNode`, `RenderClass`).
paperboy-n64 cross-checked against a Windows build of the same engine ("the PC exe", MSVC6, in
Ghidra: `tools/jabiru_sim.py`, `.claude/skills/n64-cpp-emission/references/emission-model.md`),
so the names most likely come from the Lego Racers PC executable; no copy of it was at
hand, so they stay `tentative`. The shared engine itself is evidenced: both N64 ROMs load
`.GDB` files (Paperboy `ETEXT.GDB`, `IPAPER.GDB`; Lego Racers `TEXT01.GDB`, `GOLD.GDB`), the
format family of the `Gdb*` classes.

- `class_map.py` → `classes.tsv`: each paperboy-n64 class, its vtable/ctor/dtor (us), the TU
  holding its methods here, and its name here. Lego Racers and behaviour names stay (status
  `tentative`); nicknames (animals, `StructXX`, `ObjX`, `NodeN`, `Entry98`, `Clone`,
  `OtherBird`) become `Unk_<vtable vram>`, or of the constructor without a vtable; two classes
  with neither are anchored by hand (`ANCHOR`).
- `import_names.py` → `renames.tsv`, applied with `atlas.py rename --map`: vtables,
  constructors, destructors and methods with real names, as GCC 2.x mangled names with this
  project's class names (`_vt.6GolApp`, `__19N64ColorVertexArray`, `readAt__9GolStreamUlPvUlPl`), and
  `__pure_virtual`. Slot and address placeholders (`vfuncN`, `virtN`, `func_<vram>`) keep the
  atlas placeholder; the C++ declares them with asm labels (`atlas/README.md`).
- `port_headers.py [--write]` → `include/types/`: paperboy-n64's headers with these names, one per
  paperboy-n64 header (a nickname class's header is `unk_<vram>.h`), `structs.h` split into
  topic headers (`app.h`, `audio.h`, `render/draw_state.h`, `gol_file_source.h`,
  `game_session_base.h`). Placeholder methods get asm labels from the ROM: a class's vtable slots,
  counted through the hierarchy (overrides keep their base's slot), else paperboy-n64's
  addresses. It checks every class's declared slots against its vtable and lists the slot that
  overrides a base destructor (`dtor_renames.tsv`, applied). `FIXUPS` corrects paperboy-n64
  where the ROM disagrees: missing destructors and slots, a pure base filled by its subclass,
  the 0xCD50-byte `N64RenderContext`. A vtable that ends 8 bytes before a 0x10 boundary carries
  one junk entry (a stale copy of another slot): not a slot.
- The generated headers are now hand-maintained: workers report layout changes, the coordinator
  edits `include/types/` directly.

