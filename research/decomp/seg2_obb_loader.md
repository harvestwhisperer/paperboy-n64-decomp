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
| `Obb_Load` | load `<name>.OBB` into an `ObjectBehavior`: 0x27 variables (keyword token via the inlined `Obb_FindKeywordName(token, "VAR_")`, initial value), 0x28 expressions and 0x33 trigger scripts (`Obb_CompileScript`), 0x29 regions (0x42 radius, 0x43 position, 0x3D/0x3E attached), 0x2A effect names (marked used in `gEffectDatabase`), 0x2B timers (times in 1/33 s units: `* 0x21`), 0x2C groups, 0x2D paths (0x3D/0x3E `unk10`, 0x3F..0x41 type), 0x2F behaviour states, 0x31 motion state tokens; without variables it gets VAR_ATTITUDE = 0x32 and VAR_SUBSCRIBING = 0 | ui_manager, game_object_manager | NON_MATCHING tier 3: frame 8 bytes larger (the ROM shares one slot for the region position and the group name), 14 instructions longer | |
| `Obb_CompileScript` | compile a script block | `Obb_Load` | matching | |
| `func_800C6318`..`func_800C6338` | identity | none | matching | |
| `__9ObbParser` | constructor (asm label) | | matching | `__9ObbParser` |
| `func_800C63A8` | `getExtension`: `".OBB"` | vtable | matching | `getExtension__12Unk_800B4028` |
| `Obb_FindKeywordName` | keyword name by value and prefix | `Obb_Load` | matching | |
| `_._9ObbParser` | implicit destructor (calls `_._13GolFileParser`) | vtable | NON_MATCHING tier 1: `#pragma implementation "obb_parser.h"` compiles the vtable and this destructor to the ROM's bytes (a `pad/seg2_800B40D8` piece takes the junk after the vtable: `obj_fit.py --apply`); parked only because `gen_c --check` does not count an implicit destructor as defined | `_._9ObbParser` |

## Reported to the coordinator
- Renames: `_vt.9ObbParser _vt.9ObbParser`, `_._9ObbParser _._9ObbParser`,
  `func_800C63A8 getExtension__12Unk_800B4028` (behaviour: overrides `GolFileParser::getExtension`).

## Open questions
- `ObjectBehavior::unk20` holds keyword name pointers (`const char*`), typed `s32*`; `Path::unk10` is a
  flag set by tokens 0x3D/0x3E (looping?).
