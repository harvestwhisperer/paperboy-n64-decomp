# src/seg2/collision_grid_link — CollisionGridLink, a requested/current value pair

## Summary
- Purpose: a 0x24-byte object embedded at 0x38 of game_object's class (`GameObject`, which
  constructs and destroys it): two zeroed 8-byte words (`CollisionGridNode[2]`), a current value
  (0x10), a requested one (0x14) and flags (0x18): 0x8/0x10 mirror bit 0 of the current value,
  0x20 is set while the two differ. collision_grid (`updateObject__13CollisionGridP10GameObjectl`, `remove__13CollisionGridP10GameObject`,
  `insert__13CollisionGridP10GameObject`) reads and sets both values.
- Types: `CollisionGridLink`, `CollisionGridNode` (`include/types/collision_grid_link.h`, `#pragma interface`;
  this TU is its `#pragma implementation`).
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `getHighBand__17CollisionGridLink` | requested value | collision_grid | matching | |
| `setHighBand__17CollisionGridLinkl` | sets the requested value, flag 0x20 | collision_grid | matching | |
| `getLowBand__17CollisionGridLink` | current value | collision_grid | matching | |
| `setLowBand__17CollisionGridLinkl` | sets the current value, flags 0x8/0x10/0x20 | collision_grid | matching | |
| `reset__17CollisionGridLink` | clears everything (values -1) | collision_grid | matching | |
| `_._17CollisionGridLink` | destructor (empty array loop of the inline element destructor) | game_object | matching (`.set` alias) | `_._17CollisionGridLink` |
| `__17CollisionGridLink` | constructor | game_object | matching (asm label) | `__17CollisionGridLink` |
| `clear__17CollisionGridNode` | element: clears both words | none | matching (`#pragma implementation` copy) | `clear__17CollisionGridNode` |
| `_._17CollisionGridNode` | element destructor | none | matching (`#pragma implementation` copy) | `_._17CollisionGridNode` |
| `__17CollisionGridNode` | element constructor | none | matching (`#pragma implementation` copy) | `__17CollisionGridNode` |

The element's three members are in-class inline bodies, inlined into the outer constructor and
destructor and emitted after the ordinary functions in reverse order (pattern log).

## Reported to the coordinator
- Renames (auto, compiler names): `_._17CollisionGridLink -> _._17CollisionGridLink`,
  `__17CollisionGridLink -> __17CollisionGridLink`, `clear__17CollisionGridNode -> clear__17CollisionGridNode`,
  `_._17CollisionGridNode -> _._17CollisionGridNode`, `__17CollisionGridNode -> __17CollisionGridNode`; then drop the
  `.set` aliases at the end of the TU.
