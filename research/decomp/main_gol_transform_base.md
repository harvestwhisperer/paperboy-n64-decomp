# src/main/gol_transform_base — GolTransformBase

## Summary
- Purpose: `GolTransformBase` (Lego Racers name, tentative): a transform-tree node (parent,
  next sibling, first child) with 19 pure virtuals that `GolTransform` (`gol_transform`) implements.
- Data owned: `.rodata` `_vt.16GolTransformBase`, all `__pure_virtual`: the compiler's local
  copy (no key function), emitted because the constructor is here (scope `static`).
- Types: `GolTransformBase` in `include/types/gol_transform_base.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `removeChild__16GolTransformBaseP16GolTransformBase` | unlinks a child | | matching | |
| `addChild__16GolTransformBaseP16GolTransformBase` | pushes a child at the list head | | matching | |
| `__16GolTransformBase` | constructor | `GolTransform`'s | matching | |
