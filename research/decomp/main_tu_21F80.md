# src/main/tu_21F80 — GolModelMaterialTable, a model's material list

## Summary
- Purpose: `GolModelMaterialTable` (Lego Racers name, tentative): the render device, a count
  and a heap array of `GolMaterial*`, filled by looking materials up by their 8-character name
  in the render device (`func_800264FC`), from a `.gdb` binary file (`GolBinParser`) or a text
  file (`Unk_80001A10`, paperboy-n64's Rosella). Ported from paperboy-n64
  `src/gol_model_material_table.cpp`.
- Strings: `".gdb"` (binary material file extension), `": Material assignment failed"` (appended
  to the missing name before the assert), `""` (assert message).
- Data owned: `.rodata` `""` and `".gdb"` (literals), `D_800019EC` (the failure message, still an
  `INCLUDE_RODATA`: as a literal the compiler would place it before `".gdb"`, at its first use
  in `func_80021380`), the local copy of `_vt.12Unk_80001A10`; `.data` `D_80070B10` (heap id,
  initially -1; defined in the C), then padding (`pad/main_80070B14`).
- Types: `include/types/gol_model_material_table.h`, `Unk_80001A10` in
  `include/types/unk_800400C0.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80021380` | parse `[ name ... ]` and look each material up | | matching | |
| `func_8002151C` | static: sets `D_80070B10` | | matching | |
| `func_80021528` | sets entry i | | matching | |
| `func_8002153C` | sets entry i by name | | matching | |
| `func_800215DC` | index of a material by name, or -1 | | matching | |
| `func_80021680` | frees the array | | matching | |
| `func_800216C0` | load from a file (binary or text) | | matching | |
| `func_80021808` | allocate `count` empty entries | | matching | |
| `_._21GolModelMaterialTable`, `__21GolModelMaterialTable` | destructor, constructor | | matching | |
| `_._12Unk_80001A10` | local copy of the text parser's implicit destructor | local vtable | matching | |

## Open questions
- How the original source placed `": Material assignment failed"` after `".gdb"` (a literal at
  its first use comes first; a file-scope `static const char[]` too).
