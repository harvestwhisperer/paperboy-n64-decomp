# src/seg3/movie_light_event — the movie's light event (MovieLightEvent)

## Summary
- Purpose: a `.cdb` light event (token 0x3A): a directional light (`Unk_801476D4`, colour
  token 0x38, direction 0x39) that is one of the movie's (up to three) lights while the event
  runs; token 0x3C makes it flicker (on/off times in 1/30 s frames, kept in milliseconds).
- Data owned: `.rodata` 33.333328f (ms per frame), the jump table, `_vt.15MovieLightEvent` (the vtable;
  two junk words after it).
- Types: `MovieLightEvent` (`include/types/movie_light_event.h`). No constructor in the TU: it is
  implicit and inlined into the movie's `readLights__5MovieP13GolFileParser` (movie), which reaches the vtable
  through `.set _vt.15MovieLightEvent, _vt.15MovieLightEvent` here. The destructor is implicit too.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `read__15MovieLightEventP13GolFileParser` | reads the event | `readLights__5MovieP13GolFileParser` | matching | |
| `update__15MovieLightEventl` | `vfunc2`: flicker | vtable | matching | |
| `stop__15MovieLightEventP5MovieP13MovieListener` | `vfunc6`: stop (removes the light) | vtable | matching | |
| `begin__15MovieLightEventP5MovieP13MovieListener` | `vfunc5`: start (adds the light) | vtable | matching | |
| `_._15MovieLightEvent` | implicit destructor | vtable | NON_MATCHING tier 2 | `_._15MovieLightEvent` |

## Reported to the coordinator
- Renames: `_vt.15MovieLightEvent -> _vt.15MovieLightEvent`, `_._15MovieLightEvent -> _._15MovieLightEvent`.
- The colour is set through `PackedColor::set__11PackedColorT0` from a `ColorRGBA` local, cast
  (`*(PackedColor*)&c`): the ROM builds the bytes on the stack without the class's constructor.
