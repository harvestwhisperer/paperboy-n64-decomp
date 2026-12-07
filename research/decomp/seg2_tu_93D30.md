# src/seg2/tu_93D30 — Unk_800CBF94, the message dispatcher

## Summary
- Purpose: `Unk_800CBF94` (its one instance is `D_80127304`, built and sized by tu_86D20's
  `func_800BE9EC`, torn down in `func_800BF568`). Objects (`Unk_800B4700`, the base of the
  player's class) register in a slot with a type (`func_800CBD7C`; the slot index goes to the
  object's `unk34`, -1 meaning none). Listeners subscribe to one object's slot
  (`func_800CBD00`) or to every object of a type (`func_800CBC8C`) for one message key.
  `func_800CB950` sends a 12-byte message (`Unk_800CB950`: two objects and a key) by value: to
  `a` and the listeners of `a` (flags bit 0), then, `a` and `b` swapped, to `b` and its
  listeners (bit 1); each receives it through `Unk_800B4A50::vfunc20` (vtable slot 20).
  Senders: tu_8EB0, tu_B4920, tu_BA380, tu_C2F00 (twice), tu_CFE20.
- Data owned: `.data` `D_80127300` (the next free slot), `D_80127304` (then
  `pad/seg2_80127308`).
- Types: `include/types/unk_800CBF94.h` (`Unk_800CBF94`, `_Node`, `_Slot`);
  `Unk_800CB950` moved from `game.h` to `include/types/unk_800CB950.h`, its objects typed
  `Unk_800B4700*`. `Unk_800B4A50::vfunc20` takes it (it was `Vec3f`, typed from size only).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800CB950` | send a message (see above); one inlined helper, used twice | 6 TUs | matching | |
| `func_800CBC8C` | subscribe `obj` to key `key` of every object of type `type` | none in asm | matching | |
| `func_800CBD00` | subscribe `obj` to key `key` of the object in slot `slot` | none in asm | matching | |
| `func_800CBD7C` | register `obj` with type `type` in the next slot | none in asm | matching | |
| `func_800CBDB8` | frees every listener and both arrays | tu_86D20 | matching | |
| `func_800CBEB0` | allocates `typeCount` type lists and `slotCount` slots | tu_86D20 | matching | |
| `_._12Unk_800CBF94` | destructor (clears `D_80127304`) | tu_86D20 | matching (alias) | `_._12Unk_800CBF94` |
| `func_800CBF94` | constructor (asm label), sets `D_80127304` | tu_86D20 | matching | `__12Unk_800CBF94` |

## Open questions
- The three registration functions have no `jal` callers: called through function pointers or
  dead.

## Reported to the coordinator
- Renames: `_._12Unk_800CBF94 _._12Unk_800CBF94` (then drop the `.set` alias).
- `Unk_80128FD8` (the player, `D_80128FD8` in tu_CA860) derives from `Unk_800B4700` (through
  tu_BFF50's class, vtable `_vt.12Unk_800B8BC8`): vptr at 0x30, slot 20 is `Unk_800B4A50::vfunc20`
  (it takes `Unk_800CB950`), 0x34 is the dispatcher slot. `Unk_800CB950`'s constructor converts
  `Unk_80128FD8*` until the class says so.
