# src/seg2/route_map — RouteMap, the route map

## Summary
- Purpose: the round's map (one instance, `gRouteMap`; `GameSubContext::unkAC`, built in
  game_sub_context): the subscribers' houses (`houses[50]`, from `gRoute`'s list or the "HVhers3"
  object), their states (`shown`, `unk70`, `unkE8`, `unk480`, `unk4F8`), the world objects that
  mark them (`markers`, those of `gGameObjectManager`'s list with flags bit 5 and key 0x41), the house
  nearest the player (`nearest`; within 40 units (1600 squared) it starts tutorial step 9 or 7),
  blinking flags (100 ms and 500 ms timers `sFastBlinkTime`, `sSlowBlinkTime`; a "NEIG" sound 0xEA on
  each blink), the map screen drawn with its own camera (`lookAt__13GolCameraBasePfN21`, far clip 3000) and the
  markers projected into the map frame (`toMapFrame__8RouteMapP5Vec3fT1`: origin `originX`/`originY`, scale
  16x12, then 0.64/0.66). `readScbFloats` reads three floats from `LEVELS\<level>.scb`
  (GameData).
- Strings: "RRAR", "DUMY", "x", "HVhers3", "GameData", "LEVELS\%s.scb", "NEIG", and the
  table names of `loadLevelMap__8RouteMap`/`loadNeighborhoodMap__8RouteMap` (still asm).
- Data owned: `.data` `gRouteMap` (the instance), `sFastBlinkTime`, `sSlowBlinkTime` (timers);
  `.rodata` literals (the compiled ones scope `literal`).
- Types: `RouteMap` in `include/types/game.h` (layout from the constructor and the
  functions here; size 0x658).
- Versions: identical.

## Functions (ROM order)
| Function | What | Status |
|---|---|---|
| `loadHouseStates__8RouteMapl`..`checkNearHouse` (20) | house states from the level progress, the map camera and drawing, the markers' and the player's positions, the .scb/house tables, the update | asm (need `GameSubContext` 0x188..0x1AC as floats, `LevelRecord`'s 0xBC words, `Route`'s house records, the render device and camera classes) |
| `countShownHouses__8RouteMap` | counts the shown houses | matching |
| `func_800E32B0`, `func_800E334C` | house states from `gRoute` | asm (`Route::getHouse__5RouteUc`'s record) |
| `updateBlinks__8RouteMapl` | the 500 ms blinks, "NEIG" sound | matching |
| `findHersHouse`, `placeHersHouse__8RouteMapl` | the "HVhers3" house | asm (`getObject__12ObjectDescDbPCcl`'s object) |
| `countNewSubscribers__8RouteMap`, `countLostSubscribers__8RouteMap` | count houses by unk70/unkE8 | matching |
| `readScbFloats` | reads the .scb | asm (GolBinParser locals; to do) |
| `updateMarkers__8RouteMap` | markers' positions; shown = key 0x41 | matching |
| `RouteMap_Release`, `func_800E38A8` | empty | matching |
| `toMapFrame__8RouteMapP5Vec3fT1` | map-screen point to map frame | matching |
| `drawScreen__8RouteMap`, `drawPointer` | draw helpers | asm |
| `getNearestHouse__8RouteMapP5Vec3f` | nearest house's position | matching |
| `findNearestShown__8RouteMapP5Vec3f` | nearest shown marker to a point | NON_MATCHING tier 1 |
| `collectMarkers__8RouteMapl` | collects the markers | asm (`gGameObjectManager`'s list type) |
| `drawModel__8RouteMap` | `unk8->vfunc27()` | matching |
| `resetCamera`, `setScreenCamera`, `drawMapModel` | map camera | asm |
| `loadSubscriberStates__8RouteMap` | unkE8 from the level progress | asm |
| `_._8RouteMap`, `__8RouteMap` | destructor, constructor | matching |

## Open questions
- `GameSubContext` 0x188 is a float (an angle for `vec3_rotate_axis_angle`) and 0x18C/0x1A4 hold Vec3f
  positions as this TU reads them; game.h has them as u32 / `GameSubContext_Sub`.
