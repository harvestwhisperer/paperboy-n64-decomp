# src/main/tu_41CE0 — InputDevice: the abstract input device (buttons, axes, key repeat)

## Summary
- Purpose: base class of the controller devices. Holds up to four listeners, a callback
  (`InputDevice::Callback`), button/axis code maps, key-repeat timing and the device name;
  turns axis movement into press/release codes (`func_800410E0`), drives key repeat
  (`func_80041270`), and maps two axes to one of eight directions (`func_80041580`, with atan).
  Input codes carry the device type in the top nibble (0x1/0x2/0x3 buttons, 0x4 analog).
- Strings: none.
- Data owned: `D_80004490` (.rodata: the zeroed `u16[4]` entry returned for an unknown code, a
  static local of the inline helper `emptyEntry`; scope `static`), `_vt.11InputDevice` (still
  `INCLUDE_RODATA`: `#pragma interface` keeps the compiler from emitting it), four float
  literals `D_800045D0`-`D_800045DC` (pi, 2pi, pi/8, pi/4; scope `literal`), `D_80076180`
  (.data: the identity code map the constructor fills).
- Types: `InputDevice`, `InputDevice::Callback` (`include/types/input/input_device.h`), unchanged.
- Versions: same code in us and pal.
- Source: paperboy-n64 `src/input/input_device.cpp`, unchanged but for this project's names.

## Functions (ROM order)
All 54 match (us and pal); `func_80041D1C` is a free function (`extern "C"`, `tu_41CE0.h`).

| Function | What | Status |
|---|---|---|
| `func_800410E0` | axis value change → press/release of the axis's +/- codes | matching |
| `func_80041270` | key repeat: re-sends held buttons/axes to the callback | matching |
| `pakCheck`, `disable`, `enable`, `isActive`, `poll`, `func_800414CC`, `getAxisCount`, `getButtonCount` | small virtuals | matching |
| `func_800414E4` / `func_80041564` | remove / add a listener | matching |
| `func_80041580` | direction 0-8 of two axes | matching |
| `onInput__11InputDevicelll` | restarts the repeat delay on a press | matching |
| `func_800416F8`, `func_80041770` .. `func_80041988` | repeat mask, code names, maps, name, repeat rates, update | matching |
| `disconnect`, `init`, `_._11InputDevice`, `__11InputDevice` | lifecycle | matching |
| `func_80041C00` .. `func_80041D34` | accessors | matching |

## Proposed names
- `func_8000F424` (tu_E2C0) → `atanf` (tentative: paperboy-n64; called on y/x for an angle).
- `func_80042804` / `func_8004278C` (tu_42D90): the listener update calls; paperboy-n64 has no
  names.
