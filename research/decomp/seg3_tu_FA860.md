# src/seg3/tu_FA860 — the sound scene element

## Summary
- Purpose: `Unk_80129C10` (vtable `_vt.12Unk_80129C10`), a subclass of the scene-element base
  `Unk_801296E8`: plays effect `effect` of one of the cinema player's sound banks
  (`Unk_80004100_Base`, the player's array at 0x88, count at 0x84) on a voice
  (`Unk_800041F0`) with the parsed volume, pan, pitch, priority and loop flag; the player's
  update (`func_80132604`) stops it once the voice has finished. tu_FAC90's positioned sound
  derives from it.
- Strings: none. Data owned: the vtable (stub, `#pragma interface`), the compiled 1.0f
  literals and jump table; then linker padding (`pad/seg3_80129C74`).
- Types: `include/types/unk_80129C10.h`; a stand-in `include/types/unk_8012D950.h` for worker
  A's cinema player (only `bankCount` 0x84 and `banks` 0x88).
- Versions: none.

Tokens: 0x30 bank index (checked: parse error 0xF) and effect, 0x31 priority, 0x32 volume,
0x33 pitch, 0x34 pan, 0x35 loop. A block without a bank is parse error 0x13.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80132530` | vfunc2: takes a voice from the bank and starts it | vtable | matching | |
| `func_80132604` | update: stops (vfunc7) when the voice has finished | F5C80 `func_8013038C` | matching | |
| `func_80132660` | vfunc7: gives the voice back to the bank | vtable | matching | |
| `func_801326AC` | clears the fields (volume, pitch 1.0) and the base's | `func_80132800` | matching | |
| `func_801326EC` | parses one sound token; FALSE for others | here, FAC90 | matching | |
| `func_80132800` | parses the `{ }` block | F5C80 | matching | |
| `func_801328D0` | clears the fields | constructor, FAC90 | matching | |
| `__12Unk_80129C10` | constructor | F5C80, FAC90's constructor | matching (asm label) | |
| `func_80132938` | `bank != NULL` | F5C80 | matching | |
| `_._12Unk_80129C10` | the compiler's implicit destructor | vtable | asm (emitted with the vtable) | `_._12Unk_80129C10` |

## Reported to the coordinator
- Renames: `__12Unk_80129C10 -> __12Unk_80129C10`, `_._12Unk_80129C10 -> _._12Unk_80129C10`,
  `_vt.12Unk_80129C10 -> _vt.12Unk_80129C10` (auto).
- `include/types/unk_8012D950.h` is a stand-in for worker A's class (fields 0x84, 0x88).
