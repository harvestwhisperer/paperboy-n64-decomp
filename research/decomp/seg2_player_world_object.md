# src/seg2/player_world_object — PlayerWorldObject

## Summary
- Purpose: an `AnimWorldObject` whose vfunc12 answers 1; its other overrides call the base.
- Data owned: `.rodata` the vtable (compiled); junk after it (`pad/seg2_800BC548`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `release__17PlayerWorldObject`, `load__17PlayerWorldObjectP10ObjectDescUcl` | vfunc2, vfunc6: the base's | matching |
| `_._17PlayerWorldObject`, `__17PlayerWorldObject` | destructor, constructor | matching |
| `isPlayer__17PlayerWorldObject` | vfunc12: 1 | matching |

## Reported to the coordinator
- Renames: `_vt.17PlayerWorldObject -> _vt.17PlayerWorldObject`, `_._17PlayerWorldObject -> _._17PlayerWorldObject`,
  `__17PlayerWorldObject -> __17PlayerWorldObject`.
