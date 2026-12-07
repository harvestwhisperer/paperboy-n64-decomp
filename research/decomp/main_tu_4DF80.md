# src/main/tu_4DF80 — sound-effect handles (SfxHandle) and sound banks (SfxBank)

## Summary
- Subsystem (`tu_4D370` … `tu_4E790`, `include/types/sfx.h`): the game's sound-effect layer
  over the audio driver. Named sounds (`SfxSound`, `tu_4E770`) live in one registry
  (`SfxRegistry`, `tu_4E790`, singleton `gSfxRegistry`); a sound bank (`SfxBank`, here) maps
  16-bit sound ids to sounds and is filled from `GAMEDATA\AUDIO\<name>.SRB` by `tu_4EE50`'s
  `SfxBank_ReadSrb` (W6); banks live in one list (`SfxBankList`, `tu_4E3C0`, singleton
  `gSfxBankList`); the player (`SfxPlayer`, `tu_4D370`, singleton `gSfxPlayer`) owns those two
  and eight voices (`tu_4C630`). A handle (`SfxHandle`, here) is what game objects hold (seg2
  `tu_BFF50` calls every method): it opens a bank by name and plays its sounds on a channel
  group through the player.
- `find__7SfxBankUs` picks one of a sound's variants in turn with the global counter
  `gSfxVariantCounter`.
- Strings: none. Data owned: `.data` `gSfxVariantCounter` (asm while the destructors are drafts).
  `gSfxPlayer`/`gSfxBankList` moved to their classes' TUs (`tu_4D370`/`tu_4E3C0`): each is set
  by its class's constructor and cleared by its destructor, and each 16-byte `.data` block is
  one TU's object.
- Types: all in `include/types/sfx.h`. Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `setVolume__9SfxHandleP10GameObjectlf`…`play__9SfxHandleP10GameObjectl` | handle: play / query / stop via the player | matching | |
| `close__9SfxHandle`, `open__9SfxHandlePCcP5Vec3f` | handle: close, open a bank | matching | |
| `_._9SfxHandle` | handle destructor | NON_MATCHING tier 1 (rename pending) | `_._9SfxHandle` |
| `__9SfxHandle` | handle constructor | matching (label) | `__9SfxHandle` |
| `setEntry__7SfxBanklUsP8SfxSound`…`setName__7SfxBankPCc` | bank: set entry, find (variants), allocate, free, init name | matching | |
| `_._7SfxBank` | bank destructor | NON_MATCHING tier 1 (rename pending) | `_._7SfxBank` |
| `__7SfxBank` | bank constructor | matching (label) | `__7SfxBank` |

## Compiler patterns
- The player call matches only with the player read into a local after the sound's data word
  (`s32 data = sound->unk10; player = gSfxPlayer; player->f(...)`).

## Reported to the coordinator
- Renames: `_._9SfxHandle _._9SfxHandle`, `_._7SfxBank _._7SfxBank`,
  `__9SfxHandle __9SfxHandle`, `__7SfxBank __7SfxBank` (auto).
- Data owners: `gSfxPlayer` → `tu_4D370`, `gSfxBankList` → `tu_4E3C0` (made; atlas `tu`).
