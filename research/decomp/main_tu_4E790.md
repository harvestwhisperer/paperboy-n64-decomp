# src/main/tu_4E790 — SfxRegistry, the sound registry

## Summary
- Purpose: the registry of named sounds (singleton `gSfxRegistry`): `add__11SfxRegistryPCc` adds a sound
  (a second sound of the same name becomes a variant of the first), `find__11SfxRegistryPCc` finds one
  by name (`findInSet__11SfxRegistryPCcT1` the same with an unused first argument); `tu_4EE50` fills it while
  loading `.SRB` banks. Subsystem overview: `main_tu_4DF80.md`.
- Data owned: `.data` `gSfxRegistry` (asm while the destructor is a draft).
- Types: `include/types/sfx.h`. Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `loadTable__11SfxRegistryPCc` | calls `SfxRegistry_ReadSpb` (`tu_4E9C0`) | matching | |
| `findInSet__11SfxRegistryPCcT1`, `find__11SfxRegistryPCc` | find by name | matching | |
| `add__11SfxRegistryPCc` | add | matching | |
| `releaseAll__11SfxRegistry` | free all | matching | |
| `activate__11SfxRegistry` | activate | matching | |
| `_._11SfxRegistry` | destructor | NON_MATCHING tier 1 (rename pending) | `_._11SfxRegistry` |
| `__11SfxRegistry` | constructor | matching (label) | `__11SfxRegistry` |
