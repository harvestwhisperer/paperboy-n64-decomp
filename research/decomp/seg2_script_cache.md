# src/seg2/script_cache, src/seg2/compiled_script — the `.OBB` script cache and its compiled scripts

## Summary
- Purpose: `ScriptCache` (one instance, `gScriptCache`, made by the game session's vfunc16 in
  game_session and cleared by `destroy__11GameSession`) keeps a list of named nodes, each with two arrays of
  compiled scripts (`CompiledScript`, 16 bytes: a token, two bytes, a byte-code buffer and its
  size). `.OBB` holders (`ObjectBehavior`, object_table) of the same name share them:
  `allocExpressions__14ObjectBehaviorUl`/`allocTriggerScripts__14ObjectBehaviorUl` ask for the arrays with the holder's name.
- Two TUs, both `-O3` and whole. `compiled_script` is a tail of six small functions (`findEntry` .. `allocCode`,
  destructor before constructor); `freeAll` after it is too large to defer and starts `script_cache`, whose own tail
  follows `getExpressions`/`getTriggerScripts`. In one `-O3` object the small functions could not stand in front. The cut
  (0x800EAF40) has no pad, but the objects start on 16 and the first one ends exactly there.
- Strings: none.
- Data owned: `.data` `gScriptCache` (the cache pointer).
- Types: `include/types/compiled_script.h` (extended), `include/types/script_cache.h` (new: the
  cache and its node).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `findEntry__14CompiledScriptlPl` | walks the byte code's entries to the one holding `index`; returns it and its size | scripted_object | matching | |
| `getCode__14CompiledScriptPl` | the code and its second byte | scripted_object | matching | |
| `_._14CompiledScript` | `CompiledScript` destructor (empty) | delete[] in `freeAll__11ScriptCache` | matching | `_._14CompiledScript` |
| `__14CompiledScript` | `CompiledScript` constructor (token 0, bytes 0xFF) | `new[]` in `getExpressions__11ScriptCachePCcUl`/`getTriggerScripts__11ScriptCachePCcUl` | matching | `__14CompiledScript` |
| `freeCode__14CompiledScript` | frees the code, token 0 | `freeAll__11ScriptCache` | matching | |
| `allocCode__14CompiledScriptUl` | allocates `size` bytes of code, token 0x27 | obb_loader (compiler) | matching | |
| `freeAll__11ScriptCache` | frees every node and its scripts | game_session `destroy__11GameSession` | matching | |
| `getExpressions__11ScriptCachePCcUl` | node's second array, made with `count` scripts if new | object_table `allocExpressions__14ObjectBehaviorUl` | matching | |
| `getTriggerScripts__11ScriptCachePCcUl` | node's first array, likewise | object_table `allocTriggerScripts__14ObjectBehaviorUl` | matching | |
| `findOrAddNode__11ScriptCachePCc` | find or add the node of a name | none | matching | |
| `init__11ScriptCache` | empty | game_session vfunc16 | matching | |
| `_._11ScriptCache` | `ScriptCache` destructor (clears `gScriptCache`) | game_session | matching | `_._11ScriptCache` |
| `__11ScriptCache` | `ScriptCache` constructor (sets `gScriptCache`) | game_session vfunc16 | matching | `__11ScriptCache` |

## Open questions
- The entries' first and third bytes (`findEntry__14CompiledScriptlPl` returns a pointer to the third).
- 0x27 is also the "none" value of `BehaviorState::unk8` and round_clock's `TimedEvent::unk10`: a
  keyword token of obb_loader's table.
