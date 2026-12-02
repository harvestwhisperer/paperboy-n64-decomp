# src/main/tu_2F700 — Unk_80002C28, a material of a material set

## Summary
- Purpose: the two methods of `Unk_80002C28` (a `GolMaterial` element of `Unk_80002BC8`,
  tu_2F430): unload (empty) and load (unloads first when flags bit 0 says loaded, then sets it).
- Data owned: none. Types: `Unk_80002C28` in `include/types/unk_80002BC8.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8002EB00` | unload: empty | `Unk_80002BC8::vfunc4`, `func_8002EB08` | matching | |
| `func_8002EB08` | load: unload if loaded, mark loaded | `Unk_80002BC8::vfunc7` | matching | |
