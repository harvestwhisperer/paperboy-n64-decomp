# src/main/sfx_bank — SfxBank, a sound bank

## Summary
- Purpose: maps 16-bit sound ids to sounds (`SfxSound`); filled from `GAMEDATA\AUDIO\<name>.SRB` by `srb_reader`'s
  `SfxBank_ReadSrb`. `find__7SfxBankUs` picks one of a sound's variants in turn with the global counter `gSfxVariantCounter`.
  The sound-effect layer around it: `sfx_handle`'s notes.
- TU boundary (pass 19): cut from `sfx_handle` without a pad, at a 16-aligned address. `SfxHandle`'s methods call `find`, which `-O3` would
  inline in one object; each half matches whole with its functions in natural order.
- Data owned: `.data` `gSfxVariantCounter`.
- Types: `include/types/sfx.h`. Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `setEntry__7SfxBanklUsP8SfxSound`…`setName__7SfxBankPCc` | bank: set entry, find (variants), allocate, free, init name | matching | |
| `_._7SfxBank` | bank destructor | matching | `_._7SfxBank` |
| `__7SfxBank` | bank constructor | matching | `__7SfxBank` |
