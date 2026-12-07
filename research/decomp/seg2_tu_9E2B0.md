# src/seg2/tu_9E2B0 — Unk_800B57B8, the menus' input handler

## Summary
- Purpose: `Unk_800B57B8 : Unk_800B55D8` (0x70 bytes, built by `tu_86D20`): `vfunc3` drains
  the input queue and turns each event code (`func_800D483C`) into a navigation code for the UI
  hub (`D_80128010`, `func_800DD8D8`, `tu_A2C70`): codes 10..30 map to 1..19; code 0 clears the
  queue and returns 0; code 2 clears it and returns 2 when the game mode
  (`GameSubContext::func_80008C74`) is 5, else sends 0; code 18 clears it and sends 0. Returns -1
  when the queue is empty. `vfunc1` clears the pair tables and the UI pointer, then calls
  `vfunc2`.
- Strings: `"NULL"` at the head of `.rodata`, read by nothing: the literal of an inline function
  in a header this TU includes (the same orphan `"NULL"` heads most UI TUs, `tu_9F5C0`...
  `tu_B13E0`: probably the UI hub's header). Kept as an `INCLUDE_RODATA` stub.
- Data owned: `.rodata` `"NULL"`, the switch's jump table `D_800B5738` (literal), the vtable
  `_vt.12Unk_800B57B8` (`_vt.12Unk_800B57B8`, emitted here; `tu_86D20`'s asm reaches it through a
  `.set` alias), then linker junk (`pad/seg2_800B57E8`).
- Types: `Unk_800B57B8` (`include/types/unk_800B57B8.h`).
- Versions: identical.
- Emission: all ordinary, ROM order (`vfunc3`, `vfunc4`, `vfunc5`, `vfunc2`, `vfunc1`, setter);
  the switch's case bodies are in the source order 10, 12, 14, 16, 18, 20, 21, 11, 13, 15, 17,
  24, 28, 26, 22, 30, 2, 0.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_800D5ED0` | `vfunc3`: drain the queue into the UI hub | vtable | matching | |
| `func_800D60D0` | `vfunc4`: empty | vtable | matching | |
| `func_800D60D8` | `vfunc5`: empty | vtable | matching | |
| `func_800D60E0` | `vfunc2`: empty | vtable | matching | |
| `func_800D60E8` | `vfunc1`: reset | vtable, `tu_86D20` | matching | |
| `func_800D6148` | set `unk6C` | | matching | |

## Reported to the coordinator
- Renames: `_vt.12Unk_800B57B8 -> _vt.12Unk_800B57B8` (auto), then drop the alias in `tu_9E2B0.cpp`.
- Added `func_800DD8D8(Unk_800B6950*, s32)` to `tu_A2C70.h`.
