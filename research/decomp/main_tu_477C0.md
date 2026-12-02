# src/main/tu_477C0 — N64ControllerSystem: controller thread, Controller Pak and Rumble Pak requests

## Summary
- Purpose: the N64 `InputManager`. Starts a controller thread (`func_80046E40`, priority 0x33)
  registered with the scheduler; every retrace it reads the controllers into a double buffer
  (`pads[2][4]`), and it serves blocking requests posted as messages (query, Controller Pak
  file calls, Rumble Pak calls), each with an argument block in `msgArgs`
  (`PlugArgs` .. `FreeBlocksArgs`) and answered on a reply queue. `poll` hands each enabled
  `ControllerDevice` its pad and runs its update.
- Strings: none.
- Data owned: `jtbl_80004D60` (the request switch's jump table; scope `literal`),
  `_vt.19N64ControllerSystem` (now emitted by the compiler; junk after it is
  `pad/main_80004E08`); .data `D_800766A0`-`D_80076880` (0x20-byte request messages, the first
  short is the request code; `D_800766C0`, code 0, is the reply; row added), `D_800768A0`
  (thread started), `D_800768A4` (callback after each read); .bss `D_800AE7C0`-`D_800AE880`
  (request, reply and SI queues with their buffers, the scheduler client).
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
| `func_80046BC0` | starts the thread, queries the controllers, binds a device per connected port | matching | `start` (paperboy-n64 has none) |
| `restart__19N64ControllerSystem` | disconnects all, re-queries, rebinds | matching | |
| `func_80046E40` | the controller thread (`extern "C"`) | matching | `threadEntry` (tentative: paperboy-n64) |
| `findOrDefault`, `findByPort` | `&devices[i]` | matching | |
| `func_800473B8` | sets `D_800768A4` (`extern "C"`) | matching | `setEventCallback` (tentative: paperboy-n64) |
| `pfsFreeBlocks` .. `pfsIsPlug`, `func_800474F8` | post one request and wait | matching | |
| `isAbsolute`, `isJoyport`, `getChangeCount` | status queries | matching | |
| `poll__19N64ControllerSysteml` | updates each enabled device | NON_MATCHING tier 2: `&devices[i]` kept as one pointer | |
| `shutdown__19N64ControllerSystem` | disconnects all, stops the thread, `init` | matching | |
| `startThread__19N64ControllerSystem` | creates the queues and the thread | matching | `startThread__19N64ControllerSystem` (tentative: paperboy-n64) |
| `refresh__19N64ControllerSystem` | posts the query request and waits | matching | `refresh__19N64ControllerSystem` (tentative: paperboy-n64) |
| `_._19N64ControllerSystem`, `__19N64ControllerSystem`, `init__19N64ControllerSystem` | lifecycle | matching | |
| `setSched__19N64ControllerSystemP7OSSched` | stores the scheduler | matching | `setSched__19N64ControllerSystemP7OSSched` (tentative: paperboy-n64) |

## Open questions
- `func_800474F8` posts request 0x17 (three `osMotorStop`s); paperboy-n64 left it unnamed.

## Reported to the coordinator
- Renames (tentative, paperboy-n64): `startThread__19N64ControllerSystem -> startThread__19N64ControllerSystem`,
  `refresh__19N64ControllerSystem -> refresh__19N64ControllerSystem`,
  `setSched__19N64ControllerSystemP7OSSched -> setSched__19N64ControllerSystemP7OSSched`, `func_80046E40 -> threadEntry`,
  `func_800473B8 -> setEventCallback` (the free functions want `Subsystem_Verb` names per
  `atlas/README.md`; paperboy-n64's are given as evidence).
- Makefile: `BUILD_VERSION=VERSION_J` for game code (evidence above).
