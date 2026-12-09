# src/seg3/cinema_positional_sound — the positioned sound scene element

## Summary
- Purpose: `CinemaPositionalSound` (vtable `_vt.21CinemaPositionalSound`), derived from cinema_sound's sound element
  `CinemaSound`: plays the effect as a sound source (`MusSoundSource`, from the bank's vfunc9)
  with squared min/max distances, placed at a fixed position (token 0x39), at the attached
  object (0x3A) or at a joint of the attached jointed model (0x3B), and keeps the source's
  position and velocity on it while it plays (`updatePositional__21CinemaPositionalSound`, from the player's update).
- Strings: none. Data owned: the vtable (compiled, `#pragma implementation`: the two resets
  and the constructor are an inline tail after it, in reverse order of definition), the
  compiled jump table and the 100.0f/500.0f literals of its two resets; then linker padding
  (`pad/seg3_80129CE8`).
- Types: `include/types/cinema_positional_sound.h`.
- Versions: none.

`flags`: 1 fixed position, 2 at the object, 4 at joint `joint`, 8 the source has been heard
playing (the update stops the element once it is not any more).

`startAt__21CinemaPositionalSoundP5Vec3fN21` (vfunc3) has `startSourceAt__21CinemaPositionalSoundP5Vec3f`'s body inlined; the source keeps it once, as a
`static inline` helper used by both. It sets the volume through `voice` (cinema_sound's field,
unused by this class and normally NULL), not through the source: likely a game bug.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `parsePositional__21CinemaPositionalSoundP13GolFileParserP11CinemaScene` | parses the `{ }` block: 0x37 min, 0x38 max distance, 0x39 position, 0x3A object, 0x3B joint, FA860's and the base's tokens | F5C80 | matching | |
| `startAt__21CinemaPositionalSoundP5Vec3fN21` | vfunc3: starts at the event's position unless it follows an object or `pos` | vtable | matching | |
| `updatePositional__21CinemaPositionalSound` | update: follows the object/joint; stops when finished | F5C80 `update__11CinemaScenel` | matching | |
| `stop__21CinemaPositionalSound` | vfunc7: gives the source back to the bank | vtable | matching | |
| `attachJointed__21CinemaPositionalSoundP14GolModelEntity` | vfunc6: takes the jointed model (as object too), starts | vtable | matching | |
| `attachEntity__21CinemaPositionalSoundP14GolWorldEntity` | vfunc4: takes the object, starts | vtable | matching | |
| `startSourceAt__21CinemaPositionalSoundP5Vec3f` | starts the source at a position | `begin__21CinemaPositionalSound` | matching | |
| `begin__21CinemaPositionalSound` | vfunc2: starts at the joint, `pos` or the object, with its velocity | vtable | matching | |
| `resetPositional__21CinemaPositionalSound` | clears the fields, FA860's and the base's | `parsePositional__21CinemaPositionalSoundP13GolFileParserP11CinemaScene` | matching | |
| `initPositional__21CinemaPositionalSound` | the same (its own literals) | constructor | matching | |
| `__21CinemaPositionalSound` | constructor | F5C80 | matching (asm label) | |
| `_._21CinemaPositionalSound` | the compiler's implicit destructor | vtable | matching (the implicit destructor, last in the inline tail; pass 8) | |

## Reported to the coordinator
- Renames: `__21CinemaPositionalSound -> __21CinemaPositionalSound`, `_._21CinemaPositionalSound -> _._21CinemaPositionalSound`,
  `_vt.21CinemaPositionalSound -> _vt.21CinemaPositionalSound` (auto).
