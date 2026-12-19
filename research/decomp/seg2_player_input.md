# src/seg2/player_input — the player's controls (PlayerInput)

## Summary
- Purpose: `PlayerInput`, the subclass of input_handler's input queue (`InputHandler`) that drives the
  player (`player`, 0x190; game_session's `create__11GameSessionPCcl` builds it with 0x194 bytes, stores the
  vtable and sets `player = gPlayer`). Each queued controller event (`queue`, an
  `InputEventQueue`) is a button number times two, plus one when released, and a time; while a
  recording plays (`gGameSubContext->unk168`), the events come from the recording `gDemoRecording`
  instead. `handleEvent__11PlayerInputlUl` maps events 10..30 to the player's action setters
  (`Player::shortBunnyHop__6Player`...), events 32/33 start and end a pause (snapshot of the
  buttons, then a replay of what changed meanwhile, `replayChanges__11PlayerInputUl`), and 0/2/8 end the input
  (result returned by `vfunc3`). Button 11 is a modifier: with it held, and the player's 0x1B4
  set, some presses call a second action. Two quick presses of buttons 11/13/14 (175 or 300
  ticks between them, from the press times in `cur.stamp`) choose a different action.
- The button layouts: four tables of 16 controller codes (`gButtonLayoutA`...`gButtonLayoutD`, picked by
  the game context's 0x130 through `selectLayout__11PlayerInput` into `gButtonLayout`), the stick table
  `gStickLayout` (`gPlayerInputStickMap`), the action names (`gControlActions`: "Go", "Jump", "Zoom", "Brake",
  "Look", "Throw L", "Throw R", "Pause", "Powerup") and the controller button names
  (`gControllerButtons`: "CCST", "CCA", "CCB", "CCCN", "CCCE", "CCCW", "CCCS", "CCRS", "CCLS", "CCZ"
  with their codes), read by the controls menu (ui_commands `UiCmd_ShowControls`, text_renderer).
- Strings: none in `.rodata`; the names above are `.data`.
- Data owned: `.rodata` `sDoublePressWindows` (two words, 300 and 175: the double-press windows; the code
  uses them as immediates), the jump tables of `handleEvent__11PlayerInputlUl`, the floats of `PlayerInput_IsHeld`,
  `_vt.11PlayerInput` (compiled; atlas name `_vt.11PlayerInput` until the rename), then 0x18 bytes of
  linker junk (`pad/seg2_800B5948`). `.data` `gControlActions`..`gStickLayout`, defined in the C, then `pad/seg2_80127940`.
- Types: `PlayerInput`, `ButtonState` (time, 18 down flags, 18 change times),
  `ControlAction`, `ControllerButton` (`include/types/player_input.h`); the base
  `InputHandler` (`include/types/input_handler.h`, input_handler's: stand-in definition), the camera
  `ChaseCamera` (`include/types/chase_camera.h`, chase_camera's: stand-in).
- Versions: identical.
- Built `-O3`, whole: `handleEvent`, `processEvents` and `PlayerInput_IsHeld` in place, the rest a tail in reverse source
  order. `handleEvent` and `reset` inline the `ButtonState` members, `snapshot` and `replayChanges`, which stand before
  them in the source; `replayChanges` calls `handleEvent`.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `handleEvent__11PlayerInputlUl` | handle one event (see above) | `vfunc3`, `replayChanges__11PlayerInputUl` | matching | `HandleEvent` |
| `processEvents__11PlayerInput` | `vfunc3`: feed the queued (or recorded) events to `handleEvent__11PlayerInputlUl` | vtable | matching | |
| `PlayerInput_IsHeld` | is the input mapped to `code` held (buttons, then stick past 0.25) | `Player::updateArrows__6Player`, `readInputs__6Player` | matching | |
| `findLayoutSlot__11PlayerInputUs` | slot of a code in the current layout | text_renderer | matching | |
| `selectLayout__11PlayerInput` | select the layout `gButtonLayout` | game_session, ui_commands | matching | |
| `getButton__11PlayerInputUs`, `getButtonCode__11PlayerInputl` | controller button entry / code | ui_commands | matching | |
| `getActionName__11PlayerInputUs` | action name by id | ui_commands | matching | |
| `getSlotGlyph__11PlayerInputUs` | `gLayoutSlotGlyphs[i]` | text_renderer | matching | |
| `updateAnalog__11PlayerInputl` | `vfunc4`: pass the stick (or the recording's) to the player's `vfunc60` | vtable | matching | |
| `release__11PlayerInput` | `vfunc5`: nothing | vtable | matching | |
| `clearState__11PlayerInput` | `vfunc2`: clear both button states | vtable, `vfunc1` | matching | |
| `reset__11PlayerInput` | `vfunc1`: reset (no player, base words, buttons, snapshot) | vtable, game_session | matching | |
| `replayChanges__11PlayerInputUl` | replay the changes since the snapshot | input_router | matching | |
| `snapshot__11PlayerInputUl` | snapshot the buttons | | matching | |
| `getStamp__11ButtonStatel`, `getDown__11ButtonStatel`, `set__11ButtonStatellUl`, `clear__11ButtonState` | `ButtonState` getters, set, clear | | matching | |

## Open questions
- Which buttons the event numbers are (10.. are presses of buttons 5..15); the layout tables map
  controller codes to slots, so the names would come from the controls menu.
- `gLayoutSlotGlyphs` (16 bytes: 6, 5, 4, 3, 0..., 2, 1) is read by text_renderer only.

## Reported to the coordinator
- New stand-in classes for other owners: `InputHandler` (input_handler), `ChaseCamera` (chase_camera,
  with `setBlendRate__12CameraDriverf` of camera_driver), `src/seg2/chase_camera.h` (`gChaseCamera`).
- `tools/obj_fit.py --apply` skips junk of 0x10 bytes or more; the 0x18-byte pad after this
  TU's vtable was added by hand the same way (`pad/seg2_800B5948`).
