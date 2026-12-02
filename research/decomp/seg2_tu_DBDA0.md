# src/seg2/tu_DBDA0 — Unk_800BBAA0, the world-object base

## Summary
- Purpose: the base class of seg2's world objects (`Unk_800BC580` and subclasses here, the
  `tu_E1460` family of worker S5): the track object it drives (`obj`, at 0), the vtable at 4;
  four do-nothing virtuals.
- Data owned: `.rodata` `_vt.12Unk_800BBAA0` (0x30), the compiler's `_vt.12Unk_800BBAA0`. The tag-name
  strings after it ("NULL", "F_BLACK" ... "F_PURPLE", "FUA", "FUB") are `tu_DBE20`'s (its
  table `D_800BBCD4` points to them): new row `D_800BBAD0` (tu_DBE20), `D_800BBB18` moved there.
- Types: `Unk_800BBAA0` (`include/types/unk_800BBAA0.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801139C0` | vfunc4 (draw): returns 0 | vtables | matching | |
| `func_801139C8` | vfunc3(steps) (update): returns 0 | vtables, tu_DE960 | matching | |
| `func_801139D0` | vfunc2 (release): nothing | vtables, tu_DE960, tu_E1460 | matching | |
| `func_801139D8` | vfunc1: nothing | every subclass vtable | matching | |
| `_._12Unk_800BBAA0` | destructor | subclasses | matching (`.set` alias) | `_._12Unk_800BBAA0` |
| `__12Unk_800BBAA0` | constructor | subclasses | matching (asm label) | `__12Unk_800BBAA0` |
| `func_80113A28` | returns `obj` (no callers) | | matching | |

## Reported to the coordinator
- Renames: `_vt.12Unk_800BBAA0 -> _vt.12Unk_800BBAA0`, `_._12Unk_800BBAA0 -> _._12Unk_800BBAA0`,
  `__12Unk_800BBAA0 -> __12Unk_800BBAA0` (auto: compiler names).
