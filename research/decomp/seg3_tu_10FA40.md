# src/seg3/tu_10FA40 — `.mab` material animations (Unk_8012D0D0)

## Summary
- Purpose: a world's `.mab` resource (binary, or text through the leaf parser `Unk_8012D020`):
  an array of keys (`Unk_801216E4`: a material looked up by name in the render device, and the
  frame it starts on) and an array of tracks (`Unk_80148174`, tu_110160; each `{ 0x27 first count
  0x29 length 0x2A fps }`, defaults 0, 1, 1, 30). `func_80147C70` advances the playing tracks
  (the world, tu_10B520's `func_80146554`); the movie's model events use the tracks through the
  movie set (tu_10A650).
- Strings: `""`, ".mab".
- Data owned: `.rodata` `""`, ".mab", `D_8012D020` (local vtable copy of `Unk_8012D020`),
  `_vt.12Unk_8012D0D0` (the vtable); `.data` `D_80148360` (heap id, setter `func_80147C64`).
- Types: `Unk_8012D0D0` (`include/types/unk_8012D0D0.h`, extended), `Unk_8012D020`
  (`include/types/unk_800400C0.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status | Proposed name |
|---|---|---|---|
| `func_80147710` | `vfunc2`: load | NON_MATCHING tier 1: matches; the parser's local copies need their names | |
| `func_80147864` | read the keys | NON_MATCHING tier 2 | |
| `func_801479E4` | read the tracks | NON_MATCHING tier 3 | |
| `func_80147C64` | heap id setter | matching | |
| `func_80147C70` | advance the playing tracks | matching | |
| `func_80147CF8` | `vfunc3`: free | matching | |
| `_._12Unk_8012D0D0` | destructor | NON_MATCHING tier 1: matches, needs its name | `_._12Unk_8012D0D0` |
| `__12Unk_8012D0D0` | constructor | matching (`asm` label) | `__12Unk_8012D0D0` |
| `func_80147DC4` | the text parser's implicit destructor (local copy) | asm (compiler-made) | `_._12Unk_8012D020` (static) |
| `func_80147DE0`…`func_80147E1C` | accessors | matching | |

## Reported to the coordinator
- Renames: `_vt.12Unk_8012D0D0 -> _vt.12Unk_8012D0D0`, `_._12Unk_8012D0D0 -> _._12Unk_8012D0D0`,
  `__12Unk_8012D0D0 -> __12Unk_8012D0D0`, `D_8012D020 -> _vt.12Unk_8012D020` (static),
  `func_80147DC4 -> _._12Unk_8012D020` (static; `func_80147398` in tu_10B520 is the same copy
  for another leaf parser).
- The three functions that share the `""` at the head of `.rodata` stay on the asm side together.
