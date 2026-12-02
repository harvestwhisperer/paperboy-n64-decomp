# src/main/tu_3F580 — Unk_80004090, a positioned sound effect

## Summary
- Purpose: a sound source (`Unk_80003CE8`) driving an embedded voice (`Unk_800041F0` at 0x40),
  0x68 bytes; the sound bank keeps 48 of them (`sourcePool`) and a list of allocated ones
  (`sources`, linked by `next`). `vfunc6(listeners)` runs the base computation and passes volume,
  pan and pitch to the voice; the other virtuals forward to the voice (start with volume 0,
  stop, playing?, priority); `func_8003EA78(effect)` resets the source and takes the voice.
- Data owned: `.rodata` the vtable (atlas `_vt.12Unk_80004090`), literals 1.0, 8, 1024, junk
  (`pad/main_800040DC`).
- Types: `Unk_80004090` in `include/types/unk_80004090.h` (`#pragma interface`: the vtable stays
  asm, the bodies are ordinary, in ROM order).
- Versions: identical.
- Emission note: `Unk_80004100::vfunc8`/`vfunc9` (`tu_3F820`) inline `func_8003EBF4` and
  `func_8003EC00`, so the original header probably had these accessors inline, emitted here
  under `#pragma implementation` (which would also explain the vtable before `func_8003EA78`'s
  literals). The C here writes the fields directly in those callers.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8003E980` | `vfunc4`: bank | vtable | matching | |
| `func_8003E98C` | `vfunc6(listeners)`: update the voice | vtable (`Unk_80004100::func_8003F388`) | matching | |
| `func_8003E9E0`, `func_8003E9FC`, `func_8003EA18` | `vfunc3` playing?, `vfunc2` stop, `vfunc1(loop)` start | vtable | matching | |
| `func_8003EA5C` | release the voice | bank | matching | |
| `func_8003EA78` | reset for an effect | bank | matching | |
| `_._12Unk_80004090` | destructor | vtable | NON_MATCHING tier 1: matches, waits for its mangled name | `_._12Unk_80004090` |
| `__12Unk_80004090` | constructor | `__12Unk_80004100` | NON_MATCHING tier 1: matches, waits for the vtable's name | `__12Unk_80004090` |
| `func_8003EB78`, `func_8003EB94`, `func_8003EBB0` | resume, pause, poll the voice | bank | matching | |
| `func_8003EBCC` | `vfunc5(priority)` | vtable | matching | |
| `func_8003EBE8`…`func_8003EC08` | in use?, set bank (and the voice's), set/get next | bank (inlined there) | matching | |

## Reported to the coordinator
- Renames (all `auto`): `_vt.12Unk_80004090 _vt.12Unk_80004090`, `_._12Unk_80004090 _._12Unk_80004090`,
  `__12Unk_80004090 __12Unk_80004090`.
