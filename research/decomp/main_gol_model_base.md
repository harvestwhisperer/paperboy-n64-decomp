# src/main/gol_model_base — GolModelBase, a model's geometry and draw commands

## Summary
- Purpose: `GolModelBase` (Lego Racers name, tentative): an embedded material table, vertex
  arrays (0x0C/0x10), a triangle index array (0x14), per-face planes (0x18), a list of 32-bit
  draw commands (0x1C count, 0x20 array; top nibble = opcode: 0x1 strip, 0x4/0x5 material and
  texture switches, 0x6 end), a bounding sphere (0x24/0x30) and a scale (0x40). Loads from a
  `.gdb` binary file or a text file (`GolModelTextParser`, paperboy-n64's Corella); parses the command
  list with a reference stack, computes face planes (`computePlanes__12GolModelBase`) and the bounding sphere
  (`vfunc15`, `sqrtf`), mirrors the model in y (`mirrorY__12GolModelBase`). Ported from paperboy-n64
  `src/gol_model_base.cpp`.
- Strings: `".gdb"`, `""` (assert message).
- Data owned: `.rodata` the literals (`""`, `".gdb"`, two jump tables, ±1e37, 0.5, 5e36, 1.0),
  the local copy of `_vt.18GolModelTextParser`, `_vt.12GolModelBase`; `.data` `gModelHeap` (heap id,
  initially -1; defined in the C), then padding (`pad/main_80070B24`).
- Types: `include/types/gol_model_base.h`, now `#pragma interface` (this TU has the
  `#pragma implementation`): its 22 small accessors are declared with asm labels in the class
  and defined `inline` after it, and the pragma makes this TU emit them (see the pattern log).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `load__12GolModelBaseP15GolRenderDevicePCcl` | `vfunc8`: load a model file (binary or text) | vtable | matching | |
| `free__12GolModelBase` | `vfunc10`: free everything | vtable | matching | |
| `readCommands__12GolModelBaseP13GolFileParser` | `vfunc1`: parse the draw-command list | vtable | matching | |
| `computePlanes__12GolModelBase` | compute the face planes | | matching | |
| `computeBounds__12GolModelBaseP5Vec3fPff` | `vfunc15`: bounding sphere | vtable | matching | |
| `mirrorY__12GolModelBase` | mirror in y (vertices, winding) | | matching | |
| `GolModelBase_SetHeap` | sets `gModelHeap` | | matching | |
| `restoreColors__12GolModelBase`…`readIndices__12GolModelBaseP13GolFileParser` | virtuals: forwarders, parse vertices / indices, flags | vtable | matching | |
| `allocFacesAndCommands__12GolModelBaselUl` | allocate faces and commands | | matching | |
| `_._12GolModelBase`, `__12GolModelBase` | destructor, constructor (inline) | | matching | |
| `_._18GolModelTextParser` | local copy of the text parser's implicit destructor | local vtable | matching | |
| `getHeap__12GolModelBase`…`hasCommands__12GolModelBase` | inline accessors (command writers, getters) | | matching | |
