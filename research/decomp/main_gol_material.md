# src/main/gol_material — GolMaterial, a model material's render state

## Summary
- Purpose: `GolMaterial` (Lego Racers name, tentative): two RGBA colours, a flag word (0x50A694
  by default: blend, cull, z and texture bits), four state bytes (0x1C..0x1F) and an optional
  linked texture (`PeacockLinked`); export/import to a 0x14-byte record (`GolMaterialSettings`), the
  import adjusting the state for the render context's flags 0x80/0x100. The rest are flag and
  field accessors. Ported from paperboy-n64 `src/gol_material.cpp`.
- Data owned: `.rodata` `_vt.11GolMaterial` (only the destructor).
- Types: `include/types/gol_material.h` (`GolMaterial`, `Color4`, `PeacockLinked`,
  `GolMaterialSettings`, `GolRenderDeviceCaps`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `exportTo__11GolMaterialP19GolMaterialSettings` | export to a record | material table | matching | |
| `importFrom__11GolMaterialP19GolRenderDeviceCapsP19GolMaterialSettings` | import from a record, adjusted for the context | material table | matching | |
| `_._11GolMaterial`, `__11GolMaterial` | destructor, constructor (defaults) | | matching | |
| `func_80021148`…`getFlags__11GolMaterial` | flag tests, field get/set, colour copies | | matching | |
