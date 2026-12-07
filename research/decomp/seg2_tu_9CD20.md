# src/seg2/tu_9CD20 — Unk_800B56C8, the rider's input handler

## Summary
- Purpose: `Unk_800B56C8 : Unk_800B55D8` (0x6C bytes, built by `tu_86D20` twice) drives an
  `Unk_800B4B20` (`unk68`): `vfunc3` drains the input queue; event codes 10..17 set the steering
  values `unk1B0`/`unk1B8` to ±0.01 or 0 (the same stores as tu_984C0's `func_800D0B00`..
  `func_800D0B50`, with this TU's own copies of the literals: those setters were inline in the
  original header), 18/20 raise/lower the step, 22..37 call slots 63..78, 38 the bike's
  `func_800D3638` (`D_8012765C`), 40 the player's slot 37; 0 and 2 clear the queue and return 0
  / 2. `vfunc4(a)` passes `a` and the pair `unk54` to `unk68`'s slot 61.
- Strings: none. Data owned: `.rodata` the jump table (literal), four literals (±0.01), the
  vtable `_vt.12Unk_800B56C8` (`_vt.12Unk_800B56C8`, emitted here; `tu_86D20`'s asm reaches it through
  an alias), then linker junk (`pad/seg2_800B56F8`).
- Types: `Unk_800B56C8` (`include/types/unk_800B56C8.h`).
- Versions: identical.
- Emission: all ordinary, ROM order (`vfunc3`, `vfunc4`, `vfunc2`, `vfunc5`, `vfunc1`); case bodies
  in the order 10, 12, 11/13, 14, 16, 15/17, 18, 20, 22..38, 40, 2, 0.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800D4940` | `vfunc3`: drain the queue into the rider | vtable | matching | |
| `func_800D4C18` | `vfunc4(a)`: `unk68->vfunc61(a, unk54[0], unk54[1], 0)` | vtable | matching | |
| `func_800D4C58`, `func_800D4C60` | `vfunc2`, `vfunc5`: empty | vtable | matching | |
| `func_800D4C68` | `vfunc1`: reset, then `vfunc2` | vtable, `tu_86D20` | matching | |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B56C8 -> _vt.12Unk_800B56C8` (auto); then drop the alias.
