# src/main/n64_material — N64Material, a material of a material set

## Summary
- Purpose: the two methods of `N64Material` (a `GolMaterial` element of `N64MaterialSet`,
  n64_material_set): unload (empty) and load (unloads first when flags bit 0 says loaded, then sets it).
- Data owned: none. Types: `N64Material` in `include/types/n64_material_set.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8002EB00` | unload: empty | `N64MaterialSet::vfunc4`, `func_8002EB08` | matching | |
| `func_8002EB08` | load: unload if loaded, mark loaded | `N64MaterialSet::vfunc7` | matching | |
