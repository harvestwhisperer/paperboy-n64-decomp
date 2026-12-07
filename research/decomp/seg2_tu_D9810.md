# src/seg2/tu_D9810 — CollisionManager, the effect system

## Summary
- Purpose: a singleton (`gCollisionManager` while it lives) of two members: tu_B78F0's object
  (`WorldCollision`, itself a singleton at `gWorldCollision`) and tu_B4920's 0x378-byte table
  (`CollisionGrid`). Three methods forward to both. tu_B4920 reads `gCollisionManager`
  (`Collision_Separate` calls `unk0.func_800EFCE4`, `reportContact__13CollisionBandP10GameObjectT1PfP5Vec3fT4` uses `&table`).
- Data: `gCollisionManager` (4 bytes of `.data`) is in the atlas as tu_D6330's; this TU is its only
  writer, so it is probably this TU's (open).
- Types: `CollisionManager` (`include/types/collision_manager.h`); `WorldCollision`, `CollisionGrid`
  defined minimally for it (owned by worker G: tu_B78F0, tu_B4920).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__16CollisionManagerl` | `table.func_800EF14C(n)` | tu_B4920? | matching | |
| `shutdown__16CollisionManager` | resets both members (`onFrame__14WorldCollision`, `updateBands__13CollisionGrid`) | | matching | |
| `init__16CollisionManager` | `onReset__14WorldCollision`, `reset__13CollisionGrid` on the members | | matching | |
| `_._16CollisionManager` | destructor: clears `gCollisionManager` | | matching (`.set` alias) | `_._16CollisionManager` |
| `__16CollisionManager` | constructor: sets `gCollisionManager` | | matching (asm label) | `__16CollisionManager` |

The ROM's destructor destroys both with 2 and frees itself: members, not bases (a base
destructor would get the caller's flags).

## Reported to the coordinator
- Renames (auto): `_._16CollisionManager -> _._16CollisionManager`, `__16CollisionManager -> __16CollisionManager`.
- Classes of worker G defined here (minimal): `WorldCollision` (tu_B78F0, field 0 read by
  `liftToGround__14WorldCollisionP5Vec3f`), `CollisionGrid` (tu_B4920). The TU aliases their destructors
  (`_._13CollisionGrid = _._13CollisionGrid`, `_._14WorldCollision = _._14WorldCollision`) until G compiles
  them; drop those aliases at the merge.
- `gCollisionManager`: probably this TU's `.data` rather than tu_D6330's.
