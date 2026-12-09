# src/seg3/cinema_sound — the sound scene element

## Summary
- Purpose: `CinemaSound` (vtable `_vt.11CinemaSound`), a subclass of the scene-element base
  `CinemaElement`: plays effect `effect` of one of the cinema player's sound banks
  (`SoundBank`, the player's array at 0x88, count at 0x84) on a voice
  (`MusSoundVoice`) with the parsed volume, pan, pitch, priority and loop flag; the player's
  update (`update__11CinemaSound`) stops it once the voice has finished. cinema_positional_sound's positioned sound
  derives from it.
- Strings: none. Data owned: the vtable, the 1.0f literals and jump table, all compiled
  (`#pragma implementation`: the functions from `resetSound` on are an inline tail emitted after
  the vtable, in reverse order of definition, so their literals follow it as in the ROM); then linker padding (`pad/seg3_80129C74`).
- Types: `include/types/cinema_sound.h`; a stand-in `include/types/unk_8012D950.h` for worker
  A's cinema player (only `bankCount` 0x84 and `banks` 0x88).
- Versions: none.

Tokens: 0x30 bank index (checked: parse error 0xF) and effect, 0x31 priority, 0x32 volume,
0x33 pitch, 0x34 pan, 0x35 loop. A block without a bank is parse error 0x13.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `begin__11CinemaSound` | vfunc2: takes a voice from the bank and starts it | vtable | matching | |
| `update__11CinemaSound` | update: stops (vfunc7) when the voice has finished | F5C80 `update__11CinemaScenel` | matching | |
| `stop__11CinemaSound` | vfunc7: gives the voice back to the bank | vtable | matching | |
| `resetSound__11CinemaSound` | clears the fields (volume, pitch 1.0) and the base's | `parseSound__11CinemaSoundP13GolFileParserP11CinemaScene` | matching | |
| `parseSoundToken__11CinemaSoundP13GolFileParserP11CinemaScenel` | parses one sound token; FALSE for others | here, FAC90 | matching | |
| `parseSound__11CinemaSoundP13GolFileParserP11CinemaScene` | parses the `{ }` block | F5C80 | matching | |
| `initSound__11CinemaSound` | clears the fields | constructor, FAC90 | matching | |
| `__11CinemaSound` | constructor | F5C80, FAC90's constructor | matching (asm label) | |
| `hasBank__11CinemaSound` | `bank != NULL` | F5C80 | matching | |
| `_._11CinemaSound` | the compiler's implicit destructor | vtable | matching (the implicit destructor, last in the inline tail; pass 8) | |

## Reported to the coordinator
- Renames: `__11CinemaSound -> __11CinemaSound`, `_._11CinemaSound -> _._11CinemaSound`,
  `_vt.11CinemaSound -> _vt.11CinemaSound` (auto).
- `include/types/unk_8012D950.h` is a stand-in for worker A's class (fields 0x84, 0x88).
