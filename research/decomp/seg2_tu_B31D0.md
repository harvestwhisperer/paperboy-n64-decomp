# src/seg2/tu_B31D0 — the `.OBB` script cache and its compiled scripts

## Summary
- Purpose: `ScriptCache` (one instance, `gScriptCache`, made by the game session's vfunc16 in
  tu_86D20 and cleared by `destroy__11GameSession`) keeps a list of named nodes, each with two arrays of
  compiled scripts (`CompiledScript`, 16 bytes: a token, two bytes, a byte-code buffer and its
  size). `.OBB` holders (`ObjectBehavior`, tu_B38C0) of the same name share them:
  `allocExpressions__14ObjectBehaviorUl`/`allocTriggerScripts__14ObjectBehaviorUl` ask for the arrays with the holder's name.
- Strings: none.
- Data owned: `.data` `gScriptCache` (the cache pointer; 16-byte piece, the rest zero).
- Types: `include/types/compiled_script.h` (extended), `include/types/script_cache.h` (new: the
  cache and its node).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `findEntry__14CompiledScriptlPl` | walks the byte code's entries to the one holding `index`; returns it and its size | tu_C2F00 | matching | |
| `getCode__14CompiledScriptPl` | the code and its second byte | tu_C2F00 | matching | |
| `_._14CompiledScript` | `CompiledScript` destructor (empty) | delete[] in `freeAll__11ScriptCache` | NON_MATCHING tier 1: matches; needs its atlas name | `_._14CompiledScript` |
| `__14CompiledScript` | `CompiledScript` constructor (token 0, bytes 0xFF) | `new[]` in `getExpressions__11ScriptCachePCcUl`/`getTriggerScripts__11ScriptCachePCcUl` | matching | `__14CompiledScript` |
| `freeCode__14CompiledScript` | frees the code, token 0 | `freeAll__11ScriptCache` | matching | |
| `allocCode__14CompiledScriptUl` | allocates `size` bytes of code, token 0x27 | tu_8D9F0 (compiler) | matching | |
| `freeAll__11ScriptCache` | frees every node and its scripts | tu_86D20 `destroy__11GameSession` | NON_MATCHING tier 1: head loaded into `a0` first; calls the destructor by its mangled name | |
| `getExpressions__11ScriptCachePCcUl` | node's second array, made with `count` scripts if new | tu_B38C0 `allocExpressions__14ObjectBehaviorUl` | matching | |
| `getTriggerScripts__11ScriptCachePCcUl` | node's first array, likewise | tu_B38C0 `allocTriggerScripts__14ObjectBehaviorUl` | matching | |
| `findOrAddNode__11ScriptCachePCc` | find or add the node of a name | none | matching | |
| `init__11ScriptCache` | empty | tu_86D20 vfunc16 | matching | |
| `_._11ScriptCache` | `ScriptCache` destructor (clears `gScriptCache`) | tu_86D20 | NON_MATCHING tier 1: matches; needs its atlas name | `_._11ScriptCache` |
| `__11ScriptCache` | `ScriptCache` constructor (sets `gScriptCache`) | tu_86D20 vfunc16 | matching | `__11ScriptCache` |

## Open questions
- The entries' first and third bytes (`findEntry__14CompiledScriptlPl` returns a pointer to the third).
- 0x27 is also the "none" value of `BehaviorState::unk8` and tu_97030's `TimedEvent::unk10`: a
  keyword token of tu_8D9F0's table.

## Reported to the coordinator
- Renames: `_._14CompiledScript _._14CompiledScript auto`, `__14CompiledScript __14CompiledScript auto`,
  `_._11ScriptCache _._11ScriptCache auto`, `__11ScriptCache __11ScriptCache auto` (constructor
  stores, `flags & 1` delete).
