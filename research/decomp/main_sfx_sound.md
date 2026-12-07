# src/main/sfx_sound — SfxSound constructor (a named sound)

## Summary
- The TU holds only the constructor of the 0x20-byte named sound `SfxSound` (next, variant
  chain, 8-char name, data word at 0x10, variant count) that `SfxRegistry::add__11SfxRegistryPCc`
  (`sfx_registry`) creates. Subsystem overview: `main_sfx_handle.md`. Types: `include/types/sfx.h`.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `__8SfxSound` | constructor | matching (label) | `__8SfxSound` |
