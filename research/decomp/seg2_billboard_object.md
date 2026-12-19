# src/seg2/billboard_object — BillboardObject, a billboard round object

## Summary
- Purpose: `BillboardObject` (`include/types/billboard_object.h`, 0x164 bytes) derives from
  `ScriptedObject` (scripted_object): it is shown as its track object's billboard, keeps its own
  direction and up vectors (normalized on set, default (1,0,0) and (0,0,1)), moves the
  billboard and its children with it, and adds one virtual (vfunc60, the billboard's
  position, else its own).
- Data owned: `.rodata` the vtable `_vt.15BillboardObject` (60 slots), 1.0f for the constructor
  (`D_800B8AB8`).
- Built `-O3`: the small functions stand in the source in reverse ROM order (constructor first); the vtable is compiled.
- Versions: none.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `moveTo__15BillboardObjectP5Vec3fl` | vfunc32: set position (billboard, self, children) | vtable | matching | |
| `getBillboardPos__15BillboardObjectP5Vec3f` | vfunc60: position of the billboard | vtable | matching | |
| `turnTo__15BillboardObjectP5Vec3fT1` | vfunc31: set direction and up (normalized) | vtable | matching | |
| `getOrientation__15BillboardObjectP5Vec3fT1` | vfunc30: get direction and up | vtable | matching | |
| `_._15BillboardObject` | destructor | vtable | NON_MATCHING tier 1: needs its atlas name | `_._15BillboardObject` |
| `__15BillboardObject` | constructor | none found | NON_MATCHING tier 1: needs the vtable's name | `__15BillboardObject` |
| `release__15BillboardObject` | vfunc24: ScriptedObject's | vtable | matching | |
| `advance__15BillboardObjectl` | vfunc26: ScriptedObject's | vtable | matching | |
| `reset__15BillboardObject` | vfunc57: ScriptedObject's | vtable | matching | |

## Reported to the coordinator
- Renames: `_._15BillboardObject -> _._15BillboardObject`, `_vt.15BillboardObject -> _vt.15BillboardObject` (auto).
