# src/main/spb_reader — the `.SPB` reader (named sounds)

## Summary
- Purpose: `SfxRegistry_ReadSpb(name)` parses `GAMEDATA\AUDIO\<name>.SPB`: groups, each with an
  optional name and a list of sounds `{ ... }` holding an effect name (token 0x29), a flag (0x2A),
  a skipped value (0x2B) and the volume in percent (0x2F, ends the sound). Every sound whose
  effect is found in the loaded sets (`findEffect__11SfxSetTablePCc`, `gSfxSetTable`) becomes an entry
  `SfxSound` of the table `gSfxRegistry` under the group's name (`add__11SfxRegistryPCc`, `sfx_registry`):
  effect id (set << 16 | index), volume / 100, flag. Called by `sfx_registry` (`loadTable__11SfxRegistryPCc`).
- Strings: `"GAMEDATA\AUDIO"`, `"SPB"`, `"GAMEDATA"` (in the function's asm while it is parked),
  then junk (`D_80005510`, us only).
- Types: `SfxSound` (new, `include/types/audio.h`): the table entry, 0x20 bytes.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `SfxRegistry_ReadSpb` | read `<name>.SPB` | `sfx_registry` | NON_MATCHING tier 1 (one register in the switch) | |

## Reported to the coordinator
- `SfxSound` is the class of `sfx_sound`/`sfx_registry` (W5): its constructor is `__8SfxSound`;
  fields from `add__11SfxRegistryPCc` and here. W5 should extend this definition rather than add one.
- `sfx_registry.h` (new): `gSfxRegistry`, `add__11SfxRegistryPCc`, `findInSet__11SfxRegistryPCcT1`.

## Open: `SfxRegistry_ReadSpb` (pass 15, about 45 variants)
- One register: the last case constant of the token `switch` (0x2F) is `li $v0` in the ROM and `li $a3` in the draft. loop.c hoists
  the other three constants out of the innermost loop (reload builds them again in `$a3`) and leaves the last one in place.
  It stops once 61 - 3 * (moved) falls below the loop's instruction count: the source's loop had 50 to 52 instructions there
  (or two more hoisted values ahead of the `switch`), the draft's has 42 (`cc1pln64 -dL`). They leave no other trace.
- Padding the loop with 8 instructions confirms the threshold. Tried without effect: types of `done`/`flag`/`volume`, `do`/`while`, locals for the token and
  the values, inline readers, `DEBUG_ASSERT` in every place, empty cases (five cases make a jump table).
- A single function: nothing tells `-O2` from `-O3`, the draft is the same at both.
