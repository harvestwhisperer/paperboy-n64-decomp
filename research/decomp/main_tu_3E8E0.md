# src/main/tu_3E8E0 — Unk_80003EC0, a music group (paperboy-n64 `StructVV`)

## Summary
- Purpose: the `MusicGroupState` implementation: `vfunc1(name)` opens `<name>.mbk`, reads a
  count and that many 8-character song names (`func_8003DCE0`); `vfunc4(i)` creates a song
  player `Unk_80004028` for name i and pushes it on `unk14`; `vfunc5` unlinks and deletes one;
  `func_8003DE48`/`func_8003DE90` pause/resume all; linked in its owner's list
  (`getOwner`/`setNext`...). `func_8003DE3C` sets the heap id `D_80074120`.
- Strings: `".mbk"` (music bank suffix), `""` (assert); compiler literals.
- Data owned: `.rodata` the strings, `_vt.12Unk_80003EC0`, the compiler's local copy of
  `_vt.12Unk_80000AE0` (`D_80003F00`, static; from `vfunc1`'s file object), junk after
  (`pad/main_80003F88`).
- Types: `Unk_80003EC0` in `include/types/audio.h` (`vfunc6` declared first: it is the key
  method that makes the TU emit the vtable).
- Versions: identical.
- Emission: `.mbk` precedes `""` in the ROM, so `vfunc1` was compiled before
  `func_8003DCE0`: inline functions expand (and emit their strings) where they are defined but
  their code goes after the vtable. Matching layout: `func_8003DCE0`, `vfunc6`,
  `func_8003DE3C` ordinary and last in the source; everything else `inline`, first, in reverse
  ROM order.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_8003DCE0` | read the song names | matching |
| `func_8003DE30` | `vfunc6`: owner | matching |
| `func_8003DE3C` | set heap id `D_80074120` | matching |
| `func_8003DE48` | pause all songs | matching |
| `func_8003DE90` | resume all songs | matching |
| `func_8003DED8` | `vfunc3`: loaded? | matching |
| `func_8003DEE4` | `vfunc5`: delete a song | matching |
| `func_8003DF70` | `vfunc4`: new song i | matching |
| `func_8003E010` | `vfunc2`: free | matching |
| `func_8003E084` | `vfunc1`: load `<name>.mbk` | matching |
| `_._12Unk_80003EC0` | destructor | matching |
| `__12Unk_80003EC0` | constructor | matching |
| `getOwner`/`setOwner`/`setNext`/`getNext` | list links | matching |
| `func_8003E22C` | local copy of `Unk_80000AE0`'s destructor | matching |
