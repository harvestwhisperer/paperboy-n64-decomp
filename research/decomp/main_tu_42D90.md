# src/main/tu_42D90 — Unk_80004630, a d-pad listener for InputDevice

## Summary
- Purpose: `Unk_80004630`, an `InputDevice` listener (`InputDevice::listeners`) that maps four
  direction buttons (`codes[0..3]`, in circular order) to eight directions: button `i` alone is
  `2i+1`, with its previous neighbour held `2i`, with its next `2i+2`; the last held button
  wins, so `codes[3]` with `codes[0]` gives 8 (directions 1..8, 0 for none). Changes are
  sent to the device's `InputDevice::Callback` as released/pressed codes
  `0x50000000 | id << 24 | dir`; `InputDevice` calls `func_8004278C` on key repeat and
  `func_80042804` every tick, which reports a direction change after it has held for 50 time
  units (debounce for releases). Its three virtual slots take the device's button events.
- Strings: none.
- Data owned: `.rodata` `_vt.12Unk_80004630` (compiled); in `pal` the vtable has four entries and
  linker junk follows (`pad/main_80004658`, `pal` only).
- Types: `Unk_80004630`, `Unk_80004630_Base` (vptr placement and the three event slots) in
  `include/types/input/unk_80004630.h`. `tu_42D90.h`: the two free functions return `s32` (1).
- Versions: `pal`'s class has no slot 5 (`us`: `func_80039D68`, an empty function of
  `tu_3A950` that also fills a slot of `Unk_80003560`'s vtable): `docs/version_diffs.md`.
- Emission: all ordinary, vtable at the end.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80042190` | direction of the held buttons | `vfunc2`, `func_80042804` | matching | |
| `func_800422A4` | `vfunc1`: a press | vtable | matching | |
| `func_80042444` | `vfunc3`: a repeat | vtable | matching | |
| `func_800425A8` | `vfunc2`: a release | vtable | matching | |
| `func_8004267C` | direction a code makes | | matching | |
| `func_8004278C` | key repeat: resend the direction | `tu_41CE0` | matching | |
| `func_800427E4` | index mod 4 | | matching | |
| `func_80042804` | per tick: settle and report | `tu_41CE0` | matching | |
| `func_80042910`, `func_80042984` | shut down / init | destructor / constructor | matching | |
| `func_8004295C` | set id and codes, activate | | matching | |
| `_._12Unk_80004630`, `__12Unk_80004630` | destructor, constructor | | matching | |
| `func_80042A38`, `func_80042A44` | direction, active | | matching | |

## Compiler patterns
- `(id << 24) | (dir | 0x50000000)` is reassociated by fold; the ROM's order (`dir | C` first,
  into the argument register) comes from two inline helpers, `shiftId(id) | dirTag(dir)`:
  inlining happens after tree folding.

## Reported to the coordinator
- `InputDevice::Callback::onPressed`/`onReleased` take an `InputDevice*` (this TU casts to
  `ControllerDevice*`); `InputDevice::listeners` holds `Unk_80004630*` (at least).
