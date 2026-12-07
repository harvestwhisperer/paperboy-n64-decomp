# src/seg3/tu_FA220 — the particle-effect scene element

## Summary
- Purpose: `Unk_80129BC8` (vtable `_vt.12Unk_80129BC8`), a subclass of the scene-element base
  `Unk_801296E8`: starting it starts the named effect of one of the scene's `.emb` sets
  (`Unk_80129ED0`, tu_FD0A0) on a free emitter slot, at a position and orientation given in the
  file, taken from the attached object or the event, or following a joint of the jointed model
  (the scene's update, `func_801320E4`, moves the emitter with the joint). Stopping it frees
  the slot.
- Strings: none. Data owned: the token switch's jump table (compiled), the vtable (stub,
  `#pragma interface`, before `vfunc2`'s 1.0f as in the ROM), then linker junk
  (`pad/seg3_80129C0C`).
- Types: `include/types/unk_80129BC8.h`.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80131EF0` | parses the `{ }` block: 0x3D effect (set index, name), 0x39 position, 0x3E axes, 0x3A flag 4, 0x3B joint, else the base's tokens | F5C80 | matching | |
| `func_801320E4` | update: keeps a running effect on its joint | F5C80 | matching | |
| `func_80132190` | vfunc7: frees the slot | vtable | matching | |
| `func_801321CC` | starts the effect (`Unk_80129ED0::func_80135090`) | here | matching | |
| `func_8013220C` | vfunc6: takes the jointed model if it has none, starts | vtable | matching | |
| `func_80132250` | vfunc4: takes the object if it has none, starts | vtable | matching | |
| `func_80132294` | vfunc3(pos, forward, up): places and starts the effect | vtable | matching | |
| `func_801323E0` | vfunc2: vfunc3 at the origin, facing x, z up | vtable | matching | |
| `func_8013244C` | clears the fields and the base's | — | matching | |
| `func_80132498` | clears the fields | constructor | matching | |
| `__12Unk_80129BC8` | constructor | F5C80 | matching (asm label) | |
| `_._12Unk_80129BC8` | the compiler's implicit destructor | vtable | asm (emitted with the vtable) | `_._12Unk_80129BC8` |

The emitter updates in `func_801320E4` go through two `static inline` helpers that test the
slot's emitter: written in place, jump threading skips the second test the ROM keeps.

## Reported to the coordinator
- Renames: `__12Unk_80129BC8 -> __12Unk_80129BC8`, `_._12Unk_80129BC8 -> _._12Unk_80129BC8`,
  `_vt.12Unk_80129BC8 -> _vt.12Unk_80129BC8` (auto).
