# src/seg2/menu_input — MenuInput, the menus' input handler

## Summary
- Purpose: `MenuInput : InputHandler` (0x70 bytes, built by `game_session`): `vfunc3` drains
  the input queue and turns each event code (`getEventCode__12InputHandlerP10InputEvent`) into a navigation code for the UI
  hub (`gUiManager`, `handleAction__9UiManagerUl`, `ui_manager`): codes 10..30 map to 1..19; code 0 clears the
  queue and returns 0; code 2 clears it and returns 2 when the game mode
  (`GameSubContext::getState__14GameSubContext`) is 5, else sends 0; code 18 clears it and sends 0. Returns -1
  when the queue is empty. `vfunc1` clears the pair tables and the UI pointer, then calls
  `vfunc2`.
- Strings: `"NULL"` at the head of `.rodata`, read by nothing: the literal of an inline function
  in a header this TU includes (the same orphan `"NULL"` heads most UI TUs, `ui_background_item`...
  `ui_option_item`: probably the UI hub's header).
- Data owned: `.rodata` `"NULL"`, the switch's jump table `D_800B5738` (literal), the vtable
  `_vt.9MenuInput` (`_vt.9MenuInput`, emitted here; `game_session`'s asm reaches it through a
  `.set` alias), then linker junk (`pad/seg2_800B57E8`).
- `.data`: the button and stick maps and axis pairs game_session gives the handler (`gMenuInputMaps`, ...), in C.
- Types: `MenuInput` (`include/types/menu_input.h`).
- Versions: identical.
- Emission: all ordinary, ROM order (`vfunc3`, `vfunc4`, `vfunc5`, `vfunc2`, `vfunc1`, setter);
  the switch's case bodies are in the source order 10, 12, 14, 16, 18, 20, 21, 11, 13, 15, 17,
  24, 28, 26, 22, 30, 2, 0.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `processEvents__9MenuInput` | `vfunc3`: drain the queue into the UI hub | vtable | matching | |
| `updateAnalog__9MenuInputl` | `vfunc4`: empty | vtable | matching | |
| `release__9MenuInput` | `vfunc5`: empty | vtable | matching | |
| `clearState__9MenuInput` | `vfunc2`: empty | vtable | matching | |
| `reset__9MenuInput` | `vfunc1`: reset | vtable, `game_session` | matching | |
| `func_800D6148` | set `unk6C` | | matching | |

## Reported to the coordinator
- Renames: `_vt.9MenuInput -> _vt.9MenuInput` (auto), then drop the alias in `menu_input.cpp`.
- Added `handleAction__9UiManagerUl(UiManager*, s32)` to `ui_manager.h`.
