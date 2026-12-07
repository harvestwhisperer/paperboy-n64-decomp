# src/seg2/tu_9F5C0 — Unk_800B5968, a UI item class (no C yet)

## Summary
- Purpose: one subclass of tu_AFA30's UI item class (`Unk_800B7570`, U1), itself built on the
  common class of seg2 (`Unk_800B8DA0`, R1; vtable in tu_C2E50, bodies in tu_BFF50/tu_C2F00)
  over `GolWorldEntity` (vptr at 0x30). Vtable `D_800B5968` (77 slots; the word before it,
  `D_800B5960`, is "NULL": a header's inline literal).
- Own slots (index into the vtable, `GolWorldEntity`'s 19 first): 21 destructor
  (`func_800D71F0`: stores the vtable, base destructor `_._12Unk_800B7570`), 24 (`func_800D7248`:
  base `func_800E7C94`), 26 (`func_800D7264`: virtual call of slot 0x1C on `unk5C->unk4`),
  27 (`func_800D7294`: plays the sound `unk6C->unk54` (a 4-byte `Unk_800B46D8_Color`-like
  value passed by value) through `D_801272D0`, then base `func_800E7AE0`), 57
  (`func_800D7318`: base `func_800E7CCC`, then sets bit 0x10000 of `unk5C->unk0->unk18->unk68`
  and `func_8001FEB8(.., 0)`), 60..74 empty (`func_800D71E8`, `func_800D71E0`,
  `func_800D736C`..`func_800D73CC`). `func_800D7214` is the constructor (base constructor
  `__12Unk_800B7570`, then the vtable).
- Status: all 21 functions asm. They need `Unk_800B7570` and `Unk_800B8DA0` (every slot's
  signature) defined; their owners define them this pass.
