# src/seg2/dispatch_entity — DispatchEntity, MessageEntity with one word

## Summary
- Purpose: `DispatchEntity`, an `MessageEntity` (message_entity) with a word at 0x34 (-1 when built).
  The player's world entity (game_object, vtable `_vt.10GameObject`, constructor `__10GameObject`)
  derives from it.
- Data owned: `.rodata` `_vt.14DispatchEntity`, `_vt.14DispatchEntity`. The class declares no virtual but
  its destructor, which is not compiled in the default build, yet cc1pln64 emits the vtable here
  (global) with the constructor: the compiled vtable stands in for the stub in both builds.
- Types: `include/types/dispatch_entity.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._14DispatchEntity` | destructor | vtable, `_._10GameObject` | NON_MATCHING tier 1 (matches; needs its rename) | `_._14DispatchEntity` |
| `__14DispatchEntity` | constructor (asm label): `unk34 = -1` | `__10GameObject` | matching | `__14DispatchEntity` |

## Reported to the coordinator
- Renames: `_vt.14DispatchEntity _vt.14DispatchEntity`, `_._14DispatchEntity _._14DispatchEntity`; optionally
  `__14DispatchEntity __14DispatchEntity`.
