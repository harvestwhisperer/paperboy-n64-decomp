# src/seg3/cinema_fade — the fade scene element

## Summary
- Purpose: `CinemaFade` (vtable `_vt.10CinemaFade`), a subclass of the scene-element base
  `CinemaElement`: starting it starts a fade in the cinema player's fade pool (screen_fade_pool) with
  its colour, material (looked up by name in the render device) and duration; flag 1 fades in,
  flag 2 out. Stopping it stops the fade.
- Strings: none. Data owned: the vtable (compiled: the header has no `#pragma interface`; `begin` is the key function).
- Types: `include/types/cinema_fade.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `parseFade__10CinemaFadeP13GolFileParserP11CinemaSceneP14ScreenFadePoolP15GolRenderDevice` | parses the `{ }` block: 0x61 duration, 0x62 direction (0x63 in, 0x64 out), 0x65 material name, 0x66 colour, else the base's tokens; looks the material up | F5C80 | matching | |
| `pollFade__10CinemaFade` | forgets the fade once it has finished | — | matching | |
| `stop__10CinemaFade` | vfunc7: stops the fade | vtable | matching | |
| `begin__10CinemaFade` | vfunc2: starts a fade, sets its colour | vtable | matching | |
| `resetFade__10CinemaFade` | clears the fields and the base's | — | matching | |
| `initFade__10CinemaFade` | clears the fields | constructor | matching | |
| `__10CinemaFade` | constructor | F5C80 | matching (asm label; the vtable through `.set _vt...`) | |
| `_._10CinemaFade` | the compiler's implicit destructor | vtable | matching (the implicit destructor, emitted after the vtable; pass 8) | |

## Reported to the coordinator
- Renames: `__10CinemaFade -> __10CinemaFade`, `_._10CinemaFade -> _._10CinemaFade`,
  `_vt.10CinemaFade -> _vt.10CinemaFade` (auto).
