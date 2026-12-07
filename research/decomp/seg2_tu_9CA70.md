# src/seg2/tu_9CA70 — Unk_800B55D8, the input handlers' base

## Summary
- Purpose: `Unk_800B55D8`, an abstract input handler: an `Unk_80004458` queue of input events at
  0 (an `InputDevice` pushes `{device, button, ...}` entries into it), three small tables of
  word pairs (0x1C, 0x34, 0x44) set from `.bss` arrays by the game state that builds the
  handlers (`tu_86D20` `func_800BE9EC`), and five pure virtuals. Subclasses: `Unk_800B56C8`
  (`tu_9CD20`, drives the rider object), `Unk_800B57B8` (`tu_9E2B0`, drives the UI hub),
  `tu_9E530`'s (vtable `_vt.12Unk_800B5918`).
- Helpers on a queue entry: the device's button map (`InputDevice::func_80041834`) indexed by the
  entry's button (low half of `unk4`): read, write, address; `func_800D483C` gives the button,
  plus one when the entry's flag `unkC` is clear and the button is not 0xFFFF (the subclasses
  switch on it).
- Strings: none.
- Data owned: `.rodata` `D_800B55C0` (`const s32[6]` 0, 2, 4, 1, 3, 5, read by no code: global,
  defined here), `D_800B55D8` (the compiler's local copy of `_vt.12Unk_800B55D8`: the class has
  only pure virtuals), then linker junk (`pad/seg2_800B5608`).
- Types: `Unk_800B55D8`, `Unk_800B55D8_Sub` (`include/types/unk_800B55D8.h`).
- Versions: identical.
- Emission: all ordinary, ROM order; the constructor emits the local vtable copy last.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800D4690` | copy two pairs into `unk44` (inline setter per element) | `tu_86D20` | matching | |
| `func_800D46D8` | set `unk44[i]` | | matching | |
| `func_800D46F8` | copy two pairs into `unk34` | `tu_86D20` | matching | |
| `func_800D4740` | set `unk34[i]` | | matching | |
| `func_800D4760` | copy three pairs into `unk1C` | `tu_86D20`, `tu_9FDA0` | NON_MATCHING tier 2 | |
| `func_800D47B0` | set `unk1C[i]` | | NON_MATCHING tier 2 | |
| `func_800D47C8` | write the entry's button-map slot | | NON_MATCHING tier 1 | |
| `func_800D4808` | read the entry's button-map slot | | NON_MATCHING tier 1 | |
| `func_800D483C` | event code: button, +1 when pressed | `tu_9CD20`, `tu_9E2B0`, `tu_9E530` | matching | |
| `func_800D4868` | address of the entry's button-map slot | | matching | |
| `_._12Unk_800B55D8` | destructor (`_._12Unk_800B55D8`, non-virtual): frees the queue | `tu_86D20` | matching (alias) | `_._12Unk_800B55D8` |
| `__12Unk_800B55D8` | constructor (`__12Unk_800B55D8`): queue of 8 | `tu_86D20` (inlined subclass constructors) | matching (alias) | `__12Unk_800B55D8` |

## Open questions
- `Unk_80004458_Entry` as these handlers read it: `unk0` is an `InputDevice*`, `unk4`'s low half
  (offset 6) a `u16` button; the C casts until that struct is retyped.
- `unk1C` is cleared as six words (one loop) by the subclasses' `vfunc1` but set as pairs; the
  two drafts above suggest another declaration (the ROM uses two address registers).

## Reported to the coordinator
- Renames: `_._12Unk_800B55D8 -> _._12Unk_800B55D8`, `__12Unk_800B55D8 -> __12Unk_800B55D8`,
  `D_800B55D8 -> _vt.12Unk_800B55D8` (static local copy) (auto; the class's constructor stores
  the vtable, the destructor frees on `flags & 1`). Then drop the `.set` aliases at the end of
  `tu_9CA70.cpp`.
- `Unk_80004458_Entry`: `unk0` `InputDevice*`, `unk4` a pair of halfwords (button at 6).
