# src/main/spb_reader — the `.SPB` reader (named sounds)

## Summary
- Purpose: `SfxRegistry_ReadSpb(name)` parses `GAMEDATA\AUDIO\<name>.SPB`: groups, each with an
  optional name and a list of sounds `{ ... }` holding an effect name (token 0x29), a flag (0x2A),
  a skipped value (0x2B) and the volume in percent (0x2F, ends the sound). Every sound whose
  effect is found in the loaded sets (`findEffect__11SfxSetTablePCc`, `gSfxSetTable`) becomes an entry
  `SfxSound` of the table `gSfxRegistry` under the group's name (`add__11SfxRegistryPCc`, `sfx_registry`):
  effect id (set << 16 | index), volume / 100, flag. Called by `sfx_registry` (`loadTable__11SfxRegistryPCc`).
- Strings: `"GAMEDATA\AUDIO"`, `"SPB"`, `"GAMEDATA"`, the double 100.0, then junk (`pad/main_80005518`).
- Types: `SfxSound` (new, `include/types/audio.h`): the table entry, 0x20 bytes.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `SfxRegistry_ReadSpb` | read `<name>.SPB` | `sfx_registry` | matching | |

## Reported to the coordinator
- `SfxSound` is the class of `sfx_sound`/`sfx_registry` (W5): its constructor is `__8SfxSound`;
  fields from `add__11SfxRegistryPCc` and here. W5 should extend this definition rather than add one.
- `sfx_registry.h` (new): `gSfxRegistry`, `add__11SfxRegistryPCc`, `findInSet__11SfxRegistryPCcT1`.

## `SfxRegistry_ReadSpb`'s token loop
- loop.c hoists three of the four case constants out of the innermost loop and leaves the last (0x2F, `li $v0`) in place, so the loop had
  50 to 52 instructions then; what is left of it counts 42 (`cc1pln64 -dL`). The rest was code that is merged after register allocation:
  an `if` with two equal arms. A test of the effect name's first character with the copy in both arms gives 51 and the ROM's code.
  Which test and which case the original had can't be told; `flag`, `volume` as the condition, or the other cases, give other counts or registers.
- A single function: the same code at `-O2` and `-O3`; built `-O2`.
