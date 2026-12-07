# src/seg2/ui_background_item — Unk_800B5968, a UI item class (no C yet)

## Summary
- Purpose: one subclass of ui_element's UI item class (`UiElement`, U1), itself built on the
  common class of seg2 (`Unk_800B8DA0`, R1; vtable in tu_C2E50, bodies in game_object/tu_C2F00)
  over `GolWorldEntity` (vptr at 0x30). Vtable `D_800B5968` (77 slots; the word before it,
  `D_800B5960`, is "NULL": a header's inline literal).
- Own slots (index into the vtable, `GolWorldEntity`'s 19 first): 21 destructor
  (`func_800D71F0`: stores the vtable, base destructor `_._9UiElement`), 24 (`func_800D7248`:
  base `release__9UiElement`), 26 (`func_800D7264`: virtual call of slot 0x1C on `unk5C->unk4`),
  27 (`func_800D7294`: plays the sound `unk6C->unk54` (a 4-byte `TrackObjManager_Color`-like
  value passed by value) through `gTrackObjManager`, then base `render__9UiElement`), 57
  (`func_800D7318`: base `reset__9UiElement`, then sets bit 0x10000 of `unk5C->unk0->unk18->unk68`
  and `setAnim__17GolAnimatedEntityl(.., 0)`), 60..74 empty (`func_800D71E8`, `func_800D71E0`,
  `func_800D736C`..`func_800D73CC`). `func_800D7214` is the constructor (base constructor
  `__9UiElement`, then the vtable).
- Status: all 21 functions asm. They need `UiElement` and `Unk_800B8DA0` (every slot's
  signature) defined; their owners define them this pass.
