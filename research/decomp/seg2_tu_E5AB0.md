# src/seg2/tu_E5AB0 — Unk_800BCC90 (the .bdb BSP tree), then GolBoundedEntity

## Summary
- Purpose: two TUs in one range (see "TU boundary" below).
  1. `Unk_800BCC90` (vtable `_vt.12Unk_800BCC90`, 0x2C bytes): a BSP tree of the scene read from a text
     or binary `.bdb` file (`vfunc2`): token 0x27 the nodes (`func_8011D8B0`: 0x28 a split
     plane with parent/front/back indices, 0x29 a leaf with a bounding-box index and a
     visible-leaf range), 0x2A the leaf bounding boxes (six floats, `func_8011DAF0`), 0x2B the
     visible-leaf index list (`func_8011EEC4`). The culling functions find the leaf a point is
     in (marking each split's side with the pass number `pass`), then walk back up and down the
     other sides that pass a test, linking leaves into a front-to-back list through the leaf
     part of the node (offset 4: next/prev at 0xC/0x10, clip flag at 0x1A): `func_8011DC28` for a
     frustum (near-plane corners, and `func_800292D0` per leaf box; with a visible-leaf list it
     uses `func_8011ED0C` instead), `func_8011E138` for a second point, `func_8011E3E0` for a
     sphere, `func_8011E684`/`func_8011E974` for a set of points. `func_8011EC74` mirrors it in
     y. The arrays come from the heap `D_801295A0` selects (`func_8011EC68`). Constructed by
     `tu_39890`/`tu_3C030` (`new` of 0x2C bytes); `tu_318E0`'s `N64RenderContext::vfunc36`
     culls an `Unk_800316E4`'s tree (its `unk84`) with `func_8011DC28`.
  2. `GolBoundedEntity` (Lego Racers name, tentative; paperboy-n64 `src/gol_bounded_entity.cpp`):
     a `GolOrientedEntity` holding a `GolBoundingVolume*` that it ray-tests in its local frame.
- Strings: `""` (assert), `".bdb"`.
- Data owned: `.rodata` `D_800BCBD0` (`""`), `.bdb`, the compiler's local copy of
  `_vt.12Unk_80001910` (`D_800BCBE0`), `_vt.12Unk_800BCC90` (atlas `_vt.12Unk_800BCC90`); `.data`
  `D_801295A0` (`-1`; `extern` while stubs remain).
- Types: `Unk_800BCC90`, `Unk_800BCC90_Node`, `Unk_800BCC90_Leaf`, `Unk_800BCC90_Bound` in
  `include/types/unk_800BCC90.h`; `GolBoundedEntity` in `include/types/gol_bounded_entity.h`.
- Versions: identical.

## TU boundary
- The ROM order is: `Unk_800BCC90`'s ordinary functions, then `func_8011F014` (the compiler's
  local `_._12Unk_80001910`, emitted after the ordinary bodies) and the accessors
  `func_8011F030`…`func_8011F064`, then `GolBoundedEntity`'s ordinary functions. A deferred
  body can't precede ordinary ones of the same TU, so `GolBoundedEntity` starts a new TU at
  ROM 0xE7450 (`func_8011F070`; pal 0xE7650), with no `.rodata`/`.data` of its own. Without the
  cut, `vfunc2` (which constructs the text parser) stays asm and `func_8011F014` an
  `INCLUDE_ASM` stub, and the accessors are ordinary definitions.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011D6D0` | `vfunc2`: read from a file | vtable | NON_MATCHING tier 1 (matches alone; needs the TU cut) | |
| `func_8011D8B0` | read the nodes | `vfunc2` | matching | |
| `func_8011DAF0` | read the leaf boxes | `vfunc2` | matching | |
| `func_8011DC28` | frustum cull into a leaf list | `tu_318E0` | NON_MATCHING tier 3 (draft) | |
| `func_8011E138` | cull by a second point | | NON_MATCHING tier 3 | |
| `func_8011E3E0` | cull by a sphere | | NON_MATCHING tier 3 | |
| `func_8011E684`, `func_8011E974` | cull by a point set (into `first`/`last` / out parameters) | | NON_MATCHING tier 3 | |
| `func_8011EC68` | sets the heap id | `tu_7FE0` | matching | |
| `func_8011EC74` | mirror in y | `tu_E5930` | matching | |
| `func_8011ED0C` | frustum cull through the leaf's visible-leaf list | `func_8011DC28` | NON_MATCHING tier 1 | |
| `func_8011EE50` | `vfunc3`: free everything | vtable, destructor | matching | |
| `func_8011EEC4` | read the visible-leaf list | `vfunc2` | matching | |
| `_._12Unk_800BCC90` | destructor | vtable | matching | `_._12Unk_800BCC90` |
| `__12Unk_800BCC90` | constructor | `tu_39890`, `tu_3C030` | matching | `__12Unk_800BCC90` |
| `func_8011F014` | local copy of `Unk_80001910`'s implicit destructor | local vtable | asm (stub until the cut) | (static) |
| `func_8011F030`…`func_8011F064` | accessors: last, first, node `i`, node count, has nodes | | matching | |
| `func_8011F070` | transforms a segment into local space (`vfunc13`), ray-tests the volume | | matching | |
| `func_8011F118` | clears the volume pointer and `unk6C` | | matching | |
| `func_8011F124` | sets the volume pointer | | matching | |
| `__16GolBoundedEntity` | constructor | | matching | |

## Open questions
- The traversal drafts follow the asm's control flow but are unverified (tier 3); their side
  tests (the strictness of the comparisons, which point set index the loops start at) need a
  closer reading when they are matched.

## Reported to the coordinator
- TU cut: `tu_E5AB0` at ROM 0xE7450 (`func_8011F070`), `GolBoundedEntity`.
- Renames (auto): `_vt.12Unk_800BCC90 -> _vt.12Unk_800BCC90`, `_._12Unk_800BCC90 -> _._12Unk_800BCC90`,
  `__12Unk_800BCC90 -> __12Unk_800BCC90`; `D_800BCBE0`, `func_8011F014` scope `static`.
- `Unk_8011DC28_Node` (`types/render/gol_render_device.h`) is `Unk_800BCC90_Leaf`, and
  `Unk_800300CC` (`types/unk_80002C58.h`: a count and 0x20-byte items) is `Unk_800BCC90`
  (`nodeCount`, `nodes`): `tu_318E0` passes the same tree to both.
- `tu_E5AB0.h`'s `extern "C" func_8011DC28(void*, ...)` is gone (it collided with the method in
  the drafts); `tu_318E0.cpp`'s `NON_MATCHING` draft of `vfunc36` now calls
  `((Unk_800BCC90*)tree)->func_8011DC28(...)` and includes `types/unk_800BCC90.h`.
