# src/seg2/tu_DBDA0 — Visual, the world-object base

## Summary
- Purpose: the base class of seg2's world objects (`WorldObject` and subclasses here, the
  `tu_E1460` family of worker S5): the track object it drives (`obj`, at 0), the vtable at 4;
  four do-nothing virtuals.
- Data owned: `.rodata` `_vt.6Visual` (0x30), the compiler's `_vt.6Visual`. The tag-name
  strings after it ("NULL", "F_BLACK" ... "F_PURPLE", "FUA", "FUB") are `tu_DBE20`'s (its
  table `sMainFontImageNames` points to them): new row `D_800BBAD0` (tu_DBE20), `D_800BBB18` moved there.
- Types: `Visual` (`include/types/visual.h`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `draw__6Visual` | vfunc4 (draw): returns 0 | vtables | matching | |
| `update__6Visuall` | vfunc3(steps) (update): returns 0 | vtables, tu_DE960 | matching | |
| `release__6Visual` | vfunc2 (release): nothing | vtables, tu_DE960, tu_E1460 | matching | |
| `init__6Visual` | vfunc1: nothing | every subclass vtable | matching | |
| `_._6Visual` | destructor | subclasses | matching (`.set` alias) | `_._6Visual` |
| `__6Visual` | constructor | subclasses | matching (asm label) | `__6Visual` |
| `getTrackObj__6Visual` | returns `obj` (no callers) | | matching | |

## Reported to the coordinator
- Renames: `_vt.6Visual -> _vt.6Visual`, `_._6Visual -> _._6Visual`,
  `__6Visual -> __6Visual` (auto: compiler names).
