# src/seg3/tu_103CB0 — Unk_8012B938, the title screen's camera flight and prompt

## Summary
- Purpose: a UI element (`Unk_800B7570` plus 0x8C bytes; 0x210, made by the screen manager's
  `func_800DF614`). Gaining the focus (slot 60) takes the level's start view from D_801274C0
  (eye at 0x1C, target 0x28, up 0x34) and opens the menu camera's window wide (±20, ±15).
  Each frame (slot 26) it turns the scene by π/6 until the view has faced forward six times
  (`vfunc30` gives the direction; atan within ±1°), then starts music track 0x38 once
  (`GameSubContext::unkF0`); it closes the window to ±2.2 × ±1.7; after two seconds it sets
  `prompt` and polls the Rumble Pak (`D_80127700->func_800D5D3C`) every second. Drawing
  (slot 27) places the menu camera (`func_8013B980`: eye, the target turned round the up
  axis by the shared D_80148290, far clip 3000, the window), draws the level's objects
  (D_801286E0), the screen's elements, itself turned by `angle`, D_80127950's title in font 2
  (by its line count), "%VABT:GO" and, without a Rumble Pak, "If Using a Rumble Pak%Cinsert
  it now". `func_8013C3AC` skips to the end state; `func_8013C614` reports it.
- Strings: "NULL" (head of `.rodata`, unreferenced), "%VABT:GO", "If Using a Rumble
  Pak%Cinsert it now".
- Data owned: `.rodata` "NULL", the literals, the shared direction vectors `D_8012B870`
  {1,0,0} and `D_8012B87C` {0,0,1} (stubs, used by slots 26 and 27), the vtable `_vt.12Unk_8012B938`
  (stub) and `func_8013C3AC`'s literals after it. `.data` `D_80148290` (f32, the turning
  angle) and 12 bytes of linker junk.
- Types: `include/types/unk_8012B938.h`.
- Versions: identical.

## Functions (ROM order)
| Function | What | Callers | Status | Proposed name |
|---|---|---|---|---|
| `func_8013B980` | places the menu camera | slot 27 | matching | |
| `func_8013BB28` | slot 27: draws | vtable | matching | |
| `func_8013BF28` | slot 26: advances the flight, the prompt timers | vtable | matching | |
| `func_8013C210` | slot 60: starts the flight | vtable | matching | |
| `func_8013C3AC` | skips to the end of the flight | none | matching | |
| `func_8013C3FC`, `func_8013C404` | slots 65, 63: return 1 | vtable | matching | |
| `func_8013C40C` | slot 61: redraws the screen's elements (`func_800DC944`) | vtable | matching | |
| `_._12Unk_8012B938` | destructor | vtable | NON_MATCHING tier 1: matches, needs its atlas name | `_._12Unk_8012B938` |
| `__12Unk_8012B938` | constructor (asm label) | `func_800DF614` | matching | `__12Unk_8012B938` |
| `func_8013C488` | slot 24: base's | vtable | matching | |
| `func_8013C4A4` | shows and draws the level's objects (inlined in slot 27) | none | matching | |
| `func_8013C524` | draws the elements with the menu camera (inlined in slot 27) | none | matching | |
| `func_8013C5C4` | slot 57: resets the state | vtable | matching | |
| `func_8013C614` | `done` | none | matching | |
| `func_8013C620`..`func_8013C670` | slots 74..62: nothing / return 1 | vtable | matching | |

## Open questions
- The globals D_8006AB04's render device, D_801274C0 and D_80127700 are read through
  `static inline` getters where the ROM reloads them at each use.

## Reported to the coordinator
- Renames: `_vt.12Unk_8012B938 -> _vt.12Unk_8012B938`, `_._12Unk_8012B938 -> _._12Unk_8012B938`,
  `__12Unk_8012B938 -> __12Unk_8012B938` (auto).
- `Unk_800B47B0::unk1C..unk3C` (D_801274C0's start view) are three Vec3f (eye 0x1C, target
  0x28, up 0x34), read here through casts.
