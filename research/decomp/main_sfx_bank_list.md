# src/main/sfx_bank_list — SfxBankList, the sound-bank list

## Summary
- Purpose: the list of loaded sound banks (singleton `gSfxBankList`, set by the constructor,
  cleared by the destructor): `get__11SfxBankListPCc` returns a bank by name, loading
  `GAMEDATA\AUDIO\<name>.SRB` (`SfxBank_ReadSrb`, `srb_reader`) as a new `SfxBank` when
  missing; the array grows 20 at a time. Subsystem overview: `main_sfx_handle.md`.
- Data owned: `.data` `gSfxBankList` (moved here from `sfx_handle`; asm while drafts remain).
- Types: `include/types/sfx.h`. Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `get__11SfxBankListPCc` | bank by name, load if missing | matching | |
| `load__11SfxBankListPCc`, `grow__11SfxBankList` | load a bank; grow the array | matching | |
| `releaseAll__11SfxBankList` | free all banks | NON_MATCHING tier 1 (calls the bank destructor by its pending name) | |
| `activate__11SfxBankList` | activate | matching | |
| `_._11SfxBankList` | destructor | NON_MATCHING tier 1 (rename pending) | `_._11SfxBankList` |
| `__11SfxBankList` | constructor | matching (label) | `__11SfxBankList` |

## Compiler patterns
- `get__11SfxBankListPCc`'s search loop keeps its test at the top only with a local declared in the
  loop body (`s32 cmp = ...`): see `main_string_hash_table.md`.
