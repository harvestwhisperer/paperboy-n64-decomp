# src/main/tu_3DE00 — NullSoundVoice, eight empty virtuals

## Summary
- Purpose: the out-of-line bodies of a class's eight virtuals, all empty (two return 0), in
  reverse slot order (as `tu_D260`). No constructor stores the vtable; nothing references it.
  Placed between the sound source (`tu_3D640`) and the sound player (`tu_3DE40`), so probably a
  null audio interface; no evidence beyond that.
- Data owned: `.rodata` the vtable (compiled as `_vt.14NullSoundVoice`; atlas `_vt.14NullSoundVoice`), then
  junk (`pad/main_80003D88`).
- Types: `NullSoundVoice` in `include/types/audio.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `getBank__14NullSoundVoice` | `vfunc8`: returns 0 | vtable | matching | |
| `setPriority__14NullSoundVoice`…`setVolume__14NullSoundVoice` | `vfunc7`…`vfunc4`: empty | vtable | matching | |
| `isPlaying__14NullSoundVoice` | `vfunc3`: returns 0 | vtable | matching | |
| `stop__14NullSoundVoice`, `start__14NullSoundVoice` | `vfunc2`, `vfunc1`: empty | vtable | matching | |

## Reported to the coordinator
- Renames: `_vt.14NullSoundVoice _vt.14NullSoundVoice auto` (the compiler emits the vtable under that name).
