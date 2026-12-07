# src/main/game_session_base — GameSessionBase, a small flag-holding base (paperboy-n64 `StructTT`)

## Summary
- Purpose: `GameSessionBase` derives from `GameComponent` (twelve empty virtuals, `game_component`) and adds
  a word flag at 0x08 and a byte at 0x0C, with set/clear accessors. `GameContext` (`pak_note_name`)
  derives from it.
- Data owned: `.rodata` `_vt.15GameSessionBase`, then junk (`pad/main_80000718`).
- Types: `GameSessionBase` in `include/types/game_session_base.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._15GameSessionBase` | destructor (empty) | vtable | matching | |
| `deactivate__15GameSessionBase` | `unk8 = 0; unkC = 0` | | matching | |
| `activate__15GameSessionBase` | `unk8 = 1; unkC = 0` | | matching | |
| `__15GameSessionBase` | constructor: `unk8 = 0` | `GameContext` | matching | |
| `func_80008294` | `unkC = 0` | | matching | |
| `isActive__15GameSessionBase` | returns `unk8` | | matching | |

## Open questions
- Vtable slots 13, 14, 16–18 are pure here; `GameContext` fills two of them.
