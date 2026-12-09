# src/seg2/collectable — Collectable, a collectable that touches its list

## Summary
- Purpose: a subclass of scripted_object's `ScriptedObject` (made by game_object_manager's `makeCollectable__17GameObjectManagerP12ObjectRecord`). Each
  update (vfunc26) it walks its object groups (`groups`, 0xE8) with object_record's iterator and sends
  message 0x3B to every object it touches (`testCollision__10GameObjectP10GameObjectPfP5Vec3fT3`); vfunc59 hands it to the player:
  key 0x3A says what it is (1: an item checked with key 0x37 and `pickUpBundle__6Playerl`; 10: a count
  in `GameSubContext` 0xFE/0xFF; else `takePowerup__6Playerl`), then sound 0xD2 (0xAE) and it goes.
- Data owned: `.rodata` `_vt.11Collectable`, its vtable (emitted with vfunc59, the key function).
- Types: `Collectable` (`include/types/collectable.h`); uses the borrowed `ScriptedObject`,
  `GameObject` and `ObjectGroupIter` headers (workers R1/R2).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `custom__11CollectableUc` | vfunc59: the player takes it | vtable | matching (emits the vtable) | |
| `_._11Collectable` | destructor | vtable | matching (`.set` alias) | `_._11Collectable` |
| `__11Collectable` | constructor | game_object_manager | matching (asm label) | `__11Collectable` |
| `release__11Collectable` | vfunc24: base | vtable | matching | |
| `advance__11Collectablel` | vfunc26: message 0x3B to every touched object | vtable | matching | |
| `reset__11Collectable` | vfunc57: base | vtable | matching | |

## Reported to the coordinator
- Renames (auto): `_vt.11Collectable -> _vt.11Collectable`, `_._11Collectable -> _._11Collectable`,
  `__11Collectable -> __11Collectable`.
- Player flags 0x80000 and 0x100000 are set in `Player::actions` (0x254).
- `DispatchMessage` gained an inline constructor from two `DispatchEntity*`.
- `Player` (game.h): added `pickUpBundle__6Playerl(s32)`, `takePowerup__6Playerl(s32)` (player).
