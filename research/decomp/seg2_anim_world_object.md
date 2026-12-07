# src/seg2/anim_world_object — AnimWorldObject, a two-part animated world object

## Summary
- Purpose: an `WorldObject` with an animated track object per part name of its variant (a
  part named like an earlier one is skipped; the comparison never reaches part 0) and each
  part's object database (`<name>.ODB` through `gGameObjectManager`, game_object_manager) when the file exists.
  vfunc3 answers 1 when the animation has ended, 2 when the entity flag 0x2000000 is set.
- Strings: "ODB".
- Types: `AnimWorldObject`, `Unk_800F3CE8` (`include/types/anim_world_object.h`).

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `load__15AnimWorldObjectP10ObjectDescUcl` | vfunc6: loads the parts | matching |
| `showPart__15AnimWorldObjectl` | vfunc11: shows part i, restarts its animation | matching |
| `draw__15AnimWorldObject` | vfunc4: draws the animated model | matching |
| `update__15AnimWorldObjectl` | vfunc3 | matching |
| `release__15AnimWorldObject` | vfunc2: releases the parts | matching |
| `_._15AnimWorldObject`, `__15AnimWorldObject` | destructor, constructor | matching |
| `isPlayer__15AnimWorldObject`, `isAnimated__15AnimWorldObject` | vfunc12: 0, vfunc10: 1 | matching |
| `getPartData__15AnimWorldObject` | the shown part's database data | matching |

## Reported to the coordinator
- Renames: `_vt.15AnimWorldObject -> _vt.15AnimWorldObject`, `_._15AnimWorldObject -> _._15AnimWorldObject`,
  `__15AnimWorldObject -> __15AnimWorldObject`. New header `src/seg2/game_object_manager.h`; `gGameObjectManager` declared in
  `player.h`.
