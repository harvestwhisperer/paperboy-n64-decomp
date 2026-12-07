# src/seg2/input_router — InputRouter, the input router and rumble

## Summary
- Purpose: `InputRouter` (0x24 bytes, one instance `gInputRouter`, the game session's `unk4C`,
  built by `game_session`): the controller system (`GolApp::vfunc13`, `N64ControllerSystem`), four
  input handlers (`InputHandler`, set by `setHandler__11InputRouterlP12InputHandler`), the rumble state of one port, and a
  mode. `setMode__11InputRouterl(mode)` binds devices to handlers (`bind__11InputRouterll(handler, device)`:
  device 0 = `entries[port]`, 1 = `unk3C`, 2 = `unk38`; the device's `handler` becomes the
  handler's queue, its button/analog maps the handler's `maps[device]`; handler -1 unbinds).
  Each frame `update__11InputRouterl(dt)` computes each handler's two analog values (stick axes, plus
  buttons from the handler's code tables at 0x34/0x44, clamped to ±1) and runs its `vfunc4(dt)`,
  and counts down the rumble; `processEvents__11InputRouter` runs the handlers' `vfunc3` (event processing)
  and returns the first result 0, 2 (next mode) or 8; `stickToEvents__11InputRouterP12InputHandlerP16ControllerDevice` turns the bound
  device's stick into press/release events in the handler's queue (threshold 32, the last values
  in `gLastStickX`/`gLastStickY`).
- Rumble (`ControllerDevice` slots 35..38: init, start, stop, check): `startRumble__11InputRouterllf(port,
  time, strength)` starts, `stopRumble__11InputRouterl` stops, `resumeRumble__11InputRouterl`/`pauseRumble__11InputRouterl`
  resume/pause; `GameSubContext::unk168` turns it off.
- `Input_FindCode` (free function): index of a code in a 16-entry button map.
- Strings: none. Data owned: `.rodata` literals (32, ±1, 1/16, 11); `.data` `gInputRouter`,
  `gLastStickX`, `gLastStickY`, and the handlers' map/code tables (`gCameraInputAxisMap`..`gMenuInputAxisMap`,
  with `gCameraInputButtonMap` in `camera_rig`'s piece: owner open).
- Types: `InputRouter`, `InputRouter_Port` (`include/types/input_router.h`, `#pragma
  interface`; the port's in-class constructor/destructor are emitted at the end of the TU by
  `#pragma implementation`, as the ROM has them).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `init__11InputRouter` | init: controller system, handlers, rumble paks | `game_session` | NON_MATCHING tier 2 | |
| `stopRumble__11InputRouterl` | stop rumble | | NON_MATCHING tier 2 | |
| `stickToEvents__11InputRouterP12InputHandlerP16ControllerDevice` | stick to press/release events | | NON_MATCHING tier 1 | |
| `processEvents__11InputRouter` | run the handlers' event processing | | NON_MATCHING tier 1 | |
| `calcAxes__11InputRouterl` | a handler's analog values | | NON_MATCHING tier 2 | |
| `update__11InputRouterl` | per-frame update | | NON_MATCHING tier 2 | |
| `bind__11InputRouterll` | bind a device to a handler | | NON_MATCHING tier 1 | |
| `setDeadZone__11InputRouterf` | set the stick dead zone (x 11) | `level_state`, `front_end_state` | matching | |
| `Input_FindCode` | find a code in a button map | | matching | |
| `setMode__11InputRouterl` | set the mode, rebind | | matching | |
| `setHandler__11InputRouterlP12InputHandler` | set handler `i` | `game_session` | matching | |
| `unbindAll__11InputRouter` | unbind all, stop rumble | | matching | |
| `func_800D5A94` | empty | | matching | |
| `replayPlayerInput__11InputRouter` | `replayChanges__11PlayerInputUl(handlers[1], 1)` (player_input) | | matching | |
| `checkRumblePaks__11InputRouter` | check the rumble paks | | matching | |
| `resumeRumble__11InputRouterl`, `pauseRumble__11InputRouterl` | resume / pause rumble | | NON_MATCHING tier 2 | |
| `startRumble__11InputRouterllf` | start rumble | | NON_MATCHING tier 2 | |
| `hasRumblePak__11InputRouter` | whether port 0 has a rumble pak | | matching | |
| `clearQueues__11InputRouter` | clear every handler's queue | | matching | |
| `_._11InputRouter` | destructor | | matching (alias) | `_._11InputRouter` |
| `__11InputRouter` | constructor (asm label) | `game_session` | matching | `__11InputRouter` |
| `_._16InputRouter_Port`, `__16InputRouter_Port` | the port's destructor / constructor | | matching (alias) | `_._16InputRouter_Port`, `__16InputRouter_Port` |

## Open questions
- The flags reloads with `offset + this` addresses in the port functions suggest an accessor
  the drafts don't have yet.
- `InputDevice::handler` (`InputDevice::Callback*`) holds the handler's queue
  (`InputEventQueue`, at offset 0 of `InputHandler`): `Callback` looks like `InputEventQueue_Base`.

## Reported to the coordinator
- Renames: as in the table. `setDeadZone__11InputRouterf` became a method (`level_state`, `front_end_state` call it as
  `gInputRouter->setDeadZone__11InputRouterf(f)`, same code).
