# src/seg2/tu_9F7C0 — Unk_800B5BF0, a UI item class (no C yet)

## Summary
- Purpose: another subclass of tu_AFA30's `Unk_800B7570` (see `seg2_tu_9F5C0.md`), vtable
  `_vt.12Unk_800B5BF0`; one field of its own at 0x184 (cleared by the constructor `__12Unk_800B5BF0`).
  Its slots run UI commands through tu_9FDA0's registry (`D_80127970->func_800D8A64(name,
  kind 0x5E.., 0)` with the item's name `func_800E79BC`) and play UI sound 0xD8 (slot at
  vtable offset 0x160).
- Own slots: 21 destructor `_._12Unk_800B5BF0`; 24 `func_800D78A0`; 26 `func_800D78BC`; 27
  `func_800D73E0` (draws the item's text: "Name: " + its +0x6C name unless "NGN", sprintf,
  `func_801142A0` on `D_80129060` with scale 1.0/0.1, colour 5 when it is the hub's current
  item); 57 `func_800D7928`; 60 `func_800D74E4`; 61 `func_800D77B4`; 62 `func_800D75BC`;
  63 `func_800D7750`; 65 `func_800D76EC`; 67 `func_800D76BC`; 69 `func_800D768C`; 64, 66,
  68, 70..74 empty.
- Strings: "NGN", "Name: ", floats 1.0, 0.1, 0.
- Status: all 21 functions asm, for the same reason as tu_9F5C0.
