# src/main/tu_22520 — GolOrientedEntity

## Summary
- Purpose: `GolOrientedEntity` (Lego Racers name, tentative; paperboy-n64
  `src/gol_oriented_entity.cpp`), a `GolWorldEntity` with a 3×3 rotation (0x34) and a
  translation (0x58): builds the rotation from a direction and an up vector (three axis
  conventions), local↔world point and vector transforms, matrix/quaternion get/set, copies
  from another oriented entity.
- Data owned: `.rodata` `_vt.17GolOrientedEntity`, then four literals (`-1.0f`, `1.0f`,
  `-1.0f`, `-1.0f`; scope `literal`); no junk.
- Types: `GolOrientedEntity` in `include/types/gol_oriented_entity.h`. Its in-class bodies
  (paperboy-n64) are now labelled declarations plus `inline` definitions after the class
  (asm labels keep the atlas names; same deferred order).
- Calls the math helpers in `tu_E2C0` (`src/main/tu_E2C0.h`): `func_8000FC48` (normalize),
  `func_8000DF7C` (3×3 product), `func_8000E130`/`func_8000F744` (matrix↔quaternion).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80021920` | `vfunc16`: rotation from direction and up (rows: fwd, up×…, side) | vtable | matching | |
| `func_80021A74`, `func_80021BC8` | the same with other axis orders | | matching | |
| `func_80021D1C` | `vfunc13`: world point → local | vtable | matching | |
| `func_80021E88` | `Rᵀ·M·R` into `out` | | matching | |
| `func_8002205C` | mirrors the orientation and translation in y | | matching | |
| `func_800220D0` | scaled rotation into a 4×4 | | matching | |
| `func_80022144`, `func_80022168` | set radius / set `pos` with the x bounds | | matching | |
| `func_800221A4`, `func_800221CC` | `vfunc3`/`vfunc2`: set/get translation | vtable | matching | |
| `func_800221E8`…`func_800223A0` | `vfunc12`/`vfunc15`/`vfunc14`: local→world point, world→local and local→world vectors | vtable | matching | |
| `func_80022464`, `func_800224B0` | `vfunc19`/`vfunc18`: set/get rotation | vtable | matching | |
| `func_800224FC` | rotation into a 4×4 | | matching | |
| `func_80022548` | resets velocity, rotation, translation | constructor | matching | |
| `__17GolOrientedEntity` | constructor | subclasses | matching | |
| `func_800225CC`…`func_8002281C` | accessors and copies (rows, quaternion, 3×4, copy rotation/translation) | | matching | |

## Reported to the coordinator
- `include/types/vector.h` declares paperboy-n64 names that are not atlas names
  (`vec3_normalize` = `func_8000FC48`, `mat3_mul` = `func_8000DF7C`, `mat3_to_quat` =
  `func_8000E130`, `quat_to_mat3` = `func_8000F744`): calls through them do not link.
