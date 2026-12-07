# src/seg2/obb_loader — the `.OBB` loader and its keyword parser

## Summary
- Purpose: `Obb_Load(obj, name)` loads `<name>.OBB` into script_cache's object (sections
  0x27..0x2D: variables by `VAR_*` keyword, regions, effects, timers, ...) with a
  `GolBinParser`; `Obb_CompileScript` compiles one script block into an object's byte code
  (`CompiledScript`). `ObbParser` is the keyword parser of these scripts: an `GolKeywordParser`
  over the 0x21C-entry keyword table `gObbKeywords` (`.data`, with its first-letter index
  `gObbKeywordIndex` and ready flag `gObbKeywordsReady`); `Obb_FindKeywordName(value, prefix)` finds a keyword's
  name by value and prefix (`"VAR_"` in `Obb_Load`). Five identity functions
  (`func_800C6318`..`func_800C6338`) have no callers.
- Strings: the keyword names (`D_800B27C0`..`D_800B2808`, kept asm), `".OBB"` (`D_800B3ED8`,
  kept asm: it follows the string tables, before `Obb_Load`'s jump tables).
- Data owned: `.rodata` strings, jump tables, the vtable `_vt.9ObbParser` (kept asm: the header's
  `#pragma interface` keeps the compiler from emitting it and the implicit destructor
  `_._9ObbParser`); `.data` the keyword tables.
- Types: `include/types/obb_parser.h`; `include/types/compiled_script.h` (placeholder for
  script_cache's script holder).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Obb_Load` | load `<name>.OBB` | ui_manager, game_object_manager | asm (701 instructions over script_cache's class, whose layout is unknown) | |
| `Obb_CompileScript` | compile a script block | `Obb_Load` | matching | |
| `func_800C6318`..`func_800C6338` | identity | none | matching | |
| `__9ObbParser` | constructor (asm label) | | matching | `__9ObbParser` |
| `func_800C63A8` | `getExtension`: `".OBB"` | vtable | matching | `getExtension__12Unk_800B4028` |
| `Obb_FindKeywordName` | keyword name by value and prefix | `Obb_Load` | matching | |
| `_._9ObbParser` | implicit destructor (calls `_._13GolFileParser`) | vtable | asm (compiler-generated with the vtable) | `_._9ObbParser` |

## Reported to the coordinator
- Renames: `_vt.9ObbParser _vt.9ObbParser`, `_._9ObbParser _._9ObbParser`,
  `func_800C63A8 getExtension__12Unk_800B4028` (behaviour: overrides `GolFileParser::getExtension`).
