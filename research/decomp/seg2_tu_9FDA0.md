# src/seg2/tu_9FDA0 — the UI's command registry and its handlers

## Summary
- Purpose: `Unk_800D991C` (0x8D8 bytes, one instance `D_80127970`, made by every game state):
  up to 0x70 named UI commands (`Unk_800D8A54`: name, kind, key, handler). A command's key
  selects its handler from `D_80127974` (`.data`, 41 `{key, handler}` pairs, keys 0x68..);
  `func_800D8A64` runs a command by name and kind (called from the menus: tu_9F7C0, tu_A2C70,
  tu_AEDE0, tu_B13E0, tu_B1680, tu_B1CC0, seg3). Most of the TU's functions are those
  handlers: menu actions on the UI hub (`D_80128010`, its items found by name through
  `D_80127310->func_800CC3B8`), the high-score screens ("OHT1".."OHTA", "NHT1".."NHTA",
  "BHT1".."BHTA" with "%06d"/"NONE"; entries `Unk_800D92D4` sorted by `func_800D92D4`), music
  tracks 0x1C..0x1E, the music volume, level start ("LV1"), the cheats list.
- Strings: the screen/item names above, "DID1".."DID3", "NGGO", "GMWM", "YSC1"..., "SDLS",
  "SDSW", "GWC4", "%d", "BHB4", "NHB4", "SDLM", "SND", "SE3", "SE4", "CCPT", "LE%dE"...
- Data owned: `.data` `D_80127950` (the headlines, tu_A2470's), `D_80127954` (tu_AC440's
  `Unk_800E69AC`), `D_80127958`.., `D_80127968` ("NULL"), `D_80127970`, `D_80127974`.
- Types: `include/types/unk_800D991C.h` (`Unk_800D991C`, `Unk_800D8A54`,
  `Unk_800D8A54_Handler`, `Unk_800D92D4`).
- Versions: identical code.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800D79C0` .. `func_800D8890` | menu handlers on the hub's items (virtual calls through the common class's vtable; item +0x6C text block) and the high-score screens | asm: need R1's common class (`Unk_800B8DA0`), U1's `Unk_800B7570`/`Unk_800B6950` fields |
| `_._12Unk_800D8A54` | command destructor (empty) | NON_MATCHING tier 1: matches, needs `_._12Unk_800D8A54` |
| `func_800D8A54` | command constructor | matching |
| `func_800D8A64` | runs a command (name, kind, arg) | matching |
| `func_800D8B50` | finds a command | matching |
| `func_800D8C08` | next slot (count up to 0x6F) | matching |
| `func_800D8C28`, `func_800D8C70`, `func_800D8C78` | command: set key (+ handler), kind, name | matching |
| `func_800D8C94` | handler 0x6B: `D_801274A0` option (arg % 3), GameSubContext refresh | NON_MATCHING tier 1 |
| `func_800D8CE8` .. `func_800D9190` | handlers (cheats list toggle, hub items, Controller Pak screens of tu_AC440) | asm except `func_800D8F38` (matching) |
| `func_800D9214` | adds a name to a ten-entry high-score table | matching |
| `func_800D92D4` | qsort comparator of high-score entries (descending) | matching |
| `func_800D9370` .. `func_800D956C` | handlers (hub items, volume, level start) | asm except `func_800D945C` (music volume: matching) |
| `func_800D962C`, `func_800D9658`, `func_800D966C` | GameSubContext timers/flags | matching |
| `func_800D9680`, `func_800D96C0`, `func_800D9700` | play music track 0x1E/0x1D/0x1C | matching |
| `func_800D9740`, `func_800D9784`, `func_800D97B4` | tu_AEDE0 actions on item "MCB0" | asm: tu_AEDE0 (U3) has no header yet |
| `func_800D9770`, `func_800D97E4` | hub `unk3C` (0x2F/0x4E), GameSubContext state | asm: `Unk_800B6950::unk3C` |
| `func_800D9870`, `func_800D9880` | `D_801274A0` bytes 0x1E/0x1D | matching |
| `func_800D9890` | clears `unk8C4` | matching |
| `_._12Unk_800D991C` | destructor (clears `D_80127970`) | NON_MATCHING tier 1: matches, needs `_._12Unk_800D991C` |
| `func_800D991C` | constructor (sets `D_80127970`) | matching |

## Reported to the coordinator
- Renames: `_._12Unk_800D8A54 -> _._12Unk_800D8A54`, `_._12Unk_800D991C -> _._12Unk_800D991C`
  (then the game states' `_._12Unk_800D991C(unk18, 3)` become `delete unk18`).
- `func_800D9890` is a method now; the calls in tu_89500, tu_89A50, tu_89D80, tu_8A2A0,
  tu_8A720 follow. Added `Unk_800E69AC::func_800E4A34` (game.h) and `func_800CE780` (tu_967F0.h).
- Needed from other owners: `Unk_800B6950::unk3C`, `unk4C`, `unk54`, `unk5C`; the common
  class `Unk_800B8DA0` (R1) and `Unk_800B7570` (U1, item +0x6C text block: +0x37 name,
  +0x55 flag, +0x56/+0x6A captions); `Unk_800E69AC::unkC10`; a tu_AEDE0 header.
