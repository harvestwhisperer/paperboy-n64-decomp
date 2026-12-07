# src/seg3/tu_FBD10 — a scene element that ramps three values into its object

## Summary
- Purpose: `Unk_80129DA0` (vtable `_vt.12Unk_80129DA0`), a subclass of the scene-element base
  `Unk_801296E8`. While running it steps three values from `start` by `rate` per second
  (the cinema player tu_F5C80 calls `func_80133A54` with the frame time) and hands them, with
  three constants, to its object through `GolWorldEntity::vfunc10` (`Unk_80129DA0_Arg`); stopping
  calls the object's vfunc11. The values look like a colour or light ramp (integers, three per
  group); no string names it.
- Strings: none. Data owned: the vtable (stub, `#pragma interface`).
- Types: `include/types/unk_80129DA0.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_801339E0` | hands the constants and the current values (truncated) to unk4->vfunc10 | here | matching | |
| `func_80133A54` | update(dt): steps the values when a step is at least one unit | F5C80 `func_8013038C` | matching | |
| `func_80133AF4` | vfunc7: stops; unk4->vfunc11 | vtable | matching | |
| `func_80133B34` | vfunc5: takes the object if it has none, starts | vtable | matching | |
| `func_80133B78` | vfunc2: starts from `start` | vtable | matching | |
| `func_80133BD0` | clears the fields and the base's | none | matching | |
| `func_80133C20` | parses the `{ }` block: 0x2C constants, 0x2D start, 0x2E rate, else the base's tokens | F5C80 `func_8012F320` | matching | |
| `func_80133D48` | clears the fields | constructor | matching | |
| `__12Unk_80129DA0` | constructor | F5C80 | matching (asm label; the vtable through `.set _vt...`) | |
| `_._12Unk_80129DA0` | the compiler's implicit destructor | vtable | asm (emitted with the vtable) | `_._12Unk_80129DA0` |

## Reported to the coordinator
- Renames: `__12Unk_80129DA0 -> __12Unk_80129DA0`, `_._12Unk_80129DA0 -> _._12Unk_80129DA0`,
  `_vt.12Unk_80129DA0 -> _vt.12Unk_80129DA0` (auto).
