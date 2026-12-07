# src/seg2/tu_E7450 — GolBoundedEntity

## Summary
- Purpose: `GolBoundedEntity` (Lego Racers name, tentative; paperboy-n64
  `src/gol_bounded_entity.cpp`): a `GolOrientedEntity` holding a `GolBoundingVolume*` that it
  ray-tests in its local frame. It adds no virtuals, so it stores its base's vtable and has no
  `.rodata`/`.data`/`.bss` of its own.
- Strings: none.
- Data owned: none.
- Types: `GolBoundedEntity` in `include/types/gol_bounded_entity.h`.
- Versions: identical.

## TU boundary
- Cut from `tu_E5AB0` at ROM 0xE7450 (pal 0xE7650): that TU ends with deferred inline bodies
  (its parser's local destructor `func_8011F014` and the accessors `func_8011F030`…`F064`),
  which can't precede ordinary functions of the same TU. Ends at the pad `pad/seg2_8011F168`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8011F070` | transforms a segment into local space (`vfunc13`), ray-tests the volume | | matching | |
| `func_8011F118` | clears the volume pointer and `unk6C` | | matching | |
| `func_8011F124` | sets the volume pointer | | matching | |
| `__16GolBoundedEntity` | constructor | | matching | |

## Open questions
- None.
