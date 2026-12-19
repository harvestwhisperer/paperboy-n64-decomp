# src/main/n64_controller_system — N64ControllerSystem: controller thread, Controller Pak and Rumble Pak requests

## Summary
- Purpose: the N64 `InputManager`. Starts a controller thread (`ControllerSystem_ThreadMain`, priority 0x33)
  registered with the scheduler; every retrace it reads the controllers into a double buffer
  (`pads[2][4]`), and it serves blocking requests posted as messages (query, Controller Pak
  file calls, Rumble Pak calls), each with an argument block in `msgArgs`
  (`PlugArgs` .. `FreeBlocksArgs`) and answered on a reply queue. `poll` hands each enabled
  `ControllerDevice` its pad and runs its update.
- Strings: none.
- Built `-O3`: `ControllerSystem_ThreadMain`, `start`, `restart` in place, the rest is the tail in reverse source order;
  `start` inlines `startThread` and `refresh`, the constructor `init`, `tryInitAccessory` `pfsInitPak`. Whole.
- Data owned: `jtbl_80004D60` (the request switch), `_vt.19N64ControllerSystem`; .data the request messages
  (`OSScMsg`, code first), `gContThreadStarted`, `gContReadCallback`; .bss the request, reply and SI queues with their
  buffers, the scheduler client. All `static` (nothing else refers to them).
- Types: `N64ControllerSystem` (`include/types/n64_controller_system.h`): asm labels for
  `startThread`/`refresh`/`setSched`; the argument blocks paperboy-n64 defined in its `.cpp` moved
  to that header.
- Build: the ROM calls `__osMotorAccess(pfs, 0/1)` where the C says `osMotorStop`/`osMotorStart`,
  the 2.0J macros: game code now preprocesses with `BUILD_VERSION=VERSION_J` (was `VERSION_I`).
- Versions: same code in us and pal.
- Source: paperboy-n64 `src/n64_controller_system.cpp`.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `start__19N64ControllerSystem` | starts the thread, queries the controllers, binds a device per connected port | matching | `start` (paperboy-n64 has none) |
| `restart__19N64ControllerSystem` | disconnects all, re-queries, rebinds | matching | |
| `ControllerSystem_ThreadMain` | the controller thread (`extern "C"`) | matching | `threadEntry` (tentative: paperboy-n64) |
| `findOrDefault`, `findByPort` | `&devices[i]` | matching | |
| `ControllerSystem_SetReadCallback` | sets `gContReadCallback` (`extern "C"`) | matching | `setEventCallback` (tentative: paperboy-n64) |
| `pfsFreeBlocks` .. `pfsIsPlug`, `motorForceStop__19N64ControllerSystemP5OSPfs` | post one request and wait | matching | |
| `isAbsolute`, `isJoyport`, `getChangeCount` | status queries | matching | |
| `poll__19N64ControllerSysteml` | updates each enabled device | matching (`enabled` is read through an inline getter taking the device) | |
| `shutdown__19N64ControllerSystem` | disconnects all, stops the thread, `init` | matching | |
| `startThread__19N64ControllerSystem` | creates the queues and the thread | matching | `startThread__19N64ControllerSystem` (tentative: paperboy-n64) |
| `refresh__19N64ControllerSystem` | posts the query request and waits | matching | `refresh__19N64ControllerSystem` (tentative: paperboy-n64) |
| `_._19N64ControllerSystem`, `__19N64ControllerSystem`, `init__19N64ControllerSystem` | lifecycle | matching | |
| `setSched__19N64ControllerSystemP7OSSched` | stores the scheduler | matching | `setSched__19N64ControllerSystemP7OSSched` (tentative: paperboy-n64) |

## Open questions
- `motorForceStop__19N64ControllerSystemP5OSPfs` posts request 0x17 (three `osMotorStop`s); paperboy-n64 left it unnamed.
