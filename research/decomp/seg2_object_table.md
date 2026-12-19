# src/seg2/object_table — the object-list base

## Summary
- Purpose:
  - `ObjectTable` (vtable `_vt.11ObjectTable`): a name table (`LongNameTable`) with a growing array
    of game objects (`GameObject*`, game_object) and loops that run a virtual of every object
    (vfunc36, vfunc37 from the second object on; vfunc41 with 1/6 on all). Slot 4 is pure.
    Base of the UI hub's screen object (`UiManager`, ui_manager: its constructor calls
    `__11ObjectTable`) and of game_object_manager's object manager (`GameObjectManager`, constructor
    `__17GameObjectManager`, first own field at 0x20).
- Strings: `"NULL"` (`D_800B85A0`, unreferenced, kept as a stub at the head of `.rodata`).
- Data owned: `.rodata` `D_800B85A0`, the vtable `_vt.11ObjectTable` (`_vt.11ObjectTable`).
- Types: `include/types/object_table.h`, `include/types/object_behavior.h` (new);
  `include/types/game_object.h` (stand-in for game_object's game object: its vtable slots
  only); stand-ins for other owners' element classes: `unk_800CFC7C.h` (round_clock),
  `group_def.h` (object_record), `path.h` (path), `unk_800F7A64.h` (route).
- Versions: identical.
- TU boundary: `ObjectBehavior`, behind it without a pad, is its own TU (`object_behavior`, pass 19).

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `growItems__11ObjectTable` | grow the object array by 20 | ui_manager, game_object_manager | matching | |
| `prevAnimAll__11ObjectTable` | objects 1.. : vfunc37 | player | matching | |
| `nextAnimAll__11ObjectTable` | objects 1.. : vfunc36 | player | matching | |
| `_._11ObjectTable` | destructor | ui_manager, game_object_manager | matching | `_._11ObjectTable` |
| `__11ObjectTable` | constructor | ui_manager, game_object_manager | matching | `__11ObjectTable` |
| `getItem__11ObjectTableUl` | object `i` | ui_title_screen, route_map | matching | |
| `getCount__11ObjectTable` | object count | ui_title_screen, route_map | matching | |
| `clearItems__11ObjectTable` | forget the objects | ui_manager, game_object_manager | matching | |
| `draw__11ObjectTable` | vfunc5, empty | vtable | matching | |
| `endSlowMotion__11ObjectTable` | empty | round_clock | matching | |
| `slowAll__11ObjectTablel` | all objects: vfunc41(arg, 1/6) | round_clock | matching | |
| `touchesPlayer__11ObjectTableP5Vec3ff` | sphere (`pos`, `radius`) touches the player's radius-75 sphere | scripted_object | matching (the player is cast to `GolWorldEntity` until game.h says it is one) | |
| `func_800EB834` | empty | none | matching | |
| `bindWorld__11ObjectTable` | take the world-object factory (`gWorldObjectFactory`) and `gCameraRig` | ui_manager, game_object_manager | matching | |
| `startObjects__11ObjectTable` | vfunc6, empty | vtable | matching | |

## Open questions
- `gCameraRig`'s type (camera_rig; a pointer whose 0x8 route_map reads): declared `void*` in a new
  `src/seg2/camera_rig.h`.
- Slot 4 of `ObjectTable` takes an `s32` (game_object_manager's override uses it; the UI hub's ignores it).

## Reported to the coordinator
- Renames: `_._11ObjectTable _._11ObjectTable auto`, `__11ObjectTable __11ObjectTable auto`,
  `_vt.11ObjectTable _vt.11ObjectTable auto`, `_._14ObjectBehavior _._14ObjectBehavior auto`,
  `__14ObjectBehavior __14ObjectBehavior auto` (vtable store / `flags & 1` delete).
- `UiManager_Base` (ui_manager's header) is `ObjectTable`: `UiManager` should derive from
  it (its vfunc4 then takes the `s32`).
- New stand-in headers of classes other workers own (`game_object.h` R1, `unk_800CFC7C.h` L,
  `group_def.h` R1, `path.h` E, `unk_800F7A64.h` R2): merge with the owners'.
