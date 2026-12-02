# src/main/tu_4DF80 — sound-effect handles (Unk_8004D5DC) and sound banks (Unk_8004D7A0)

## Summary
- Subsystem (`tu_4D370` … `tu_4E790`, `include/types/sfx.h`): the game's sound-effect layer
  over the audio driver. Named sounds (`Unk_8004DB70`, `tu_4E770`) live in one registry
  (`Unk_8004DDA0`, `tu_4E790`, singleton `D_80076D80`); a sound bank (`Unk_8004D7A0`, here) maps
  16-bit sound ids to sounds and is filled from `GAMEDATA\AUDIO\<name>.SRB` by `tu_4EE50`'s
  `func_8004E250` (W6); banks live in one list (`Unk_8004DB44`, `tu_4E3C0`, singleton
  `D_80076D70`); the player (`Unk_8004D350`, `tu_4D370`, singleton `D_80076D50`) owns those two
  and eight voices (`tu_4C630`). A handle (`Unk_8004D5DC`, here) is what game objects hold (seg2
  `tu_BFF50` calls every method): it opens a bank by name and plays its sounds on a channel
  group through the player.
- `func_8004D614` picks one of a sound's variants in turn with the global counter
  `D_80076D60`.
- Strings: none. Data owned: `.data` `D_80076D60` (asm while the destructors are drafts).
  `D_80076D50`/`D_80076D70` moved to their classes' TUs (`tu_4D370`/`tu_4E3C0`): each is set
  by its class's constructor and cleared by its destructor, and each 16-byte `.data` block is
  one TU's object.
- Types: all in `include/types/sfx.h`. Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_8004D380`…`func_8004D4C8` | handle: play / query / stop via the player | matching | |
| `func_8004D524`, `func_8004D560` | handle: close, open a bank | matching | |
| `_._12Unk_8004D5DC` | handle destructor | NON_MATCHING tier 1 (rename pending) | `_._12Unk_8004D5DC` |
| `func_8004D5DC` | handle constructor | matching (label) | `__12Unk_8004D5DC` |
| `func_8004D5F0`…`func_8004D758` | bank: set entry, find (variants), allocate, free, init name | matching | |
| `_._12Unk_8004D7A0` | bank destructor | NON_MATCHING tier 1 (rename pending) | `_._12Unk_8004D7A0` |
| `func_8004D7A0` | bank constructor | matching (label) | `__12Unk_8004D7A0` |

## Compiler patterns
- The player call matches only with the player read into a local after the sound's data word
  (`s32 data = sound->unk10; player = D_80076D50; player->f(...)`).

## Reported to the coordinator
- Renames: `_._12Unk_8004D5DC _._12Unk_8004D5DC`, `_._12Unk_8004D7A0 _._12Unk_8004D7A0`,
  `func_8004D5DC __12Unk_8004D5DC`, `func_8004D7A0 __12Unk_8004D7A0` (auto).
- Data owners: `D_80076D50` → `tu_4D370`, `D_80076D70` → `tu_4E3C0` (made; atlas `tu`).
