# src/seg2/tu_EAD50 — Unk_800BD268, a group of world entities

## Summary
- Purpose: `Unk_800BD268`, a `GolWorldEntity` that holds an array of child entities
  (`children`, `count` of `capacity`) and moves as one: `vfunc1` puts its position at the
  children's centre (relative to the first child) and its radius around all of them; moves
  (`vfunc3`, `vfunc4` with the group's velocity), drawing (`vfunc8`), `vfunc10`, `vfunc11`,
  `vfunc16` and `vfunc19` go to every child; the queries (`vfunc2`, `vfunc12`…`vfunc15`,
  `vfunc17`, `vfunc18`) to the first. `invCount` caches 1/count for the centre. The array comes
  from the heap `D_801295C0` selects (`func_80122CE8` sets it; -1 = the default), the same
  per-TU heap id pattern as `tu_E7550`'s `D_801295B0`.
- Strings: `""` (assert after a failed `new[]`).
- Data owned: `.rodata` `""`, `-1.0f`, `_vt.12Unk_800BD268`, then four literals (`-1.0f`, `1.0f`,
  `-1.0f`, `-1.0f`, scope `literal`); `.data` `D_801295C0` (`-1`), then the linker's padding.
- Types: `Unk_800BD268` in `include/types/unk_800BD268.h`.
- Versions: identical.
- Emission: the vtable sits between `vfunc4`'s literal and `vfunc3`'s, so the bodies from
  `vfunc3` (`func_80122F80`) on are `inline`, defined first in reverse ROM order; `vfunc1` is
  declared first so it is the key function. The vector arithmetic goes through `static inline`
  helpers (scale, add, distance), which give the ROM's register copies of the vector addresses.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80122970` | `vfunc1`: centre and radius from the children | vtable | matching | |
| `func_80122BAC` | `vfunc4`: step every child, add the group's velocity × steps | vtable | matching | |
| `func_80122CE8` | sets the allocation heap (`D_801295C0`) | | matching | |
| `func_80122CF4`…`func_801230D8` | `vfunc11`, `vfunc10`, `vfunc18`, `vfunc19`, `vfunc17`, `vfunc16`, `vfunc2`, `vfunc3`, `vfunc15`…`vfunc12`, `vfunc8`: to every child / to the first | vtable | matching | |
| `func_80123154` | adds a child (updates `invCount`) | | matching | |
| `func_8012318C`, `func_801231D0` | frees / allocates the child array | destructor | matching | |
| `_._12Unk_800BD268`, `__12Unk_800BD268` | destructor, constructor | | matching | |
| `func_80123304`…`func_80123334` | child `i`, count, capacity, has an array | | matching | |

## Open questions
- No constructor call to `__12Unk_800BD268` in the ROM outside this TU's vtable users: the class
  may be built by code still in asm under another name, or unused.
