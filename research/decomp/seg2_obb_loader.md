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
- Strings: the 540 keyword names (`gObbKeywords`, first in `.rodata`), ".OBB", "OBB", "VAR_"; "VAR_ATTITUDE" and
  "VAR_SUBSCRIBING" in `Obb_Load` share the table's literals.
- Data owned: `.rodata` strings, jump tables, the vtable `_vt.9ObbParser`; `.data` the ready flag, the keyword
  table (names and tokens of `include/ids/tokens/obb.h`), the first-letter index (27 words).
- Emission: built `-O3` (`O3_SRCS`): `Obb_Load` and `Obb_CompileScript` in place, the rest in reverse source order; the
  constructor is an ordinary small function there, and the destructor, implicit, comes last, with the vtable.
- Types: `include/types/obb_parser.h`; `include/types/compiled_script.h` (placeholder for
  script_cache's script holder).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `Obb_Load` | load `<name>.OBB` into an `ObjectBehavior`: 0x27 variables (keyword token via the inlined `Obb_FindKeywordName(token, "VAR_")`, initial value), 0x28 expressions and 0x33 trigger scripts (`Obb_CompileScript`), 0x29 regions (0x42 radius, 0x43 position, 0x3D/0x3E attached), 0x2A effect names (marked used in `gEffectDatabase`), 0x2B timers (times in 1/33 s units: `* 0x21`), 0x2C groups, 0x2D paths (0x3D/0x3E `unk10`, 0x3F..0x41 type), 0x2F behaviour states, 0x31 motion state tokens; without variables it gets VAR_ATTITUDE = 0x32 and VAR_SUBSCRIBING = 0 | ui_manager, game_object_manager | matching | |
| `Obb_CompileScript` | compile a script block | `Obb_Load` | matching | |
| `func_800C6318`..`func_800C6338` | identity | none | matching | |
| `__9ObbParser` | constructor (asm label) | | matching | `__9ObbParser` |
| `getExtension__9ObbParser` | `getExtension`: `".OBB"` | vtable | matching | `getExtension__12Unk_800B4028` |
| `Obb_FindKeywordName` | keyword name by value and prefix | `Obb_Load` | matching | |
| `_._9ObbParser` | implicit destructor (calls `_._13GolFileParser`) | vtable | matching | `_._9ObbParser` |

## Reported to the coordinator
- `ByteSet::setAt(s8 v, s8 i)` (route) should take an `s32` value (`setAt__7ByteSetlSc`): `Obb_Load` passes it without
  narrowing it, as `TokenList::setAt(s32, s8)` is called. Until then `obb_loader.h` declares the call as `ByteSet_SetAt`.
- `getExtension__9ObbParser` is `ObbParser::getExtension` (it overrides `GolFileParser::getExtension`).

## Open questions
- `ObjectBehavior::unk20` holds keyword name pointers (`const char*`), typed `s32*`; `Path::unk10` is a
  flag set by tokens 0x3D/0x3E (looping?).
