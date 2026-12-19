# src/seg3/movie_model_event — the movie's model event (MovieModelEvent)

## Summary
- Purpose: a `.cdb` model event (token 0x2E): a model of the movie set's worlds, found by name
  (0x2F model, 0x30 jointed model, 0x31 bsp model: ": Unable to find model" / "jointed model" /
  "bsp model") or a world's billboard by index (0x32); while it runs it is placed (0x33),
  oriented (0x34), animated (jointed models: 0x2D, flags 0x10000) and drawn in the first or the
  second pass (by `GolModelEntity::vfunc9`), and plays material tracks (0x36: world, `.maf`,
  track, material, model slot) through material_anim_track.
- Data owned: `.rodata` `""`, the jump table, the three messages, `_vt.15MovieModelEvent` (the vtable), two
  1.0f; `.data` `gMovieModelEventHeapId` (the heap id of the tracks, setter `MovieModelEvent_SetHeapId`).
- Types: `MovieModelEvent`, `MovieModelEvent_Track` (`include/types/movie_model_event.h`).
- Versions: identical.
- Build: `-O3` (the Makefile's `O3_SRCS`), the source in its natural order: the small functions come out
  after the larger ones, in reverse order of definition. Matches whole in both versions.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `read__15MovieModelEventP11GolMovieSetP13GolFileParser` | reads the event | `readModels__5MovieP13GolFileParser` | matching | |
| `findModel__15MovieModelEvent` | finds the model and the tracks' `.maf`s | `findModels__5Movie` | matching | |
| `begin__15MovieModelEventP5MovieP13MovieListener` | `vfunc5`: start | vtable | matching | |
| `stop__15MovieModelEventP5MovieP13MovieListener` | `vfunc6`: stop | vtable | matching | |
| `drawTranslucent__15MovieModelEventP15GolRenderDevice`, `draw__15MovieModelEventP15GolRenderDevice` | `vfunc4`/`vfunc3`: draw (translucent / opaque) | vtable | matching | |
| `update__15MovieModelEventl` | `vfunc2`: update model and tracks | vtable | matching | |
| `freeTracks__15MovieModelEvent`, `clearModel__15MovieModelEvent` | free / clear | dtor, ctor | matching | |
| `_._15MovieModelEvent` | destructor | vtable | matching | `_._15MovieModelEvent` |
| `__15MovieModelEvent` | constructor | `readModels__5MovieP13GolFileParser` | matching | `__15MovieModelEvent` |
| `getTrack__15MovieModelEventl`…`getKind__15MovieModelEvent` | accessors | — | matching | |
| `MovieModelEvent_SetHeapId` | heap id setter | `loadSeg3__9GameState` | matching | |

## Open questions
- `model` is a `GolModelEntity*`; the finders return the world name tables' `void*` values
  (bsp models and billboards are other classes: cast).

## Reported to the coordinator
- The second `""` in `.rodata` (0x8012C82C) is padding before the vtable (`.align 3`), not a literal.
