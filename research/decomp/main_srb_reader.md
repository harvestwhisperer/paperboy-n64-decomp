# src/main/srb_reader — the `.SRB` reader (sound responses)

## Summary
- Purpose: `SfxBank_ReadSrb(name, sounds)` reads `GAMEDATA\AUDIO\<name>.SRB` if the file exists
  (`GolStream::findFile` != 8): a count, then per entry a kind (the token, 0x29 + kind) and a
  sound name, looked up in the named-sound table `gSfxRegistry` (`findInSet__11SfxRegistryPCcT1`, `sfx_registry`) and
  stored into `sounds` (`allocate__7SfxBankl` sizes it, `setEntry__7SfxBanklUsP8SfxSound` sets entry i; `sfx_handle`).
  Two game flags (`gCheatCodes` +0x24C, +0x250) replace the sounds of kinds 0 and 1 with
  `"SCREAM"` or `"METALBIG"`. Called by `sfx_bank_list` (`get__11SfxBankListPCc`, `load__11SfxBankListPCc`).
- Strings: `"SRB"`, `"GAMEDATA\AUDIO"` (in the function's asm while it is parked), `"GAMEDATA"`,
  `"SCREAM"`, `"METALBIG"`, junk after.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `SfxBank_ReadSrb` | read `<name>.SRB` into `sounds` | `sfx_bank_list` | NON_MATCHING tier 1 (one copy scheduled later) | |

## Reported to the coordinator
- `Unk_80128620` (`types/game.h`) needs two `u32` flags at 0x24C and 0x250 (the draft reads
  them through a word index); probably cheats or options that change the crash sounds.
- `sfx_handle.h` (new): `setEntry__7SfxBanklUsP8SfxSound`, `allocate__7SfxBankl` (W5's TU).
