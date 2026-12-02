# src/main/tu_3DE00 — Unk_80003D40, eight empty virtuals

## Summary
- Purpose: the out-of-line bodies of a class's eight virtuals, all empty (two return 0), in
  reverse slot order (as `tu_D260`). No constructor stores the vtable; nothing references it.
  Placed between the sound source (`tu_3D640`) and the sound player (`tu_3DE40`), so probably a
  null audio interface; no evidence beyond that.
- Data owned: `.rodata` the vtable (compiled as `_vt.12Unk_80003D40`; atlas `_vt.12Unk_80003D40`), then
  junk (`pad/main_80003D88`).
- Types: `Unk_80003D40` in `include/types/audio.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8003D200` | `vfunc8`: returns 0 | vtable | matching | |
| `func_8003D208`…`func_8003D220` | `vfunc7`…`vfunc4`: empty | vtable | matching | |
| `func_8003D228` | `vfunc3`: returns 0 | vtable | matching | |
| `func_8003D230`, `func_8003D238` | `vfunc2`, `vfunc1`: empty | vtable | matching | |

## Reported to the coordinator
- Renames: `_vt.12Unk_80003D40 _vt.12Unk_80003D40 auto` (the compiler emits the vtable under that name).
