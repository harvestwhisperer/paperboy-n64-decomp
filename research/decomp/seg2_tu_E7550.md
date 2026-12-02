# src/seg2/tu_E7550 — GolBoundingVolume

## Summary
- Purpose: `GolBoundingVolume` (Lego Racers name, tentative; paperboy-n64
  `src/gol_bounding_volume.cpp`), a BSP collision volume: nodes (plane + face range + two
  children, `0xFFFF` solid / `0xFFFE` empty leaf), faces (three vertex indices + material),
  a vertex array (`GdbVertexArray`) and a material table. `vfunc2` loads it from a text or
  binary (`.bvb`) file; `func_8011F7B4` ray-tests a segment with an explicit stack,
  `func_80120344` resolves the hit face and plane, `func_8012021C` tests a point,
  `func_8011FF88` measures the tree depth for the stack, `func_801200B0` mirrors it in y.
- Strings: `""` (the assert message after a failed `new`), `".bvb"`.
- Data owned: `.rodata` the two strings, the compiler's local copy of `_vt.12Unk_80001910`
  (`D_800BCCC0`, static), `_vt.17GolBoundingVolume`, the literal `1/2^30`, then junk
  (`pad/seg2_800BCD94`); `.data` `D_801295B0` (allocation heap id, `-1`), then junk
  (`pad/seg2_801295B4`); `.bss` four static scratch vectors (`D_80129650`…`D_80129680`).
  A TU with no `INCLUDE_ASM` left takes `.data`/`.bss` from its object (`tools/sect_split.py`),
  so they are defined in the C++ here.
- Types: `BspNode`, `BspFace`, `TriData`, `BspStackEntry` moved from paperboy-n64's `.cpp`
  into `include/types/gol_bounding_volume.h`; the text parser `Unk_80001910` and its base
  `Unk_800400C0` (paperboy-n64 `JabiruParrot`/`OtherBird`) in the new
  `include/types/unk_800400C0.h`: the local vtable here equals `_vt.12Unk_80001910` but for
  the destructor slot (each TU's own copy), so paperboy-n64's Lorikeet, Rosella, Corella and
  JabiruParrot are one class.
- Calls `func_800079A8` (paperboy-n64 `__assert`; new atlas row, `src/main/tu_7FE0.h`),
  `func_8004B3BC`/`func_8004B390` (select/restore the heap, `src/main/tu_4BF70.h`),
  `func_8000EA58` (point-in-triangle) and `func_8000FC48` (normalize).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011F170` | `vfunc2`: load from a file (tokens 0x27 materials, 0x34 vertices, 0x2D faces, 0x8B/0x8E nodes) | vtable | matching | |
| `func_8011F404`, `func_8011F5F4` | read the nodes (float / fixed-point normals) | `vfunc2` | matching | |
| `func_8011F7B4` | segment ray test | `GolBoundedEntity::func_8011F070` | matching | |
| `func_8011FF88` | tree depth | `vfunc2` | matching | |
| `func_801200B0` | mirrors nodes, vertices and winding in y | | matching | |
| `func_8012016C` | sets the allocation heap | | matching | |
| `func_80120178`…`func_80120200` | `BspNode::dot`/`getNormal`/`setNormalFromInt`/`setNormal` (static copies) | | matching | |
| `func_8012021C` | point inside test | | matching | |
| `func_80120344` | hit point, face and plane of a crossing | `func_8011F7B4` | matching | |
| `func_8012084C`, `func_80120954` | read the faces / the vertex array | `vfunc2` | matching | |
| `func_80120A04` | `vfunc3`: frees everything | vtable, destructor | matching | |
| `func_80120AD0` | clears the fields | constructor | matching | |
| `_._17GolBoundingVolume`, `__17GolBoundingVolume` | destructor, constructor | | matching | |
| `func_80120B94` | local copy of `Unk_80001910`'s implicit destructor | local vtable | matching | |
| `func_80120BB0`…`func_80120BDC` | accessors | | matching | |

## Reported to the coordinator
- New row `func_800079A8` (tu_7FE0): a function splat had folded into `func_800078DC`; it
  regenerates `src/main/tu_7FE0.cpp`'s stubs. paperboy-n64 names it `__assert`.
- `include/types/unk_800400C0.h` is new; W6's TUs (`tu_21010`, `tu_21F80`, `tu_23450`) use the
  same two classes.
