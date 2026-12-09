# src/seg3/cinema_color_ramp — a scene element that ramps three values into its object

## Summary
- Purpose: `CinemaColorRamp` (vtable `_vt.15CinemaColorRamp`), a subclass of the scene-element base
  `CinemaElement`. While running it steps three values from `start` by `rate` per second
  (the cinema player cinema_scene calls `update__15CinemaColorRampf` with the frame time) and hands them, with
  three constants, to its object through `GolWorldEntity::vfunc10` (`CinemaColorRamp_Arg`); stopping
  calls the object's vfunc11. The values look like a colour or light ramp (integers, three per
  group); no string names it.
- Strings: none. Data owned: the vtable (compiled: the header has no `#pragma interface`; `begin` is the key function).
- Types: `include/types/cinema_color_ramp.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `apply__15CinemaColorRamp` | hands the constants and the current values (truncated) to unk4->vfunc10 | here | matching | |
| `update__15CinemaColorRampf` | update(dt): steps the values when a step is at least one unit | F5C80 `update__11CinemaScenel` | matching | |
| `stop__15CinemaColorRamp` | vfunc7: stops; unk4->vfunc11 | vtable | matching | |
| `attachModel__15CinemaColorRampP14GolWorldEntity` | vfunc5: takes the object if it has none, starts | vtable | matching | |
| `begin__15CinemaColorRamp` | vfunc2: starts from `start` | vtable | matching | |
| `resetRamp__15CinemaColorRamp` | clears the fields and the base's | none | matching | |
| `parseRamp__15CinemaColorRampP13GolFileParserP11CinemaScene` | parses the `{ }` block: 0x2C constants, 0x2D start, 0x2E rate, else the base's tokens | F5C80 `readColorRamps__11CinemaSceneP13GolFileParser` | matching | |
| `initRamp__15CinemaColorRamp` | clears the fields | constructor | matching | |
| `__15CinemaColorRamp` | constructor | F5C80 | matching (asm label; the vtable through `.set _vt...`) | |
| `_._15CinemaColorRamp` | the compiler's implicit destructor | vtable | matching (the implicit destructor, emitted after the vtable; pass 8) | |

## Reported to the coordinator
- Renames: `__15CinemaColorRamp -> __15CinemaColorRamp`, `_._15CinemaColorRamp -> _._15CinemaColorRamp`,
  `_vt.15CinemaColorRamp -> _vt.15CinemaColorRamp` (auto).
