# src/seg2/ui_element — the UI element base class

## Summary
- Purpose: `UiElement`, the base of every menu/HUD element (constructor `__9UiElement`,
  vtable `_vt.9UiElement`, 76 slots, 0x184 bytes). It derives from scripted_object's `ScriptedObject`, which
  derives from game_object's world object `GameObject` (through `DispatchEntity`). It adds a
  name (0x150), eleven links to other elements (0x158; `getLink__9UiElementl` looks a link up by the
  name its record gives, on first use) and seventeen virtuals: fifteen pure ones the screen
  manager (ui_manager) calls for focus changes and pad actions, and two that play an animation
  by id (0x4D, 0xB8). Subclasses: ui_background_item (`_vt.12Unk_800B5968`), ui_command_item (`_vt.13UiCommandItem`), controller_pak_menu
  (`_vt.17ControllerPakMenu`), ui_model_item (`_vt.11UiModelItem`), ui_caption (`_vt.9UiCaption`), seg3 (`_vt.13UiTitleScreen`, ...).
- Strings: `D_800B7540` ("NULL", "OPMM", "SCD", "CCD", "SND", "END": no reference; literals of
  inline members of headers this TU includes, like the "NULL" at the head of ui_manager's
  `.rodata`), " END" (end-of-list marker in a record's text), "EB1", the delimiters " \n".
- Data owned: `.rodata` the vtable `_vt.9UiElement` (compiled), floats 0.5 and 1.5 (`drawTextLines__9UiElementPCcf`, after the vtable).
- Types: `include/types/ui_element.h`; the properties block (`GameObject::props`) is
  `ObjectRecord_Props` (`unk_800F1B78_props.h`). The element kind is `ObjectDesc::unk64`
  (`desc`); the model's animation ids are `((AnimWorldObject*)obj)->data`, token_list's
  `TokenList`. `setStartPos__19ObjectRecord_Props4P5Vec3f`/`7974` (Props4's vector at 0x7C), `setHidden__18ObjectRecord_Propsl`/`7998` (the
  block's `hidden` and colour) and `nextOption__19ObjectRecord_Props2` (Props2's option index) are methods of the
  properties block, not of the element: every caller passes a block (`obj->props`,
  `rec->props`) in `$a0`.
- Emission: built `-O3` (`O3_SRCS`), so the source is in reverse ROM order: every function but `getLink__10GameObject` is
  small enough to inline, is deferred and comes out after the vtable in reverse. `getLink__10GameObject`, over the
  limit, comes first in both. Its accessor helpers (`kindOf`, `linkName`, ...) match the ROM only in its
  size: without them it is inlined into its callers.
- Versions: identical code.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `getLink__9UiElementl` | link `slot` (lazy lookup by name); a kind-3 element that ends a list goes "back" to the screen manager's previous screen | ui_manager, subclasses | matching | `UiElement::getLink__10GameObject` (tentative) |
| `drawTextLines__9UiElementPCcf` | write text line by line (split at ' '/'\n'), centred | subclasses | matching | |
| `setCallerName__9UiElementPCc` | set the name at 0x150 (not "EB1") | ui_manager | matching | |
| `showAll__9UiElement` | show this element and the ones after it | subclasses | matching | |
| `hideAll__9UiElement` | hide them | subclasses | matching | |
| `setStartPos__19ObjectRecord_Props4P5Vec3f`, `getStartPos__19ObjectRecord_Props4P5Vec3f` | set/get the Vec3f at 0x7C | | matching | |
| `setHidden__18ObjectRecord_Propsl` | set 0x50 | | matching | |
| `setColor__18ObjectRecord_PropsPUc` | set the four bytes at 0x4B (a colour) | | matching | |
| `getProps__9UiElement` | the record | ui_manager | matching | |
| `isListItem__9UiElement` | whether links[8] is a kind-8 element | | matching | |
| `isList__9UiElement` | whether this is a kind-8 element | ui_manager | matching | |
| `nextOption__19ObjectRecord_Props2` | step the byte counter 0x55 modulo 0x54 | | matching | |
| `clearLinks__9UiElement` | clear the links | | matching | |
| `_._9UiElement` | destructor | vtable, subclasses | matching | `_._9UiElement` |
| `__9UiElement` | constructor | subclasses | matching (asm label) | `__9UiElement` |
| `render__9UiElement` | vfunc27: `GameObject::vfunc27` (skips ScriptedObject's) | vtable | matching | |
| `playAnim__9UiElementl` | play the animation with id `id`, if the model has it | | matching | |
| `playIdleAnim__9UiElement`, `func_800E7C0C` | vfunc76/vfunc75: the same for ids 0x4D, 0xB8 | vtable | matching | |
| `release__9UiElement`, `advance__9UiElementl` | vfunc24, vfunc26: call ScriptedObject's | vtable | matching | |
| `reset__9UiElement` | vfunc57: ScriptedObject's, then clear 0x14C | vtable | matching | |

## Open questions
- The pure virtuals' meanings (focus in/out, actions 0..17 of `UiManager::handleAction__9UiManagerUl`).
- `GameObject` 0x4B..0x55 lie inside its collision_grid_link member at 0x38 (constructor
  `__17CollisionGridLink`); that member's layout decides their names.

## Reported to the coordinator
- Renames: `_vt.9UiElement _vt.9UiElement`, `_._9UiElement _._9UiElement`,
  `__9UiElement __9UiElement` (auto; then delete the `.set` alias in `ui_element.cpp` and
  un-park the destructor once `_._14ScriptedObject` is `_._14ScriptedObject`).
- New skeleton headers for classes other workers own: `game_object.h` (game_object),
  `scripted_object.h` (scripted_object), `object_table.h` (object_table); `TextRenderer` (text_renderer) got
  fields 0x8/0xC/0x14 and three methods.
