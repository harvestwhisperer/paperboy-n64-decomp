# src/main/tu_4E770 — SfxSound constructor (a named sound)

## Summary
- The TU holds only the constructor of the 0x20-byte named sound `SfxSound` (next, variant
  chain, 8-char name, data word at 0x10, variant count) that `SfxRegistry::add__11SfxRegistryPCc`
  (`tu_4E790`) creates. Subsystem overview: `main_tu_4DF80.md`. Types: `include/types/sfx.h`.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `__8SfxSound` | constructor | matching (label) | `__8SfxSound` |
