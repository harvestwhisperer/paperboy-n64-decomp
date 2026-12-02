# src/main/tu_3D640 — Unk_80003CE8, the sound source (3D attenuation, pan, Doppler)

## Summary
- Purpose: a sound source with an input volume and pitch, a position and velocity, and the
  outputs it computes for a voice: volume attenuated by distance (full up to `minDist2`, silent
  from `maxDist2`, squared distances; linear in between with a listener, inverse-square without
  one), pan from the side component (±0.7 by the sign of the listener's `unk30` axis), and the
  Doppler pitch `pitch * c / (c - v)` with `c` the speed of sound (343, `v` clamped at 171.5).
  `vfunc6(listeners)` mixes the result over all active listeners (loudest volume, volume-weighted
  pan and pitch); without listeners the position is taken relative to the origin.
- Strings: none. Literals: 0.7, -0.7, -1, 171.5, 343, 1.0, 8, 1024.
- Data owned: `.rodata` the literals, `_vt.12Unk_80003CE8`, then junk (`pad/main_80003D38`).
- Types: `Unk_80003CE8` in `include/types/unk_80003CE8.h` (`#pragma interface`).
- Versions: identical.
- Emission: the vtable precedes the literals of `vfunc6` and the constructor, and no virtual is
  defined before it; the compiler only emits such a vtable under `#pragma implementation`, with
  every later body deferred (inline, reverse order). Since `vfunc6` is parked, the vtable stays
  `INCLUDE_RODATA` and the header is interface-only, so all bodies are ordinary, in ROM order.
  (With the three drafts matched, `#pragma implementation` plus inline bodies in reverse ROM order
  emits the whole TU; checked function by function.)

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8003CA40` | outputs without a listener | `vfunc6` | NON_MATCHING tier 2 (zero constant register) | |
| `func_8003CC08` | outputs for one listener | `vfunc6` | NON_MATCHING tier 2 (one more saved register) | |
| `func_8003CE94` | volume / player's sfx volume (`Unk_80003BF8::unkC`) | | matching | |
| `func_8003CEE8` | set volume × player's sfx volume | `Unk_80004100::vfunc8`/`vfunc9` | matching | |
| `func_8003CF48`…`func_8003CF68` | `vfunc5`…`vfunc1`: defaults (empty / 0) | vtable | matching | |
| `func_8003CF70` | `vfunc6(listeners)`: mix over listeners | `Unk_80004090::vfunc6` | NON_MATCHING tier 1 (init order of three accumulators) | |
| `_._12Unk_80003CE8`, `__12Unk_80003CE8` | destructor, constructor | `Unk_80004090` | matching | |
| `func_8003D12C` | set min/max distance (squared) | | matching | |
| `func_8003D150`…`func_8003D1A8` | get/set velocity, get/set position | | matching | |
| `func_8003D1C8`…`func_8003D1F4` | get pan, out pitch, pitch; set pitch; get out volume | | matching | |

## Open questions
- `vfunc6`'s accumulators: GCC gives the ROM's registers only with an init order that is not the
  ROM's (tried every declaration/initialisation order and chained assignments).
