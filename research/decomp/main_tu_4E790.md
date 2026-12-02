# src/main/tu_4E790 — Unk_8004DDA0, the sound registry

## Summary
- Purpose: the registry of named sounds (singleton `D_80076D80`): `func_8004DC54` adds a sound
  (a second sound of the same name becomes a variant of the first), `func_8004DC00` finds one
  by name (`func_8004DBAC` the same with an unused first argument); `tu_4EE50` fills it while
  loading `.SRB` banks. Subsystem overview: `main_tu_4DF80.md`.
- Data owned: `.data` `D_80076D80` (asm while the destructor is a draft).
- Types: `include/types/sfx.h`. Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_8004DB90` | calls `func_8004DDC0` (`tu_4E9C0`) | matching | |
| `func_8004DBAC`, `func_8004DC00` | find by name | matching | |
| `func_8004DC54` | add | matching | |
| `func_8004DCF4` | free all | matching | |
| `func_8004DD68` | activate | matching | |
| `_._12Unk_8004DDA0` | destructor | NON_MATCHING tier 1 (rename pending) | `_._12Unk_8004DDA0` |
| `func_8004DDA0` | constructor | matching (label) | `__12Unk_8004DDA0` |
