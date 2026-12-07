# src/seg3/tu_FAC90 — the positioned sound scene element

## Summary
- Purpose: `Unk_80129C98` (vtable `_vt.12Unk_80129C98`), derived from tu_FA860's sound element
  `Unk_80129C10`: plays the effect as a sound source (`Unk_80004090`, from the bank's vfunc9)
  with squared min/max distances, placed at a fixed position (token 0x39), at the attached
  object (0x3A) or at a joint of the attached jointed model (0x3B), and keeps the source's
  position and velocity on it while it plays (`func_80132C30`, from the player's update).
- Strings: none. Data owned: the vtable (stub, `#pragma interface`, with an `.align 3`), the
  compiled jump table and the 100.0f/500.0f literals of its two resets; then linker padding
  (`pad/seg3_80129CE8`).
- Types: `include/types/unk_80129C98.h`.
- Versions: none.

`flags`: 1 fixed position, 2 at the object, 4 at joint `joint`, 8 the source has been heard
playing (the update stops the element once it is not any more).

`func_80132AF0` (vfunc3) has `func_80132E50`'s body inlined; the source keeps it once, as a
`static inline` helper used by both. It sets the volume through `voice` (tu_FA860's field,
unused by this class and normally NULL), not through the source: likely a game bug.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80132960` | parses the `{ }` block: 0x37 min, 0x38 max distance, 0x39 position, 0x3A object, 0x3B joint, FA860's and the base's tokens | F5C80 | matching | |
| `func_80132AF0` | vfunc3: starts at the event's position unless it follows an object or `pos` | vtable | matching | |
| `func_80132C30` | update: follows the object/joint; stops when finished | F5C80 `func_8013038C` | matching | |
| `func_80132D68` | vfunc7: gives the source back to the bank | vtable | matching | |
| `func_80132DC0` | vfunc6: takes the jointed model (as object too), starts | vtable | matching | |
| `func_80132E0C` | vfunc4: takes the object, starts | vtable | matching | |
| `func_80132E50` | starts the source at a position | `func_80132F58` | matching | |
| `func_80132F58` | vfunc2: starts at the joint, `pos` or the object, with its velocity | vtable | matching | |
| `func_80133068` | clears the fields, FA860's and the base's | `func_80132960` | matching | |
| `func_801330C4` | the same (its own literals) | constructor | matching | |
| `__12Unk_80129C98` | constructor | F5C80 | matching (asm label) | |
| `_._12Unk_80129C98` | the compiler's implicit destructor | vtable | asm (emitted with the vtable) | `_._12Unk_80129C98` |

## Reported to the coordinator
- Renames: `__12Unk_80129C98 -> __12Unk_80129C98`, `_._12Unk_80129C98 -> _._12Unk_80129C98`,
  `_vt.12Unk_80129C98 -> _vt.12Unk_80129C98` (auto).
