# src/seg2/tu_A80B0 — Unk_800E3F40, the route map

## Summary
- Purpose: the round's map (one instance, `D_801282B0`; `GameSubContext::unkAC`, built in
  tu_8EB0): the subscribers' houses (`houses[50]`, from `D_80128720`'s list or the "HVhers3"
  object), their states (`shown`, `unk70`, `unkE8`, `unk480`, `unk4F8`), the world objects that
  mark them (`markers`, those of `D_801286E0`'s list with flags bit 5 and key 0x41), the house
  nearest the player (`nearest`; within 40 units (1600 squared) it starts tutorial step 9 or 7),
  blinking flags (100 ms and 500 ms timers `D_801282B4`, `D_801282B8`; a "NEIG" sound 0xEA on
  each blink), the map screen drawn with its own camera (`func_80014ED0`, far clip 3000) and the
  markers projected into the map frame (`func_800E38B0`: origin `originX`/`originY`, scale
  16x12, then 0.64/0.66). `func_800E369C` reads three floats from `LEVELS\<level>.scb`
  (GameData).
- Strings: "RRAR", "DUMY", "x", "HVhers3", "GameData", "LEVELS\%s.scb", "NEIG", and the
  table names of `func_800E1BDC`/`func_800E207C` (still asm).
- Data owned: `.data` `D_801282B0` (the instance), `D_801282B4`, `D_801282B8` (timers);
  `.rodata` literals (the compiled ones scope `literal`).
- Types: `Unk_800E3F40` in `include/types/game.h` (layout from the constructor and the
  functions here; size 0x658).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `func_800DFCD0`..`func_800E30F8` (20) | house states from the level progress, the map camera and drawing, the markers' and the player's positions, the .scb/house tables, the update | asm (need `GameSubContext` 0x188..0x1AC as floats, `Unk_800CAFA0`'s 0xBC words, `Unk_800F7678`'s house records, the render device and camera classes) |
| `func_800E3260` | counts the shown houses | matching |
| `func_800E32B0`, `func_800E334C` | house states from `D_80128720` | asm (`Unk_800F7678::func_800F76DC`'s record) |
| `func_800E33F8` | the 500 ms blinks, "NEIG" sound | matching |
| `func_800E34E0`, `func_800E3824` | the "HVhers3" house | asm (`func_800F4E70`'s object) |
| `func_800E35A4`, `func_800E3620` | count houses by unk70/unkE8 | matching |
| `func_800E369C` | reads the .scb | asm (GolBinParser locals; to do) |
| `func_800E3774` | markers' positions; shown = key 0x41 | matching |
| `func_800E38A0`, `func_800E38A8` | empty | matching |
| `func_800E38B0` | map-screen point to map frame | matching |
| `func_800E39A4`, `func_800E3A2C` | draw helpers | asm |
| `func_800E3A58` | nearest house's position | matching |
| `func_800E3AD0` | nearest shown marker to a point | NON_MATCHING tier 1 |
| `func_800E3BCC` | collects the markers | asm (`D_801286E0`'s list type) |
| `func_800E3C90` | `unk8->vfunc27()` | matching |
| `func_800E3CBC`, `func_800E3D1C`, `func_800E3E14` | map camera | asm |
| `func_800E3E6C` | unkE8 from the level progress | asm |
| `_._12Unk_800E3F40`, `__12Unk_800E3F40` | destructor, constructor | matching |

## Open questions
- `GameSubContext` 0x188 is a float (an angle for `func_8000E884`) and 0x18C/0x1A4 hold Vec3f
  positions as this TU reads them; game.h has them as u32 / `GameSubContext_Sub`.
