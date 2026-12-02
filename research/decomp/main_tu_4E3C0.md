# src/main/tu_4E3C0 — Unk_8004DB44, the sound-bank list

## Summary
- Purpose: the list of loaded sound banks (singleton `D_80076D70`, set by the constructor,
  cleared by the destructor): `func_8004D7C0` returns a bank by name, loading
  `GAMEDATA\AUDIO\<name>.SRB` (`func_8004E250`, `tu_4EE50`) as a new `Unk_8004D7A0` when
  missing; the array grows 20 at a time. Subsystem overview: `main_tu_4DF80.md`.
- Data owned: `.data` `D_80076D70` (moved here from `tu_4DF80`; asm while drafts remain).
- Types: `include/types/sfx.h`. Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_8004D7C0` | bank by name, load if missing | matching | |
| `func_8004D908`, `func_8004D9EC` | load a bank; grow the array | matching | |
| `func_8004DA68` | free all banks | NON_MATCHING tier 1 (calls the bank destructor by its pending name) | |
| `func_8004DB0C` | activate | matching | |
| `_._12Unk_8004DB44` | destructor | NON_MATCHING tier 1 (rename pending) | `_._12Unk_8004DB44` |
| `func_8004DB44` | constructor | matching (label) | `__12Unk_8004DB44` |

## Compiler patterns
- `func_8004D7C0`'s search loop keeps its test at the top only with a local declared in the
  loop body (`s32 cmp = ...`): see `main_tu_43650.md`.
