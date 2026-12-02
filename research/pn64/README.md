# paperboy-n64

[paperboy-n64](https://github.com/marijnvdwerf/paperboy-n64) is an earlier decomp of this game with the same compiler: about 1,200 game
functions written in matching C++ (`src/`), 84 classes in its headers (`include/`), and names
from Lego Racers (its commit 4d56b24, "Adopt Racers class names and file paths") and from
behaviour. Phase 7 ports that code into this project's TUs.

- `class_map.py` → `classes.tsv`: each paperboy-n64 class, its vtable/ctor/dtor (us), the TU
  holding its methods here, and its name here. Lego Racers and behaviour names stay (status
  `tentative`); nicknames (animals, `StructXX`, `ObjX`, `NodeN`, `Entry98`, `Clone`,
  `OtherBird`) become `Unk_<vtable vram>`, or of the constructor without a vtable; two classes
  with neither are anchored by hand (`ANCHOR`).
- `import_names.py` → `renames.tsv`, applied with `atlas.py rename --map`: vtables,
  constructors, destructors and methods with real names, as GCC 2.x mangled names with this
  project's class names (`_vt.6GolApp`, `__12Unk_80002B30`, `readAt__9GolStreamUlPvUlPl`), and
  `__pure_virtual`. Slot and address placeholders (`vfuncN`, `virtN`, `func_<vram>`) keep the
  atlas placeholder; the C++ declares them with asm labels (`atlas/README.md`).
