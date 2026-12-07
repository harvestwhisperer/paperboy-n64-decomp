# src/main/input_manager — InputManager: the abstract set of input devices

## Summary
- Purpose: base of `N64ControllerSystem`. Holds up to four `ControllerDevice*` entries plus two
  extra devices (`unk38`, `unk3C`), finds a device by port, suspends/resumes all devices
  (`suspendDevices__12InputManager` disables the active ones and remembers them, `resumeDevices__12InputManager` re-enables
  them), and switches analog hooks on/off for all devices.
- Strings: none. Data owned: `_vt.12InputManager` (now emitted by the compiler; the 8 junk bytes
  after it are `pad/main_80004628`).
- Types: `InputManager` (`include/types/input/input_manager.h`): `findByPort`/`findOrDefault`
  got asm labels (`findByPort__12InputManagerl`/`findOrDefault__12InputManagerl`) until renamed.
- Versions: same code in us and pal.
- Source: paperboy-n64 `src/input/input_manager.cpp`, unchanged.

## Functions (ROM order)
All 18 match (us and pal).

| Function | What | Status | Proposed name |
|---|---|---|---|
| `resumeDevices__12InputManager` | re-enables the devices `suspendDevices__12InputManager` disabled | matching | |
| `suspendDevices__12InputManager` | disables every active device, remembering which | matching | |
| `findOrDefault__12InputManagerl` | device on a port: the extra devices first, then `findByPort` | matching | `findOrDefault__12InputManagerl` (tentative: paperboy-n64; the override in N64ControllerSystem has this name) |
| `findByPort__12InputManagerl` | device of the entries on a port | matching | `findByPort__12InputManagerl` (tentative: as above) |
| `disableAllAnalogHooks__12InputManager` / `enableAllAnalogHooks__12InputManager` | analog hooks off / on for every entry | matching | |
| `init__12InputManager`, `_._12InputManager`, `__12InputManager` | lifecycle | matching | |
| `func_8004210C` .. `isStarted__12InputManager` | accessors | matching | |

## Reported to the coordinator
- Renames: `findOrDefault__12InputManagerl -> findOrDefault__12InputManagerl`, `findByPort__12InputManagerl ->
  findByPort__12InputManagerl` (tentative); then drop the asm labels in the header.
