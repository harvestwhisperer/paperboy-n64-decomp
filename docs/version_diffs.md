# Version differences

`us` → `pal`, from `tools/version_map.py pal` (functions, `research/version_map/us_pal.tsv`) and
`tools/data_map.py` (data labels, `research/version_map/data_us_pal.tsv`). One line per function
that differs. What each change does is filled in as the functions are decompiled.

## Summary

| | Count |
|---|---|
| functions identical (relocations masked) | 6063 |
| only immediates differ (`imm`) | 30, of which 10 only by an address splat left unsymbolized |
| changed instructions | 10 |
| only in `us` / only in `pal` | 0 / 7 |
| data labels paired (`.rodata`/`.data`/`.bss`) | 2955 / 400 / 163 of 2962 / 400 / 163 |

Address deltas grow in steps: main +0x0 → +0x8 → +0x10 → +0x28 → +0x30 → +0x40 → +0x90 → +0xB0;
seg2 +0x100 … +0x204 (vram after main's `.bss` moves +0xB0); seg3 +0x210 throughout.

## Immediate changes

| Functions (`us` placeholders) | Change |
|---|---|
| `enter__11CinemaState`, `enter__10LevelState`, `enter__12PreGameState`, `enter__13FrontEndState`, `enter__10PaperState` | `operator new(0x130)` → `0x134`: a class grows by 4 bytes |
| `draw__8RoundHud`, `update__9UiManagerl`, `setTrickTime__9UiManagerPCc`, `setTrickPoints__9UiManagerPCc`, `setTrickName__9UiManagerPCc`, `isTrickShown__9UiManager`, `clearTrick__9UiManager`, `custom__6PlayerUc` | field 0x12C → 0x130 (the same class: `pal` adds a member at 0x12C, see `__9UiManager` below) |
| `enter__13FrontEndState` | switch bound `sltiu 7` → `8`: one more case (`case 8`, with the default: `front_end_state`) |
| `enter__12MemCardState` | `beqz` → `bnez`: `pal` shows the licence screen ("LIC0") when `gPakSaveMenu->isPal__11PakSaveMenu()` is 0, `us` when it is not (`memcard_state`) |
| `usePaperActions__9UiManager`, `usePreGameActions__9UiManager`, `usePakCheckActions__9UiManager`, `useCinemaActions__9UiManager`, `useLevelActions__9UiManager`, `useFrontEndActions__9UiManager` | constant 110 → 112: the result code that ends the UI's action tables (`UI_ACTIONS_END`, `ui_manager.h`); `pal` has two more codes |
| `draw__9UiManager`, `handleAction__9UiManagerUl` | `pal` draws "INSERT CONTROLLER%CPAK NOW" in the front end while `UiManager::unk12C` is set; selecting and going back clear it |
| `init__11PakSaveMenu` | the header game code `'NYPE'` → `'NYPP'`, an argument of a virtual call (Controller Pak access?) |
| `handleResult__11PakSaveMenul` | (code) two more result codes, 0x6E and 0x6F: they set `UiManager::unk12C` when the pak is not ready |

The other `imm` pairs differ only in `%lo` offsets of globals splat did not symbolize (they move
with `.data`/`.bss`).

## Changed functions

| seg | `us` | `pal` | insns `us`/`pal` | similarity |
|---|---|---|---|---|
| main | `startup__11GameContext` | 0x80007DE0 | 57 / 59 | 0.98 |
| main | `applyVideoMode__12N64DrawState` | 0x80029910 | 123 / 119 | 0.98 |
| main | `N64RenderContext_PreNmiThread` | 0x80036108 | 20 / 30 | 0.80 |
| seg2 | `update__11GameSession` | 0x800BDD7C | 699 / 700 | 1.00 |
| seg2 | `Game_RunState` | 0x800C0050 | 167 / 179 | 0.96 |
| seg2 | `enter__12MemCardState` | 0x800C1FF0 | 174 / 174 | 0.99 |
| seg2 | `draw__9UiManager` | 0x800DC6F0 | 225 / 255 | 0.94 |
| seg2 | `handleAction__9UiManagerUl` | 0x800DDA80 | 243 / 252 | 0.97 |
| seg2 | `__9UiManager` | 0x800DFC38 | 28 / 29 | 0.98 |
| seg2 | `handleResult__11PakSaveMenul` | 0x800E4364 | 267 / 276 | 0.98 |

What they do:
- `N64RenderContext_PreNmiThread` (`n64_render_context`, the render context's pre-NMI thread): on the scheduler's pre-NMI
  message `pal` also blanks the screen (`osViBlack(TRUE)`), resets the vertical scale
  (`osViSetYScale(1.0f)`) and waits for `osAfterPreNMI()`.

## Only in one version

| Version | Function | insns | Note |
|---|---|---|---|
| `pal` | `osViSetYScale` | 17 | libultra (`lib/libultra/src/io/visetyscale`) |
| `pal` | `osAfterPreNMI` | 7 | libultra (`lib/libultra/src/os/afterprenmi`) |
| `pal` | `isInsertPakShown__9UiManager`, `setInsertPakShown__9UiManagerl` | 3, 2 | getter and setter of the member `pal` adds at 0x12C (the constructor `__9UiManager` zeroes it: its one extra instruction) |

Data labels only in `pal`: ten `.rodata` (floats, `": Duplicate name encountered"`, `"NULL"`,
`'DUMY'`, ...), three `.data` (`D_pal_8012786C`, `D_pal_80128850`, `D_pal_80128900`). Seven `us`
`.rodata` labels stay unpaired: five are splat's cuts that no code refers to (they get no atlas
row); `D_800B67C0` and `D_800B67F0` are used only by changed code, and their `pal` candidates
(0x800B6890, 0x800B68DC) disagree with the neighbours' deltas.

## Class layout differences

| Class | Change |
|---|---|
| `DirectionPad` (`direction_pad`) | `pal`'s vtable has no slot 5 (`us`: `drawImageRegion__18N64OffscreenDevicePvfllllllll`, an empty method); linker junk follows it (`pad/main_80004658`, `pal` only) |
| `UiManager` (`ui_manager`, the UI hub screen) | 0x130 → 0x134 bytes (the member at 0x12C); the game states `new` it (`include/types/ui_manager.h`) |
| `GameState` and its six subclasses (`game_state`...`paper_state`) | `pal`'s vtable stubs end with one more `{0, f}` entry; it is linker junk (the base's points into `GameState_Get`), and the stale `return 1` after `level_state`'s text, which only such an entry names, is junk too (`pad/seg2_800C1664`, 8 bytes longer in `pal`) |
