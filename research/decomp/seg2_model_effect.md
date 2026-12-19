# src/seg2/model_effect — ModelEffect, the effect of Master.EDB type 0x50000

## Summary
- Purpose: shows the model resource (`Unk_800CAA20::model`) its record (`ModelEffectRecord`)
  names, taken from list 1 of `gEffectResources` (`claimByName__18EffectResourceListPCcP6Effect`), placed at the owner each update
  (`update__11ModelEffectl`: owner slots 30/33, the camera `gGameSettings`, `vec3_normalize`,
  `vec3_rotate_axis_angle`); drawn while `enabled` (slots 7/8) if `gRouteMap->unk60` and bit 4 of
  `gPlayer`'s 0x94 is clear (records whose unk0 is 0x28 skip that test).
- Data owned: `.rodata` 0x800BC7D0 (a `Vec3f` up vector), the update's literals, the vtable,
  two literals (-1, 1), all compiled.
- Versions: identical.
- The throw arrow reads `gPlayer`'s 0x1C4 in place: the old draft's call of `isArrowLeft__6Player` is that getter inlined (the same value).
- Emission: built `-O3` (`O3_SRCS`): `update__11ModelEffectl` and `draw__11ModelEffect` in place, the rest after the vtable in reverse source order.
- `sModelEffectUp` is declared in `src/seg2/model_effect.h` (pass 8).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `update__11ModelEffectl` | slot 3: places the model at the owner; records 0x28 (a ring) grow 0.03 a frame, fade (material alpha) and disable themselves at 30; the others (the throw arrow) point along the flattened facing, turned by the throw angle (`getThrowAngle__12GameSettings`, 50 straight; mirrored for the left arrow), pushed toward the motion, two up-vectors above the owner; without a model, claims the record's from list 1 | vtable | matching |  |
| `draw__11ModelEffect` | slot 4: draw | vtable | matching |  |
| `disable__11ModelEffect`, `enable__11ModelEffect` | slots 8/7: hide/show (0x28 records reset the model) | vtable | matching |  |
| `releaseResource__11ModelEffect`..`setup__11ModelEffectlP10GameObjectP12EffectRecord` | slots 12, 11, 10, 9, 2, 6 | vtable | matching |  |
| destructor, constructor |  | factory | matching | `_._11ModelEffect`, `__11ModelEffect` |

## Reported to the coordinator
- See pass 3 S5's report (renames of constructors, destructors and vtables).
