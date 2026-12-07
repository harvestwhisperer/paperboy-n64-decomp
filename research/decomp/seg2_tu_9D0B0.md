# src/seg2/tu_9D0B0 — Unk_800D5E54, the input router and rumble

## Summary
- Purpose: `Unk_800D5E54` (0x24 bytes, one instance `D_80127700`, the game session's `unk4C`,
  built by `tu_86D20`): the controller system (`GolApp::vfunc13`, `N64ControllerSystem`), four
  input handlers (`Unk_800B55D8`, set by `func_800D5A20`), the rumble state of one port, and a
  mode. `func_800D5914(mode)` binds devices to handlers (`func_800D5760(handler, device)`:
  device 0 = `entries[port]`, 1 = `unk3C`, 2 = `unk38`; the device's `handler` becomes the
  handler's queue, its button/analog maps the handler's `maps[device]`; handler -1 unbinds).
  Each frame `func_800D5668(dt)` computes each handler's two analog values (stick axes, plus
  buttons from the handler's code tables at 0x34/0x44, clamped to ±1) and runs its `vfunc4(dt)`,
  and counts down the rumble; `func_800D5224` runs the handlers' `vfunc3` (event processing)
  and returns the first result 0, 2 (next mode) or 8; `func_800D4E54` turns the bound
  device's stick into press/release events in the handler's queue (threshold 32, the last values
  in `D_80127704`/`D_80127708`).
- Rumble (`ControllerDevice` slots 35..38: init, start, stop, check): `func_800D5C74(port,
  time, strength)` starts, `func_800D4DA0` stops, `func_800D5B20`/`func_800D5BD4`
  resume/pause; `GameSubContext::unk168` turns it off.
- `func_800D58D4` (free function): index of a code in a 16-entry button map.
- Strings: none. Data owned: `.rodata` literals (32, ±1, 1/16, 11); `.data` `D_80127700`,
  `D_80127704`, `D_80127708`, and the handlers' map/code tables (`D_801276A0`..`D_80127730`,
  with `D_80127680` in `tu_9C470`'s piece: owner open).
- Types: `Unk_800D5E54`, `Unk_800D5E54_Port` (`include/types/unk_800D5E54.h`, `#pragma
  interface`; the port's in-class constructor/destructor are emitted at the end of the TU by
  `#pragma implementation`, as the ROM has them).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800D4CD0` | init: controller system, handlers, rumble paks | `tu_86D20` | NON_MATCHING tier 2 | |
| `func_800D4DA0` | stop rumble | | NON_MATCHING tier 2 | |
| `func_800D4E54` | stick to press/release events | | NON_MATCHING tier 1 | |
| `func_800D5224` | run the handlers' event processing | | NON_MATCHING tier 1 | |
| `func_800D5358` | a handler's analog values | | NON_MATCHING tier 2 | |
| `func_800D5668` | per-frame update | | NON_MATCHING tier 2 | |
| `func_800D5760` | bind a device to a handler | | NON_MATCHING tier 1 | |
| `func_800D5884` | set the stick dead zone (x 11) | `tu_89500`, `tu_89D80` | matching | |
| `func_800D58D4` | find a code in a button map | | matching | |
| `func_800D5914` | set the mode, rebind | | matching | |
| `func_800D5A20` | set handler `i` | `tu_86D20` | matching | |
| `func_800D5A30` | unbind all, stop rumble | | matching | |
| `func_800D5A94` | empty | | matching | |
| `func_800D5A9C` | `func_800D7030(handlers[1], 1)` (tu_9E530) | | matching | |
| `func_800D5ABC` | check the rumble paks | | matching | |
| `func_800D5B20`, `func_800D5BD4` | resume / pause rumble | | NON_MATCHING tier 2 | |
| `func_800D5C74` | start rumble | | NON_MATCHING tier 2 | |
| `func_800D5D3C` | whether port 0 has a rumble pak | | matching | |
| `func_800D5DB8` | clear every handler's queue | | matching | |
| `_._12Unk_800D5E54` | destructor | | matching (alias) | `_._12Unk_800D5E54` |
| `__12Unk_800D5E54` | constructor (asm label) | `tu_86D20` | matching | `__12Unk_800D5E54` |
| `_._17Unk_800D5E54_Port`, `__17Unk_800D5E54_Port` | the port's destructor / constructor | | matching (alias) | `_._17Unk_800D5E54_Port`, `__17Unk_800D5E54_Port` |

## Open questions
- The flags reloads with `offset + this` addresses in the port functions suggest an accessor
  the drafts don't have yet.
- `InputDevice::handler` (`InputDevice::Callback*`) holds the handler's queue
  (`Unk_80004458`, at offset 0 of `Unk_800B55D8`): `Callback` looks like `Unk_80004458_Base`.

## Reported to the coordinator
- Renames: as in the table. `func_800D5884` became a method (`tu_89500`, `tu_89D80` call it as
  `D_80127700->func_800D5884(f)`, same code).
