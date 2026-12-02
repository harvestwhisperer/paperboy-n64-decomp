# src/main/tu_4E9C0 — the `.SPB` reader (named sounds)

## Summary
- Purpose: `func_8004DDC0(name)` parses `GAMEDATA\AUDIO\<name>.SPB`: groups, each with an
  optional name and a list of sounds `{ ... }` holding an effect name (token 0x29), a flag (0x2A),
  a skipped value (0x2B) and the volume in percent (0x2F, ends the sound). Every sound whose
  effect is found in the loaded sets (`func_8004C590`, `D_80076D40`) becomes an entry
  `Unk_8004DB70` of the table `D_80076D80` under the group's name (`func_8004DC54`, `tu_4E790`):
  effect id (set << 16 | index), volume / 100, flag. Called by `tu_4E790` (`func_8004DB90`).
- Strings: `"GAMEDATA\AUDIO"`, `"SPB"`, `"GAMEDATA"` (in the function's asm while it is parked),
  then junk (`D_80005510`, us only).
- Types: `Unk_8004DB70` (new, `include/types/audio.h`): the table entry, 0x20 bytes.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8004DDC0` | read `<name>.SPB` | `tu_4E790` | NON_MATCHING tier 1 (one register in the switch) | |

## Reported to the coordinator
- `Unk_8004DB70` is the class of `tu_4E770`/`tu_4E790` (W5): its constructor is `func_8004DB70`;
  fields from `func_8004DC54` and here. W5 should extend this definition rather than add one.
- `tu_4E790.h` (new): `D_80076D80`, `func_8004DC54`, `func_8004DBAC`.
