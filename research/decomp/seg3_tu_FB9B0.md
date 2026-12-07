# src/seg3/tu_FB9B0 — the fade scene element

## Summary
- Purpose: `Unk_80129D60` (vtable `_vt.12Unk_80129D60`), a subclass of the scene-element base
  `Unk_801296E8`: starting it starts a fade in the cinema player's fade pool (tu_FC500) with
  its colour, material (looked up by name in the render device) and duration; flag 1 fades in,
  flag 2 out. Stopping it stops the fade.
- Strings: none. Data owned: the vtable (stub, `#pragma interface`).
- Types: `include/types/unk_80129D60.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80133680` | parses the `{ }` block: 0x61 duration, 0x62 direction (0x63 in, 0x64 out), 0x65 material name, 0x66 colour, else the base's tokens; looks the material up | F5C80 | matching | |
| `func_80133830` | forgets the fade once it has finished | — | matching | |
| `func_80133854` | vfunc7: stops the fade | vtable | matching | |
| `func_80133890` | vfunc2: starts a fade, sets its colour | vtable | matching | |
| `func_8013391C` | clears the fields and the base's | — | matching | |
| `func_80133958` | clears the fields | constructor | matching | |
| `__12Unk_80129D60` | constructor | F5C80 | matching (asm label; the vtable through `.set _vt...`) | |
| `_._12Unk_80129D60` | the compiler's implicit destructor | vtable | asm (emitted with the vtable) | `_._12Unk_80129D60` |

## Reported to the coordinator
- Renames: `__12Unk_80129D60 -> __12Unk_80129D60`, `_._12Unk_80129D60 -> _._12Unk_80129D60`,
  `_vt.12Unk_80129D60 -> _vt.12Unk_80129D60` (auto).
