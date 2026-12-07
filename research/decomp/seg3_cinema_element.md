# src/seg3/cinema_element — the scene-element base class and the cinema player's bindings

## Summary
- Purpose: `CinemaElement`, the base of seg3's scene elements (vtable `_vt.13CinemaElement`, 7 slots):
  each element is attached to up to three world objects (any model, a model or bsp model, a
  jointed model), found by name while the cinema player (cinema_scene) parses its `.ceb` file, or
  handed over by a movie event. Also `CinemaEffect`, the player's named binding of an element,
  whose methods forward one kind of movie event each to the element.
- Strings: ": unable to find jointed model" (`D_80129690`, also seg3's load address for
  game_state/tu_8660, so it stays a stub), ": unable to find model", ": unable to find bsp model",
  `""` (`__assert`).
- Data owned: `.rodata` only: the strings, the vtable `_vt.13CinemaElement` (stub: `#pragma interface`
  keeps the compiler from emitting it until the constructor and destructor carry their names),
  the 1.0f of `getJointAxes__13CinemaElementlP5Vec3fT2`; then 4 bytes of linker padding (`pad/seg3_8012972C`).
- Types: `include/types/cinema_element.h` (`CinemaElement`), `include/types/cinema_effect.h`
  (`CinemaEffect`, `CinemaEffect_Event`).
- Versions: none.

The base virtuals form a chain: attaching a jointed model (vfunc6) falls back to vfunc5, then to
vfunc4, then to vfunc2 (start), each only while the element is not started; subclasses override
them to store the object first (`if (unk == NULL) unk = arg;`). vfunc7 stops the element.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `parseModel__13CinemaElementP13GolFileParserP11CinemaSceneUl` | parses tokens 0x5D/0x5E/0x5F: attaches the named jointed model / model / bsp model (asserts if missing); else a parse error | FA220, FAC90, FB9B0, FBD10 parsers | matching | `CinemaElement::ParseModel` (tentative) |
| `getJointAxes__13CinemaElementlP5Vec3fT2` | world directions of a joint's x and z axes | FA220 | matching | |
| `getJointPosition__13CinemaElementlP5Vec3f` | world position of a joint (scaled by the model's scale and radius) | FA220, FAC90 | matching | |
| `stop__13CinemaElement` | vfunc7: stop (empty) | vtable | matching | |
| `attachJointed__13CinemaElementP14GolModelEntity` | vfunc6(jointed): vfunc5 unless started | vtable | matching | |
| `attachModel__13CinemaElementP14GolWorldEntity` | vfunc5(entity): vfunc4 unless started | vtable | matching | |
| `attachEntity__13CinemaElementP14GolWorldEntity` | vfunc4(entity): vfunc2 unless started | vtable | matching | |
| `startAt__13CinemaElementP5Vec3fN21` | vfunc3(pos, a, b): vfunc2 unless started | vtable | matching | |
| `begin__13CinemaElement` | vfunc2: start (empty) | vtable | matching | |
| `reset__13CinemaElement` | clears the attachments and `started` | constructor, subclasses' resets | matching | |
| `_._13CinemaElement` | destructor | subclasses' destructors | parked: matches; needs `_._13CinemaElement` | |
| `__13CinemaElement` | constructor | subclasses' constructors | matching (asm label; the vtable through `.set _vt...`) | |
| `clearStarted__13CinemaElement` | `started = FALSE` | — | matching | |
| `setStarted__13CinemaElement` | `started = TRUE` | — | matching | |
| `onModelEvent__12CinemaEffectP10MovieEvent` | attach event: by kind, vfunc6 (2), vfunc5 (1, 3) or vfunc4 | F5C80 | matching | |
| `onLightEvent__12CinemaEffectP10MovieEvent` | event: vfunc2 | F5C80 | matching | |
| `onAmbientEvent__12CinemaEffectP10MovieEvent` | event: vfunc2 (same body) | F5C80 | matching | |
| `onPlaceEvent__12CinemaEffectP10MovieEvent` | place event: vfunc3 with three vectors | F5C80 | matching | |
| `onCameraEvent__12CinemaEffectP10MovieEvent` | event naming an attach event: vfunc6 with its object, else vfunc2 | F5C80 | matching | |
| `onEvent__12CinemaEffect` | event: vfunc2 (same body) | F5C80 | matching | |
| `bind__12CinemaEffectlP13CinemaElement` | sets `active` and the element | F5C80 | matching | |
| `__12CinemaEffect` | binding constructor | F5C80 (`new[]`) | matching (asm label) | |

Each event method stops the element (vfunc7) instead while the binding is inactive.

## Open questions
- The event struct (`CinemaEffect_Event`) is only what these methods read; its owner is the
  movie code (movie_set / cinema_scene).
- `D_80129690` is used by game_state and game_context as seg3's start address: that is the segment's
  `.rodata` start (`seg3_VRAM`), not this string; with a segsym there, the string can become a
  literal.

## Reported to the coordinator
- Renames: `_._13CinemaElement -> _._13CinemaElement`, `__13CinemaElement -> __13CinemaElement`,
  `__12CinemaEffect -> __12CinemaEffect`, `_vt.13CinemaElement -> _vt.13CinemaElement` (auto).
