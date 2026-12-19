# src/main/input_device — InputDevice: the abstract input device (buttons, axes, key repeat)

## Summary
- Purpose: base class of the controller devices. Holds up to four listeners, a callback
  (`InputDevice::Callback`), button/axis code maps, key-repeat timing and the device name;
  turns axis movement into press/release codes (`sendAxisChange__11InputDeviceffUl`), drives key repeat
  (`updateRepeat__11InputDevicel`), and maps two axes to one of eight directions (`getDirection__11InputDevicell`, with atan).
  Input codes carry the device type in the top nibble (0x1/0x2/0x3 buttons, 0x4 analog).
- Strings: none.
- Data owned: `sEmptyCodeName` (.rodata: the zeroed `u16[4]` entry returned for an unknown code, a
  static local of the inline helper `emptyEntry`; scope `static`), `_vt.11InputDevice`, four float
  literals `D_800045D0`-`D_800045DC` (pi, 2pi, pi/8, pi/4; scope `literal`), `gIdentityCodeMap`
  (.data: the identity code map the constructor fills).
- Types: `InputDevice`, `InputDevice::Callback` (`include/types/input/input_device.h`), unchanged.
- Versions: same code in us and pal.
- Built `-O3`, whole: `sendAxisChange` and `updateRepeat` in place, the rest in the tail in reverse source order (the vtable
  comes before the literals of `getDirection`).
- Source: paperboy-n64 `src/input/input_device.cpp`, unchanged but for this project's names.

## Functions (ROM order)
All 54 match (us and pal); `Input_GetCodeType` is a free function (`extern "C"`, `input_device.h`).

| Function | What | Status |
|---|---|---|
| `sendAxisChange__11InputDeviceffUl` | axis value change → press/release of the axis's +/- codes | matching |
| `updateRepeat__11InputDevicel` | key repeat: re-sends held buttons/axes to the callback | matching |
| `pakCheck`, `disable`, `enable`, `isActive`, `poll`, `func_800414CC`, `getAxisCount`, `getButtonCount` | small virtuals | matching |
| `removeListener__11InputDeviceP12DirectionPad` / `addListener__11InputDeviceP12DirectionPad` | remove / add a listener | matching |
| `getDirection__11InputDevicell` | direction 0-8 of two axes | matching |
| `onInput__11InputDevicelll` | restarts the repeat delay on a press | matching |
| `resetRepeatAxes__11InputDevice`, `getCodeName__11InputDevicel` .. `releaseAllButtons__11InputDevice` | repeat mask, code names, maps, name, repeat rates, update | matching |
| `disconnect`, `init`, `_._11InputDevice`, `__11InputDevice` | lifecycle | matching |
| `isDirty__11InputDevice` .. `isEnabled__11InputDevice` | accessors | matching |

## Proposed names
- `atanf` (math) → `atanf` (tentative: paperboy-n64; called on y/x for an angle).
- `tick__12DirectionPadlP11InputDevice` / `onKeyRepeat__12DirectionPadlP11InputDevice` (direction_pad): the listener update calls; paperboy-n64 has no
  names.
