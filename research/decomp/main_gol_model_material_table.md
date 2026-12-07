# src/main/gol_model_material_table — GolModelMaterialTable, a model's material list

## Summary
- Purpose: `GolModelMaterialTable` (Lego Racers name, tentative): the render device, a count
  and a heap array of `GolMaterial*`, filled by looking materials up by their 8-character name
  in the render device (`findMaterial__15GolRenderDevicePCc`), from a `.gdb` binary file (`GolBinParser`) or a text
  file (`GolMaterialTextParser`, paperboy-n64's Rosella). Ported from paperboy-n64
  `src/gol_model_material_table.cpp`.
- Strings: `".gdb"` (binary material file extension), `": Material assignment failed"` (appended
  to the missing name before the assert), `""` (assert message).
- Data owned: `.rodata` `""` and `".gdb"` (literals), `sMaterialAssignFailed` (the failure message, still an
  `INCLUDE_RODATA`: as a literal the compiler would place it before `".gdb"`, at its first use
  in `read__21GolModelMaterialTableP15GolRenderDeviceP13GolFileParser`), the local copy of `_vt.21GolMaterialTextParser`; `.data` `gMaterialTableHeap` (heap id,
  initially -1; defined in the C), then padding (`pad/main_80070B14`).
- Types: `include/types/gol_model_material_table.h`, `GolMaterialTextParser` in
  `include/types/gol_text_parser.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `read__21GolModelMaterialTableP15GolRenderDeviceP13GolFileParser` | parse `[ name ... ]` and look each material up | | matching | |
| `setHeap__21GolModelMaterialTablel` | static: sets `gMaterialTableHeap` | | matching | |
| `setMaterial__21GolModelMaterialTablelP11GolMaterial` | sets entry i | | matching | |
| `setMaterialByName__21GolModelMaterialTablelPCc` | sets entry i by name | | matching | |
| `findMaterial__21GolModelMaterialTablePCc` | index of a material by name, or -1 | | matching | |
| `free__21GolModelMaterialTable` | frees the array | | matching | |
| `load__21GolModelMaterialTableP15GolRenderDevicePCcl` | load from a file (binary or text) | | matching | |
| `alloc__21GolModelMaterialTableP15GolRenderDeviceUl` | allocate `count` empty entries | | matching | |
| `_._21GolModelMaterialTable`, `__21GolModelMaterialTable` | destructor, constructor | | matching | |
| `_._21GolMaterialTextParser` | local copy of the text parser's implicit destructor | local vtable | matching | |

## Open questions
- How the original source placed `": Material assignment failed"` after `".gdb"` (a literal at
  its first use comes first; a file-scope `static const char[]` too).
