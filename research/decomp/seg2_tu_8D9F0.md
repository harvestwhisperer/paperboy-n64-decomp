# src/seg2/tu_8D9F0 — the `.OBB` loader and its keyword parser

## Summary
- Purpose: `func_800C5610(obj, name)` loads `<name>.OBB` into tu_B31D0's object (sections
  0x27..0x2D: variables by `VAR_*` keyword, regions, effects, timers, ...) with a
  `GolBinParser`; `func_800C6058` compiles one script block into an object's byte code
  (`Unk_800EAEE4`). `Unk_800B4028` is the keyword parser of these scripts: an `Unk_800052E0`
  over the 0x21C-entry keyword table `D_801258F4` (`.data`, with its first-letter index
  `D_80127244` and ready flag `D_801258F0`); `func_800C63B4(value, prefix)` finds a keyword's
  name by value and prefix (`"VAR_"` in `func_800C5610`). Five identity functions
  (`func_800C6318`..`func_800C6338`) have no callers.
- Strings: the keyword names (`D_800B27C0`..`D_800B2808`, kept asm), `".OBB"` (`D_800B3ED8`,
  kept asm: it follows the string tables, before `func_800C5610`'s jump tables).
- Data owned: `.rodata` strings, jump tables, the vtable `_vt.12Unk_800B4028` (kept asm: the header's
  `#pragma interface` keeps the compiler from emitting it and the implicit destructor
  `_._12Unk_800B4028`); `.data` the keyword tables.
- Types: `include/types/unk_800B4028.h`; `include/types/unk_800EAEE4.h` (placeholder for
  tu_B31D0's script holder).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800C5610` | load `<name>.OBB` | tu_A2C70, tu_BA380 | asm (701 instructions over tu_B31D0's class, whose layout is unknown) | |
| `func_800C6058` | compile a script block | `func_800C5610` | matching | |
| `func_800C6318`..`func_800C6338` | identity | none | matching | |
| `func_800C6340` | constructor (asm label) | | matching | `__12Unk_800B4028` |
| `func_800C63A8` | `getExtension`: `".OBB"` | vtable | matching | `getExtension__12Unk_800B4028` |
| `func_800C63B4` | keyword name by value and prefix | `func_800C5610` | matching | |
| `_._12Unk_800B4028` | implicit destructor (calls `_._13GolFileParser`) | vtable | asm (compiler-generated with the vtable) | `_._12Unk_800B4028` |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B4028 _vt.12Unk_800B4028`, `_._12Unk_800B4028 _._12Unk_800B4028`,
  `func_800C63A8 getExtension__12Unk_800B4028` (behaviour: overrides `GolFileParser::getExtension`).
