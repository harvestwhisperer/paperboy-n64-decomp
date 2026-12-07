# src/seg2/tu_9CA70 — InputHandler, the input handlers' base

## Summary
- Purpose: `InputHandler`, an abstract input handler: an `InputEventQueue` queue of input events at
  0 (an `InputDevice` pushes `{device, button, ...}` entries into it), three small tables of
  word pairs (0x1C, 0x34, 0x44) set from `.bss` arrays by the game state that builds the
  handlers (`tu_86D20` `create__11GameSessionPCcl`), and five pure virtuals. Subclasses: `CameraInput`
  (`tu_9CD20`, drives the rider object), `MenuInput` (`tu_9E2B0`, drives the UI hub),
  `tu_9E530`'s (vtable `_vt.11PlayerInput`).
- Helpers on a queue entry: the device's button map (`InputDevice::getButtonMap__11InputDevice`) indexed by the
  entry's button (low half of `unk4`): read, write, address; `getEventCode__12InputHandlerP10InputEvent` gives the button,
  plus one when the entry's flag `unkC` is clear and the button is not 0xFFFF (the subclasses
  switch on it).
- Strings: none.
- Data owned: `.rodata` `D_800B55C0` (`const s32[6]` 0, 2, 4, 1, 3, 5, read by no code: global,
  defined here), `D_800B55D8` (the compiler's local copy of `_vt.12Unk_800B55D8`: the class has
  only pure virtuals), then linker junk (`pad/seg2_800B5608`).
- Types: `InputHandler`, `AxisButtonPair` (`include/types/input_handler.h`).
- Versions: identical.
- Emission: all ordinary, ROM order; the constructor emits the local vtable copy last.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `setPadAxisButtons__12InputHandlerP14AxisButtonPair` | copy two pairs into `unk44` (inline setter per element) | `tu_86D20` | matching | |
| `setPadAxisButton__12InputHandlerlG14AxisButtonPair` | set `unk44[i]` | | matching | |
| `setAuxAxisButtons__12InputHandlerP14AxisButtonPair` | copy two pairs into `unk34` | `tu_86D20` | matching | |
| `setAuxAxisButton__12InputHandlerlG14AxisButtonPair` | set `unk34[i]` | | matching | |
| `setMaps__12InputHandlerP17InputHandler_Maps` | copy three pairs into `unk1C` | `tu_86D20`, `tu_9FDA0` | NON_MATCHING tier 2 | |
| `setMap__12InputHandlerlPUsT2` | set `unk1C[i]` | | NON_MATCHING tier 2 | |
| `writeButtonMap__12InputHandlerP10InputEventUs` | write the entry's button-map slot | | NON_MATCHING tier 1 | |
| `readButtonMap__12InputHandlerP10InputEvent` | read the entry's button-map slot | | NON_MATCHING tier 1 | |
| `getEventCode__12InputHandlerP10InputEvent` | event code: button, +1 when pressed | `tu_9CD20`, `tu_9E2B0`, `tu_9E530` | matching | |
| `getButtonMapSlot__12InputHandlerP10InputEvent` | address of the entry's button-map slot | | matching | |
| `_._12InputHandler` | destructor (`_._12InputHandler`, non-virtual): frees the queue | `tu_86D20` | matching (alias) | `_._12InputHandler` |
| `__12InputHandler` | constructor (`__12InputHandler`): queue of 8 | `tu_86D20` (inlined subclass constructors) | matching (alias) | `__12InputHandler` |

## Open questions
- `InputEvent` as these handlers read it: `unk0` is an `InputDevice*`, `unk4`'s low half
  (offset 6) a `u16` button; the C casts until that struct is retyped.
- `unk1C` is cleared as six words (one loop) by the subclasses' `vfunc1` but set as pairs; the
  two drafts above suggest another declaration (the ROM uses two address registers).

## Reported to the coordinator
- Renames: `_._12InputHandler -> _._12InputHandler`, `__12InputHandler -> __12InputHandler`,
  `D_800B55D8 -> _vt.12Unk_800B55D8` (static local copy) (auto; the class's constructor stores
  the vtable, the destructor frees on `flags & 1`). Then drop the `.set` aliases at the end of
  `tu_9CA70.cpp`.
- `InputEvent`: `unk0` `InputDevice*`, `unk4` a pair of halfwords (button at 6).
