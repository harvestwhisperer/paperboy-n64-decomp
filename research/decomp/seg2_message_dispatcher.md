# src/seg2/message_dispatcher — MessageDispatcher, the message dispatcher

## Summary
- Purpose: `MessageDispatcher` (its one instance is `gMessageDispatcher`, built and sized by game_session's
  `create__11GameSessionPCcl`, torn down in `destroy__11GameSession`). Objects (`DispatchEntity`, the base of the
  player's class) register in a slot with a type (`registerObject__17MessageDispatcherP14DispatchEntityl`; the slot index goes to the
  object's `unk34`, -1 meaning none). Listeners subscribe to one object's slot
  (`subscribeSlot__17MessageDispatcherP14DispatchEntityll`) or to every object of a type (`subscribeType__17MessageDispatcherP14DispatchEntityll`) for one message key.
  `send__17MessageDispatcherG15DispatchMessagel` sends a 12-byte message (`DispatchMessage`: two objects and a key) by value: to
  `a` and the listeners of `a` (flags bit 0), then, `a` and `b` swapped, to `b` and its
  listeners (bit 1); each receives it through `MessageEntity::vfunc20` (vtable slot 20).
  Senders: game_sub_context, collision_grid, game_object_manager, scripted_object (twice), collectable.
- Data owned: `.data` `gMessageDispatcherNextSlot` (the next free slot), `gMessageDispatcher` (then
  `pad/seg2_80127308`).
- Types: `include/types/message_dispatcher.h` (`MessageDispatcher`, `_Node`, `_Slot`);
  `DispatchMessage` moved from `game.h` to `include/types/dispatch_message.h`, its objects typed
  `DispatchEntity*`. `MessageEntity::vfunc20` takes it (it was `Vec3f`, typed from size only).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `send__17MessageDispatcherG15DispatchMessagel` | send a message (see above); one inlined helper, used twice | 6 TUs | matching | |
| `subscribeType__17MessageDispatcherP14DispatchEntityll` | subscribe `obj` to key `key` of every object of type `type` | none in asm | matching | |
| `subscribeSlot__17MessageDispatcherP14DispatchEntityll` | subscribe `obj` to key `key` of the object in slot `slot` | none in asm | matching | |
| `registerObject__17MessageDispatcherP14DispatchEntityl` | register `obj` with type `type` in the next slot | none in asm | matching | |
| `release__17MessageDispatcher` | frees every listener and both arrays | game_session | matching | |
| `allocate__17MessageDispatcherll` | allocates `typeCount` type lists and `slotCount` slots | game_session | matching | |
| `_._17MessageDispatcher` | destructor (clears `gMessageDispatcher`) | game_session | matching (alias) | `_._17MessageDispatcher` |
| `__17MessageDispatcher` | constructor (asm label), sets `gMessageDispatcher` | game_session | matching | `__17MessageDispatcher` |

## Open questions
- The three registration functions have no `jal` callers: called through function pointers or
  dead.

## Reported to the coordinator
- Renames: `_._17MessageDispatcher _._17MessageDispatcher` (then drop the `.set` alias).
- `Player` (the player, `gPlayer` in player) derives from `DispatchEntity` (through
  game_object's class, vtable `_vt.10GameObject`): vptr at 0x30, slot 20 is `MessageEntity::vfunc20`
  (it takes `DispatchMessage`), 0x34 is the dispatcher slot. `DispatchMessage`'s constructor converts
  `Player*` until the class says so.
