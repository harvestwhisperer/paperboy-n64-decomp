# src/main/tu_4E9C0 — the `.SPB` reader (named sounds)

## Summary
- Purpose: `SfxRegistry_ReadSpb(name)` parses `GAMEDATA\AUDIO\<name>.SPB`: groups, each with an
  optional name and a list of sounds `{ ... }` holding an effect name (token 0x29), a flag (0x2A),
  a skipped value (0x2B) and the volume in percent (0x2F, ends the sound). Every sound whose
  effect is found in the loaded sets (`findEffect__11SfxSetTablePCc`, `gSfxSetTable`) becomes an entry
  `SfxSound` of the table `gSfxRegistry` under the group's name (`add__11SfxRegistryPCc`, `tu_4E790`):
  effect id (set << 16 | index), volume / 100, flag. Called by `tu_4E790` (`loadTable__11SfxRegistryPCc`).
- Strings: `"GAMEDATA\AUDIO"`, `"SPB"`, `"GAMEDATA"` (in the function's asm while it is parked),
  then junk (`D_80005510`, us only).
- Types: `SfxSound` (new, `include/types/audio.h`): the table entry, 0x20 bytes.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `SfxRegistry_ReadSpb` | read `<name>.SPB` | `tu_4E790` | NON_MATCHING tier 1 (one register in the switch) | |

## Reported to the coordinator
- `SfxSound` is the class of `tu_4E770`/`tu_4E790` (W5): its constructor is `__8SfxSound`;
  fields from `add__11SfxRegistryPCc` and here. W5 should extend this definition rather than add one.
- `tu_4E790.h` (new): `gSfxRegistry`, `add__11SfxRegistryPCc`, `findInSet__11SfxRegistryPCcT1`.
