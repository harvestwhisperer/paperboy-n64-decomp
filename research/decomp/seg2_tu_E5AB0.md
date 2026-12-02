# src/seg2/tu_E5AB0 — unknown code, then GolBoundedEntity

## Summary
- Purpose: 22 functions paperboy-n64 left as asm (`func_8011D6D0`…`func_8011F064`; its
  `0xE5AB0` asm block), then `GolBoundedEntity` (Lego Racers name, tentative; paperboy-n64
  `src/gol_bounded_entity.cpp`): a `GolOrientedEntity` holding a `GolBoundingVolume*` that it
  ray-tests in its local frame.
- Data owned: `.rodata` `D_800BCBD0`, `D_800BCBD4`, `D_800BCBE0`, `D_800BCC90` (used by the
  asm functions); `.data` `D_801295A0`.
- Types: `GolBoundedEntity` in `include/types/gol_bounded_entity.h` (moved out of paperboy-n64's
  `.cpp`). It declares no virtuals of its own: its constructor stores `_vt.17GolOrientedEntity`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011D6D0`…`func_8011F064` | unknown (asm in paperboy-n64 too) | `func_8011EC68`: `tu_7FE0` | asm | |
| `func_8011F070` | transforms a segment into local space (`vfunc13`), ray-tests the volume | | matching | |
| `func_8011F118` | clears the volume pointer and `unk6C` | | matching | |
| `func_8011F124` | sets the volume pointer | | matching | |
| `__16GolBoundedEntity` | constructor | | matching | |

## Open questions
- Whether the asm block before `func_8011F070` is a separate TU: no junk pad between them.
