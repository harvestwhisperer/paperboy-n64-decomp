# src/main/tu_23450 — GolModelBase, a model's geometry and draw commands

## Summary
- Purpose: `GolModelBase` (Lego Racers name, tentative): an embedded material table, vertex
  arrays (0x0C/0x10), a triangle index array (0x14), per-face planes (0x18), a list of 32-bit
  draw commands (0x1C count, 0x20 array; top nibble = opcode: 0x1 strip, 0x4/0x5 material and
  texture switches, 0x6 end), a bounding sphere (0x24/0x30) and a scale (0x40). Loads from a
  `.gdb` binary file or a text file (`Unk_80001BF8`, paperboy-n64's Corella); parses the command
  list with a reference stack, computes face planes (`func_80023000`) and the bounding sphere
  (`vfunc15`, `sqrtf`), mirrors the model in y (`func_80023638`). Ported from paperboy-n64
  `src/gol_model_base.cpp`.
- Strings: `".gdb"`, `""` (assert message).
- Data owned: `.rodata` the literals (`""`, `".gdb"`, two jump tables, ±1e37, 0.5, 5e36, 1.0),
  the local copy of `_vt.12Unk_80001BF8`, `_vt.12GolModelBase`; `.data` `D_80070B20` (heap id,
  initially -1; defined in the C), then padding (`pad/main_80070B24`).
- Types: `include/types/gol_model_base.h`, now `#pragma interface` (this TU has the
  `#pragma implementation`): its 22 small accessors are declared with asm labels in the class
  and defined `inline` after it, and the pragma makes this TU emit them (see the pattern log).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80022850` | `vfunc8`: load a model file (binary or text) | vtable | matching | |
| `func_80022AFC` | `vfunc10`: free everything | vtable | matching | |
| `func_80022BE4` | `vfunc1`: parse the draw-command list | vtable | matching | |
| `func_80023000` | compute the face planes | | matching | |
| `func_800232E0` | `vfunc15`: bounding sphere | vtable | matching | |
| `func_80023638` | mirror in y (vertices, winding) | | matching | |
| `func_8002377C` | sets `D_80070B20` | | matching | |
| `func_80023788`…`func_80023910` | virtuals: forwarders, parse vertices / indices, flags | vtable | matching | |
| `func_800239C0` | allocate faces and commands | | matching | |
| `_._12GolModelBase`, `__12GolModelBase` | destructor, constructor (inline) | | matching | |
| `_._12Unk_80001BF8` | local copy of the text parser's implicit destructor | local vtable | matching | |
| `func_80023B84`…`func_80023E24` | inline accessors (command writers, getters) | | matching | |
