# src/main/cmb_model_part_data — CmbModelPartData, a model part's parsed parameters

## Summary
- Purpose: `CmbModelPartData` (Lego Racers name, tentative): a model part's speed, two vectors,
  flags, a 16-bit pair (0x24/0x26, the second a wrap limit) and a position, read from a text
  file with `GolFileParser` tokens 0x2B..0x32. Ported from paperboy-n64
  `src/cmb_model_part_data.cpp`.
- Data owned: `.rodata` the jump table of `read`'s switch (`jtbl_80000EB0`), the literals
  `0.001f` (`D_80000ED0`) and `5e36f` (`D_80000ED4`), all compiler-made (scope `literal`), then
  junk (`pad/main_80000ED8`).
- Types: `CmbModelPartData` (`include/types/cmb_model_part_data.h`), no vtable.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `read__16CmbModelPartDataP13GolFileParser` | parses `{ token value ... }` | | matching | |
| `setPos__16CmbModelPartDataPf` | copies a vec3 into `pos` | | matching | |
| `getPos__16CmbModelPartDataPf` | copies `pos` out | | matching | |
| `wrapValue__16CmbModelPartDataf` | value modulo `field26` | | matching | |
| `__16CmbModelPartData` | constructor: zeros, `vec2[3] = 5e36` | | matching | |
