# src/seg2/tu_96EA0 — Unk_800B4960, a level section

## Summary
- Purpose: `Unk_800B4960`, an `Unk_800B47B0` (tu_92FD0) that tu_8A720's state builds, loads
  (`func_800CEB44`: `unk0 = D_80128710`, `unk48 = D_801286E0`, then the script reader
  `func_800C4D2C`), clears and deletes. `vfunc1(arg)` asks `func_800F252C` (tu_BA380) for an
  object for `arg` and, if its 0x94 bit 5 is set, passes it `arg`'s bytes 0x4C/0x4D
  (`func_80100878`, tu_C2F00). Its one instance is `D_801274C0` (read by seg3's tu_103CB0).
- Data owned: `.rodata` `_vt.12Unk_800B4960` (`_vt.12Unk_800B4960`, key function `vfunc1`, then junk
  `pad/seg2_800B4978`); `.data` `D_801274C0` (then `pad/seg2_801274C4`).
- Types: `include/types/unk_800B4960.h`; `Unk_800CEAC0` (vfunc1's argument) and
  `Unk_800F252C` (func_800F252C's result), placeholders for other owners' types.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800CEAC0` | `vfunc1` (see above) | vtable | matching | |
| `func_800CEB28` | clear (the base's strings) | tu_8A720 | matching | |
| `func_800CEB44` | load from a script | tu_8A720 | matching | |
| `_._12Unk_800B4960` | destructor | tu_8A720 | matching (alias) | `_._12Unk_800B4960` |
| `func_800CEBB4` | constructor (asm label) | tu_8A720 | matching | `__12Unk_800B4960` |
| `func_800CEBF4` | copy the 8-character name at 0x6C out | none | matching | |
| `func_800CEC18` | set the name at 0x6C | none | matching | |
| `func_800CEC34` | `vfunc2`: `unk48` | vtable | matching | |
| `func_800CEC40` | static: the instance | none | matching | |

## Reported to the coordinator
- Renames: `_._12Unk_800B4960 _._12Unk_800B4960`, `_vt.12Unk_800B4960 _vt.12Unk_800B4960`.
- Declarations added to other TUs' headers: `tu_CA860.h` (`D_801286E0`, `D_80128710`),
  `tu_BA380.h` (new: `func_800F252C`), `tu_C2F00.h` (new: `func_80100878`).
