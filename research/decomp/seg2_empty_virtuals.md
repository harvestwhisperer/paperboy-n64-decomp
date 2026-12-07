# src/seg2/empty_virtuals — five empty virtuals of an unused class

## Summary
- Purpose: the out-of-line bodies of `Unk_800BD7A0`'s five virtuals: four empty, the last
  (`vfunc5`) returns 0. Like `game_component`'s `GameComponent`, the bodies are in reverse slot order.
- Data owned: `.rodata` the class's vtable (`_vt.12Unk_800BD7A0`, 0x30; the compiler's
  `_vt.12Unk_800BD7A0`), after the junk that ends `gol_surface_device`'s piece (`pad/seg2_800BD798`).
- Types: `Unk_800BD7A0` in `include/types/unk_800BD7A0.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_80125850` | `vfunc5`: returns 0 | vtable | matching | |
| `func_80125858`…`func_80125870` | `vfunc4`…`vfunc1`: empty | vtable | matching | |

## Open questions
- Nothing in the ROM stores this vtable or calls these bodies: a base whose constructor was
  inlined away, or an unused class.

## Reported to the coordinator
- Rename: `_vt.12Unk_800BD7A0 -> _vt.12Unk_800BD7A0` (auto; the compiler emits it under that name).
