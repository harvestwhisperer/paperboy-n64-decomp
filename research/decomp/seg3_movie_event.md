# src/seg3/movie_event — the movie event base class (MovieEvent)

## Summary
- Purpose: the base of a `.cdb` movie's events: a name, a `start`/`end` time, an `active`
  flag and the `prev`/`next` links of the movie's list of running events. Virtuals: update
  (`vfunc2(dt)`), two draw passes (`vfunc3`/`vfunc4`), start (`vfunc5`) and stop (`vfunc6`),
  which tell the movie set's listener (`MovieListener`, the cinema player of cinema_scene) through
  its slots 1/2. Also the two qsort comparators the movie sorts its events with.
- Strings: none.
- Data owned: `.rodata` `_vt.10MovieEvent` (the vtable, `_vt.10MovieEvent`; two junk words after it).
- Types: `MovieEvent`, `MovieListener` (the listener interface: one start/stop pair per event
  class) in `include/types/movie_event.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `MovieEvent_CompareEnd` | qsort order by `end` | `read__5MovieP11GolMovieSetP13GolFileParser` | matching | |
| `MovieEvent_CompareStart` | qsort order by `start` | `read__5MovieP11GolMovieSetP13GolFileParser` | matching | |
| `stop__10MovieEventP5MovieP13MovieListener` | `vfunc6`: stop (active = 0, listener slot 2) | vtables | matching | |
| `begin__10MovieEventP5MovieP13MovieListener` | `vfunc5`: start (active = 1, listener slot 1) | vtables | matching | |
| `drawTranslucent__10MovieEventP15GolRenderDevice`, `draw__10MovieEventP15GolRenderDevice`, `update__10MovieEventl` | `vfunc4`, `vfunc3`, `vfunc2`: empty | vtables | matching | |
| `clear__10MovieEvent` | clears the fields | ctor, dtor | matching | |
| `_._10MovieEvent` | destructor | vtables, subclass destructors | NON_MATCHING tier 1: matches, needs `_._10MovieEvent` | `_._10MovieEvent` |
| `__10MovieEvent` | constructor | subclass constructors | NON_MATCHING tier 1: matches, needs `__10MovieEvent` and `_vt.10MovieEvent` | `__10MovieEvent` |
| `isActive__10MovieEvent`…`getPrev__10MovieEvent` | accessors (active, duration, end, start, next, prev); nobody calls them (the inline tail of the class) | — | matching | |

## Open questions
- The accessors at the end are unreferenced: the class's inline members emitted by `#pragma
  implementation`. Written as ordinary functions in ROM order; the order is the same.

## Reported to the coordinator
- Renames: `_vt.10MovieEvent -> _vt.10MovieEvent`, `_._10MovieEvent -> _._10MovieEvent`,
  `__10MovieEvent -> __10MovieEvent` (auto, the class's vtable/ctor/dtor).
