# src/seg2/message_entity — MessageEntity, a GolWorldEntity with a virtual destructor

## Summary
- Purpose: `MessageEntity`, a `GolWorldEntity` (gol_world_entity) that adds one empty virtual (slot 20,
  a 12-byte struct by value) and a virtual destructor. Base of dispatch_entity's `DispatchEntity`, and
  through it of the player's world entity (vtable `_vt.10GameObject`, game_object).
- Data owned: `.rodata` `_vt.13MessageEntity`, the compiler's `_vt.13MessageEntity` (key function
  `vfunc20`).
- Types: `include/types/message_entity.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `_._13MessageEntity` | destructor | vtable, `_._14DispatchEntity` | NON_MATCHING tier 1 (matches; needs its rename) | `_._13MessageEntity` |
| `__13MessageEntity` | constructor (asm label) | `__14DispatchEntity` | matching | `__13MessageEntity` |
| `onMessage__13MessageEntityG15DispatchMessage` | `vfunc20(DispatchMessage)`: receives a dispatcher message (message_dispatcher); empty here | vtable slot 20, `send__17MessageDispatcherG15DispatchMessagel` | matching | |

## Reported to the coordinator
- Renames: `_vt.13MessageEntity _vt.13MessageEntity`, `_._13MessageEntity _._13MessageEntity`; optionally
  `__13MessageEntity __13MessageEntity` (then drop the asm label).
