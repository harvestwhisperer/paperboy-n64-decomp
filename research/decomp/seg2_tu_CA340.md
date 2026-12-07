# src/seg2/tu_CA340 — Unk_800B9528, a pulsing round object

## Summary
- Purpose: `Unk_800B9528` (`include/types/unk_800B9528.h`, 0x150 bytes) derives from
  `Unk_800B9300` (tu_C2F00) and adds `pulse` (0x14C). Its update (vfunc26) sets the model's
  scale to `cos(t) * cos(3t) / 2 + 1.5` with `t = frame * 0.003` (`D_801274D0`'s frame count) and
  marks its bounds stale; with a description of kind 9 it moves just above `*D_8012765C`
  instead. Its draw (vfunc27) passes `(pulse - 1) * 200` to the render device's vfunc46 around
  `Unk_800B8BC8::vfunc27` (the base's draw, skipping Unk_800B9300's). Made by tu_BA380 (0x150).
- Data owned: `.rodata` the floats of vfunc26/vfunc27 (`literal`), the vtable `_vt.12Unk_800B9528`
  (`INCLUDE_RODATA`, after an `.align 3`), 2.0f (`D_800B9710`, `literal`), then junk
  (`pad/seg2_800B9714`, added by `obj_fit.py`).
- Types: `GolApp::unk78` is the render device (`GolRenderDevice*`, cast here);
  `D_8012765C` (tu_98F50) is declared `Vec3f*` in a new `src/seg2/tu_98F50.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80101F60` | vfunc26: pulse the scale, update | vtable | matching | |
| `func_801020A4` | vfunc27: draw with the pulse | vtable | matching | |
| `_._12Unk_800B9528` | destructor | vtable | NON_MATCHING tier 1: needs its atlas name | `_._12Unk_800B9528` |
| `func_80102180` | constructor | tu_BA380 | NON_MATCHING tier 1: needs the vtable's name | `__12Unk_800B9528` |
| `func_801021B4` | vfunc24: Unk_800B9300's | vtable | matching | |
| `func_801021D0` | vfunc57: reset, pulse = 2 | vtable | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B9528 -> _._12Unk_800B9528`, `_vt.12Unk_800B9528 -> _vt.12Unk_800B9528` (auto).
- `GolApp::unk78` (`include/types/app.h`) is a `GolRenderDevice*`.
- `D_801274D0` (tu_97030, L) is an `Unk_800B49A4*`: R2 defines a minimal `Unk_800B49A4`
  (`include/types/unk_800B49A4.h`: `frame` at 0x3C, `unk34`, the timer methods) and casts.
