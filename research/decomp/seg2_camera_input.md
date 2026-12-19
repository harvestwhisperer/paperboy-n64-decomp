# src/seg2/camera_input — CameraInput, the rider's input handler

## Summary
- Purpose: `CameraInput : InputHandler` (0x6C bytes, built by `game_session` twice) drives an
  `CameraDriver` (`unk68`): `vfunc3` drains the input queue; event codes 10..17 set the steering
  values `unk1B0`/`unk1B8` to ±0.01 or 0 (the same stores as camera_driver's `pitchPlusOff__12CameraDriver`..
  `yawPlus__12CameraDriver`, with this TU's own copies of the literals: those setters were inline in the
  original header), 18/20 raise/lower the step, 22..37 call slots 63..78, 38 the bike's
  `cycleZoom__11ChaseCamera` (`gChaseCamera`), 40 the player's slot 37; 0 and 2 clear the queue and return 0
  / 2. `vfunc4(a)` passes `a` and the pair `unk54` to `unk68`'s slot 61.
- Strings: none. Data owned: `.rodata` the jump table (literal), four literals (±0.01), the
  vtable `_vt.11CameraInput` (`_vt.11CameraInput`, emitted here; `game_session`'s asm reaches it through
  an alias), then linker junk (`pad/seg2_800B56F8`).
- Types: `CameraInput` (`include/types/camera_input.h`).
- Versions: identical.
- Emission: all ordinary, ROM order (`vfunc3`, `vfunc4`, `vfunc2`, `vfunc5`, `vfunc1`); case bodies
  in the order 10, 12, 11/13, 14, 16, 15/17, 18, 20, 22..38, 40, 2, 0.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `processEvents__11CameraInput` | `vfunc3`: drain the queue into the rider | vtable | matching | |
| `updateAnalog__11CameraInputl` | `vfunc4(a)`: `unk68->vfunc61(a, unk54[0], unk54[1], 0)` | vtable | matching | |
| `clearState__11CameraInput`, `release__11CameraInput` | `vfunc2`, `vfunc5`: empty | vtable | matching | |
| `reset__11CameraInput` | `vfunc1`: reset, then `vfunc2` | vtable, `game_session` | matching | |

## Reported to the coordinator
- Renames: `_vt.11CameraInput -> _vt.11CameraInput` (auto); then drop the alias.
