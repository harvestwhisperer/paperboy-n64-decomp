# src/main/tu_4EE50 — the `.SRB` reader (sound responses)

## Summary
- Purpose: `func_8004E250(name, sounds)` reads `GAMEDATA\AUDIO\<name>.SRB` if the file exists
  (`GolStream::findFile` != 8): a count, then per entry a kind (the token, 0x29 + kind) and a
  sound name, looked up in the named-sound table `D_80076D80` (`func_8004DBAC`, `tu_4E790`) and
  stored into `sounds` (`func_8004D6B8` sizes it, `func_8004D5F0` sets entry i; `tu_4DF80`).
  Two game flags (`D_80128620` +0x24C, +0x250) replace the sounds of kinds 0 and 1 with
  `"SCREAM"` or `"METALBIG"`. Called by `tu_4E3C0` (`func_8004D7C0`, `func_8004D908`).
- Strings: `"SRB"`, `"GAMEDATA\AUDIO"` (in the function's asm while it is parked), `"GAMEDATA"`,
  `"SCREAM"`, `"METALBIG"`, junk after.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004E250` | read `<name>.SRB` into `sounds` | `tu_4E3C0` | NON_MATCHING tier 1 (one copy scheduled later) | |

## Reported to the coordinator
- `Unk_80128620` (`types/game.h`) needs two `u32` flags at 0x24C and 0x250 (the draft reads
  them through a word index); probably cheats or options that change the crash sounds.
- `tu_4DF80.h` (new): `func_8004D5F0`, `func_8004D6B8` (W5's TU).
