# src/main/tu_40790 — Unk_800041F0, a sound effect voice

## Summary
- Purpose: one libmus effect of a sound bank (`Unk_80004100`): effect number, volume and pan
  (0..0x100), frequency offset in semitones, priority, handle; flags 1 in use, 2 playing,
  4 looping, 8 paused. `vfunc1(loop)` starts it (`MusFxBankSetSingle`/`MusPtrBankSetSingle` with
  the bank's banks, `MusStartEffect2`, then frequency, volume × the player's sfx volume, pan);
  `vfunc2` stops; `vfunc4`/`vfunc5`/`vfunc6` set volume, pan (centred when the player's flag 4,
  mono, is set) and pitch (a ratio, through the semitone table `D_80074150`).
  `func_8003FB9C`/`func_8003FBD8` resume/pause, `func_8003FC3C` polls `MusHandleAsk`,
  `func_8003FF80` releases.
- Data owned: `.rodata` the vtable (atlas `_vt.12Unk_800041F0`), literals 1024, 128, 128, junk
  (`pad/main_8000424C`); `.data` `D_80074150`, 2048 floats `12 * log2(i / 1024)` in pairs
  (stays asm while the TU has stubs).
- Types: `Unk_800041F0`, `Unk_800041F0_Base` in `include/types/unk_800041F0.h`
  (`#pragma interface`: the vtable stays asm, the bodies are ordinary, in ROM order).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8003FB90` | `vfunc8`: bank | vtable | matching | |
| `func_8003FB9C` | resume (restart a looping sound) | `Unk_80004100::func_8003F5E0`, `Unk_80004090` | matching | |
| `func_8003FBD8` | pause | `Unk_80004100::func_8003F4AC`, `Unk_80004090` | matching | |
| `func_8003FC3C` | poll: clear playing flags when libmus is done | `Unk_80004100::func_8003F1EC` | matching | |
| `func_8003FC9C` | `vfunc7`: set priority | vtable | matching | |
| `func_8003FCA4` | `vfunc6`: set pitch | vtable | matching | |
| `func_8003FD10` | `vfunc5`: set pan | vtable | matching | |
| `func_8003FD90` | `vfunc4`: set volume | vtable | matching | |
| `func_8003FE34` | `vfunc3`: playing? | vtable | matching | |
| `func_8003FE40` | `vfunc2`: stop | vtable | matching | |
| `func_8003FE8C` | `vfunc1(loop)`: start | vtable | NON_MATCHING tier 1 (argument load order) | |
| `func_8003FF80` | release | destructor, bank | matching | |
| `func_8003FFC8` | init for an effect | bank | matching | |
| `_._12Unk_800041F0` | destructor | vtable, `Unk_80004090` destructor | NON_MATCHING tier 1: matches, waits for its mangled name | `_._12Unk_800041F0` |
| `__12Unk_800041F0` | constructor | bank, `Unk_80004090` | NON_MATCHING tier 1: matches, waits for the vtable's name | `__12Unk_800041F0` |
| `func_80040080`…`func_800400A8` | bank, in use?, set bank, set/get next | | matching | |

## Reported to the coordinator
- Renames (all `auto`): `_vt.12Unk_800041F0 _vt.12Unk_800041F0`, `_._12Unk_800041F0 _._12Unk_800041F0`,
  `__12Unk_800041F0 __12Unk_800041F0` (vtable, destructor, constructor of the class). After them the
  destructor and constructor drafts compile as they are (drop the asm label on the constructor).
