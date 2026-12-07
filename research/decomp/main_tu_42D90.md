# src/main/tu_42D90 — DirectionPad, a d-pad listener for InputDevice

## Summary
- Purpose: `DirectionPad`, an `InputDevice` listener (`InputDevice::listeners`) that maps four
  direction buttons (`codes[0..3]`, in circular order) to eight directions: button `i` alone is
  `2i+1`, with its previous neighbour held `2i`, with its next `2i+2`; the last held button
  wins, so `codes[3]` with `codes[0]` gives 8 (directions 1..8, 0 for none). Changes are
  sent to the device's `InputDevice::Callback` as released/pressed codes
  `0x50000000 | id << 24 | dir`; `InputDevice` calls `DirectionPad_OnKeyRepeat` on key repeat and
  `DirectionPad_Tick` every tick, which reports a direction change after it has held for 50 time
  units (debounce for releases). Its three virtual slots take the device's button events.
- Strings: none.
- Data owned: `.rodata` `_vt.12DirectionPad` (compiled); in `pal` the vtable has four entries and
  linker junk follows (`pad/main_80004658`, `pal` only).
- Types: `DirectionPad`, `DirectionPad_Base` (vptr placement and the three event slots) in
  `include/types/input/direction_pad.h`. `tu_42D90.h`: the two free functions return `s32` (1).
- Versions: `pal`'s class has no slot 5 (`us`: `drawImageRegion__18N64OffscreenDevicePvfllllllll`, an empty function of
  `tu_3A950` that also fills a slot of `N64OffscreenDevice`'s vtable): `docs/version_diffs.md`.
- Emission: all ordinary, vtable at the end.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `getHeldDirection__12DirectionPadP11InputDevice` | direction of the held buttons | `vfunc2`, `DirectionPad_Tick` | matching | |
| `onPressed__12DirectionPadP11InputDevicell` | `vfunc1`: a press | vtable | matching | |
| `onRepeat__12DirectionPadP11InputDevicell` | `vfunc3`: a repeat | vtable | matching | |
| `onReleased__12DirectionPadP11InputDevicell` | `vfunc2`: a release | vtable | matching | |
| `getCodeDirection__12DirectionPadP11InputDevicel` | direction a code makes | | matching | |
| `DirectionPad_OnKeyRepeat` | key repeat: resend the direction | `tu_41CE0` | matching | |
| `wrapIndex__12DirectionPadl` | index mod 4 | | matching | |
| `DirectionPad_Tick` | per tick: settle and report | `tu_41CE0` | matching | |
| `shutdown__12DirectionPad`, `init__12DirectionPad` | shut down / init | destructor / constructor | matching | |
| `bind__12DirectionPadlllll` | set id and codes, activate | | matching | |
| `_._12DirectionPad`, `__12DirectionPad` | destructor, constructor | | matching | |
| `getDirection__12DirectionPad`, `isActive__12DirectionPad` | direction, active | | matching | |

## Compiler patterns
- `(id << 24) | (dir | 0x50000000)` is reassociated by fold; the ROM's order (`dir | C` first,
  into the argument register) comes from two inline helpers, `shiftId(id) | dirTag(dir)`:
  inlining happens after tree folding.

## Reported to the coordinator
- `InputDevice::Callback::onPressed`/`onReleased` take an `InputDevice*` (this TU casts to
  `ControllerDevice*`); `InputDevice::listeners` holds `DirectionPad*` (at least).
