# src/seg2/pulsing_object — PulsingObject, a pulsing round object

## Summary
- Purpose: `PulsingObject` (`include/types/pulsing_object.h`, 0x150 bytes) derives from
  `ScriptedObject` (scripted_object) and adds `pulse` (0x14C). Its update (vfunc26) sets the model's
  scale to `cos(t) * cos(3t) / 2 + 1.5` with `t = frame * 0.003` (`gRoundClock`'s frame count) and
  marks its bounds stale; with a description of kind 9 it moves just above `*gChaseCamera`
  instead. Its draw (vfunc27) passes `(pulse - 1) * 200` to the render device's vfunc46 around
  `GameObject::vfunc27` (the base's draw, skipping ScriptedObject's). Made by game_object_manager (0x150).
- Data owned: `.rodata` the floats of vfunc26/vfunc27 (`literal`), the vtable `_vt.13PulsingObject`
  (compiled), 2.0f (`D_800B9710`, `literal`), then junk
  (`pad/seg2_800B9714`, added by `obj_fit.py`).
- Built `-O3`. `advance` is in place (its literals come before the vtable), so it has more than 80 RTL instructions: it reads
  its fields through inline getters (81 with the ones written; which ones the original had can't be told).
- Types: `GolApp::unk78` is the render device (`GolRenderDevice*`, cast here);
  `gChaseCamera` (chase_camera) is declared `Vec3f*` in a new `src/seg2/chase_camera.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `advance__13PulsingObjectl` | vfunc26: pulse the scale, update | vtable | matching | |
| `render__13PulsingObject` | vfunc27: draw with the pulse | vtable | matching | |
| `_._13PulsingObject` | destructor | vtable | NON_MATCHING tier 1: needs its atlas name | `_._13PulsingObject` |
| `__13PulsingObject` | constructor | game_object_manager | NON_MATCHING tier 1: needs the vtable's name | `__13PulsingObject` |
| `release__13PulsingObject` | vfunc24: ScriptedObject's | vtable | matching | |
| `reset__13PulsingObject` | vfunc57: reset, pulse = 2 | vtable | matching | |

## Reported to the coordinator
- Renames: `_._13PulsingObject -> _._13PulsingObject`, `_vt.13PulsingObject -> _vt.13PulsingObject` (auto).
- `GolApp::unk78` (`include/types/app.h`) is a `GolRenderDevice*`.
- `gRoundClock` (round_clock, L) is an `Unk_800B49A4*`: R2 defines a minimal `Unk_800B49A4`
  (`include/types/unk_800B49A4.h`: `frame` at 0x3C, `unk34`, the timer methods) and casts.
