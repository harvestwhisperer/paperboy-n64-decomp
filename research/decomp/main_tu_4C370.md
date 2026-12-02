# src/main/tu_4C370 — Unk_8004BA10, the music player

## Summary
- Purpose: `Unk_8004BA10`, the singleton `D_80076D20` (its constructor registers it, its
  destructor clears it): starts a track through the audio system (`D_8006AB20`'s
  `func_80009270` gives the track's `Unk_80004028`), sets its volume from the settings
  (`D_801274A0` +1, 0..150), stops it, and keeps volume flags (0x01..0x08 lower the volume,
  0x20 marks a pending change applied by `func_8004B770`). seg2 and `tu_8EB0` drive it;
  `Unk_8004B74C` (tu_4C060) owns it.
- Strings: `"GAMEDATA"` (`D_80005440`, `func_8004B928`'s inlined `setCurrentDir`; asm).
- Data owned: `.data` `D_80076D20` (asm while stubs remain).
- Types: new `Unk_8004BA10` (`include/types/unk_8004b74c.h`, the sound front end's header).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_8004B770` | applies a pending volume change (10 + 2n % of 0x500) | asm: needs `Unk_80004028::vfunc5(s32)->s32`, `vfunc9(u16)` | |
| `func_8004B848` | clears a volume flag (free function on `D_80076D20`, as `tu_8EB0` calls it) | matching | |
| `func_8004B878` | sets a volume flag | matching | |
| `func_8004B898` | sets the volume (`vfunc6(volume / 150.0f)`) | asm: needs `Unk_80004028::vfunc6(f32)` | |
| `func_8004B8E4` | stops the music (`vfunc2`) | matching | |
| `func_8004B928` | starts a track, sets its volume, back to GAMEDATA | asm: needs `Unk_80000830::func_80009270` to return the `Unk_80004028*`, `vfunc1(s32)` | |
| `func_8004B9CC`, `func_8004B9D8` | reset / activate | matching | |
| `_._12Unk_8004BA10` | destructor | NON_MATCHING tier 1 (matches as `_._12Unk_8004BA10`) | `_._12Unk_8004BA10` |
| `__12Unk_8004BA10` | constructor (asm label) | matching | `__12Unk_8004BA10` |

## Reported to the coordinator
- Renames: `_._12Unk_8004BA10 _._12Unk_8004BA10`, `__12Unk_8004BA10 __12Unk_8004BA10` (auto).
- `Unk_80004028` (types/audio.h, W6): `vfunc1(s32)`, `vfunc5(u32) -> s32`, `vfunc6(f32)`,
  `vfunc9(u16)`; `Unk_80000830::func_80009270(s32)` returns `unk80` (the `Unk_80004028*`).
- `Unk_801274A0` +0x1 (u8) is the music volume (0..150).
- `func_8004B848`/`func_8004B878` are methods of `Unk_8004BA10`; `tu_8EB0` calls them as free
  functions (`src/main/tu_4C370.h` now types them with `Unk_8004BA10*`).
