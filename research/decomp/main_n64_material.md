# src/main/n64_material — N64Material, a material of a material set

## Summary
- Purpose: the two methods of `N64Material` (a `GolMaterial` element of `N64MaterialSet`,
  n64_material_set): unload (empty) and load (unloads first when flags bit 0 says loaded, then sets it).
- Data owned: none. Types: `N64Material` in `include/types/n64_material_set.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `unload__11N64Material` | unload: empty | `N64MaterialSet::vfunc4`, `load__11N64Material` | matching | |
| `load__11N64Material` | load: unload if loaded, mark loaded | `N64MaterialSet::vfunc7` | matching | |
